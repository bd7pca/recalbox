package main

import (
	"bytes"
	"fmt"
	"net"
	"sync"
	"time"

	"github.com/ebfe/scard"
)

const (
	UDP_IP   = "127.0.0.1"
	UDP_PORT = 1337
)

var (
	lastCardUID []byte
	cardMutex   sync.Mutex
	udpConn     *net.UDPConn
	udpConnOnce sync.Once
	udpAddr     *net.UDPAddr
)

//
// ================= MAIN =================
//

func main() {
	for {
		if err := runCardReader(); err != nil {
			fmt.Println("Restarting card reader in 2 seconds...")
			time.Sleep(2 * time.Second)
		}
	}
}

func runCardReader() error {
	ctx, err := scard.EstablishContext()
	if err != nil {
		return err
	}
	defer ctx.Release()

	readers, err := ctx.ListReaders()
	if err != nil || len(readers) == 0 {
		return fmt.Errorf("No NFC reader detected")
	}

	reader := readers[0]
	fmt.Println("Waiting NFC card...")

	// Utiliser StateUnaware pour la première itération
	currentState := scard.StateUnaware
	errorCount := 0
	maxErrors := 5

	for {
		rs := []scard.ReaderState{
			{
				Reader:       reader,
				CurrentState: currentState,
			},
		}

		// Timeout plus court mais avec gestion d'erreur
		err = ctx.GetStatusChange(rs, -1) // Bloquant infini

		if err != nil {
			errorCount++
			fmt.Printf("Error (%d/%d): %v\n", errorCount, maxErrors, err)

			// Si trop d'erreurs consécutives, redémarrer le contexte
			if errorCount >= maxErrors {
				fmt.Println("Too many errors, restarting context...")
				return fmt.Errorf("too many errors")
			}

			time.Sleep(500 * time.Millisecond)
			// Réinitialiser l'état
			currentState = scard.StateUnaware
			continue
		}

		// Réinitialiser le compteur d'erreurs en cas de succès
		errorCount = 0

		// Carte insérée
		if rs[0].EventState&scard.StatePresent != 0 &&
		currentState&scard.StatePresent == 0 {

			handleCard(ctx, reader)
		}

		// Carte retirée
		if rs[0].EventState&scard.StateEmpty != 0 &&
		currentState&scard.StateEmpty == 0 {

			cardMutex.Lock()
			lastCardUID = nil
			cardMutex.Unlock()
			fmt.Println("Card removed")
			fmt.Println("Waiting NFC card...")
		}

		currentState = rs[0].EventState
	}
}

//
// ================= CARTE =================
//

func handleCard(ctx *scard.Context, reader string) {
	// Retry de connexion en cas d'échec
	var card *scard.Card
	var err error

	for i := 0; i < 3; i++ {
		card, err = ctx.Connect(reader, scard.ShareShared, scard.ProtocolAny)
		if err == nil {
			break
		}
		time.Sleep(100 * time.Millisecond)
	}

	if err != nil {
		fmt.Println("Erreur connexion carte:", err)
		return
	}
	defer card.Disconnect(scard.LeaveCard)

	// Vérifier l'UID pour éviter les lectures multiples
	uid := readUID(card)
	if uid != nil {
		cardMutex.Lock()
		if bytes.Equal(uid, lastCardUID) {
			cardMutex.Unlock()
			return // Carte déjà traitée
		}
		lastCardUID = make([]byte, len(uid))
		copy(lastCardUID, uid)
		cardMutex.Unlock()
	}

	// Essayer d'abord Ultralight (plus rapide)
	if ndef, err := readUltralightNDEF(card); err == nil && len(ndef) > 0 {
		if text, ok := parseNDEF(ndef); ok {
			startGame(text)
			return
		}
	}

	// Ensuite Mifare Classic (plus lent)
	if ndef, err := readMifareClassicNDEF(card); err == nil && len(ndef) > 0 {
		if text, ok := parseNDEF(ndef); ok {
			startGame(text)
			return
		}
	}

	fmt.Println("Error can't read card")
}

//
// ================= UDP =================
//


func initUDPConnection() error {
	var err error
	udpAddr, err = net.ResolveUDPAddr("udp", fmt.Sprintf("%s:%d", UDP_IP, UDP_PORT))
	if err != nil {
		return fmt.Errorf("UDP resolve error: %w", err)
	}
	udpConn, err = net.DialUDP("udp", nil, udpAddr)
	if err != nil {
		return fmt.Errorf("UDP dial error: %w", err)
	}
	return nil
}

func startGame(data string) error {
	// Initialiser la connexion une seule fois
	var initErr error
	udpConnOnce.Do(func() {
		initErr = initUDPConnection()
	})
	if initErr != nil {
		return initErr
	}

	msg := fmt.Sprintf("START|%s", data)
	_, err := udpConn.Write([]byte(msg))
	if err != nil {
		return fmt.Errorf("UDP write error: %w", err)
	}
	fmt.Println("ROM sent:", msg)
	return nil
}

//
// ================= UID =================
//

func readUID(card *scard.Card) []byte {
	resp, err := card.Transmit([]byte{0xFF, 0xCA, 0x00, 0x00, 0x00})
	if err != nil || len(resp) < 2 {
		return nil
	}
	return resp[:len(resp)-2]
}

//
// ================= NTAG =================
//

func readUltralightNDEF(card *scard.Card) ([]byte, error) {
	data := make([]byte, 0, 144) // Pré-allocation de la capacité

	// Lire jusqu'à trouver la fin des données NDEF ou atteindre la limite
	for page := 4; page < 40; page += 4 {
		resp, err := card.Transmit([]byte{
			0xFF, 0xB0, 0x00, byte(page), 0x10,
		})

		// Gestion d'erreur plus permissive
		if err != nil {
			// Si erreur après avoir lu des données, on essaie d'extraire ce qu'on a
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("No NTAG")
		}

		if len(resp) < 2 || resp[len(resp)-2] != 0x90 {
			// Si erreur après avoir lu des données, on essaie d'extraire ce qu'on a
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("No NTAG")
		}

		chunk := resp[:len(resp)-2]
		data = append(data, chunk...)

		// Arrêt anticipé si on détecte la fin des données NDEF (0xFE)
		if bytes.Contains(chunk, []byte{0xFE}) {
			break
		}
	}

	ndef := extractNDEF(data)
	if len(ndef) == 0 {
		return nil, fmt.Errorf("No NDEF")
	}
	return ndef, nil
}

//
// ================= MIFARE CLASSIC =================
//

var keys = [][]byte{
	{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, // Clé par défaut en premier
	{0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5},
	{0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5},
}

func authenticate(card *scard.Card, block byte) bool {
	for slot, key := range keys {
		load := append([]byte{
			0xFF, 0x82, 0x00, byte(slot), 0x06,
		}, key...)

		resp, _ := card.Transmit(load)
		if resp == nil || len(resp) < 2 || resp[len(resp)-2] != 0x90 {
			continue
		}

		// Essayer d'abord le mode 0x60 (Key A) qui est le plus courant
		for _, mode := range []byte{0x60, 0x61} {
			apdu := []byte{
				0xFF, 0x86, 0x00, 0x00, 0x05,
				0x01, 0x00, block, mode, byte(slot),
			}
			resp, _ := card.Transmit(apdu)
			if resp != nil && len(resp) >= 2 && resp[len(resp)-2] == 0x90 {
				return true
			}
		}
	}
	return false
}

func readMifareClassicNDEF(card *scard.Card) ([]byte, error) {
	data := make([]byte, 0, 768) // Pré-allocation

	// Cache d'authentification par secteur
	authenticatedSectors := make(map[byte]bool)

	for block := byte(4); block < 64; block++ {
		// Ignorer les blocs de contrôle (secteur trailer)
		if (block+1)%4 == 0 {
			continue
		}

		sector := block / 4

		// Authentifier une seule fois par secteur
		if !authenticatedSectors[sector] {
			if !authenticate(card, block) {
				// Si l'authentification échoue et qu'on a déjà des données, on arrête
				if len(data) > 0 {
					break
				}
				return nil, fmt.Errorf("Authentification failed")
			}
			authenticatedSectors[sector] = true
		}

		resp, err := card.Transmit([]byte{
			0xFF, 0xB0, 0x00, block, 0x10,
		})

		if err != nil {
			// Si erreur mais données déjà lues, on essaie d'extraire
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("Read error: %v", err)
		}

		if len(resp) < 18 || resp[len(resp)-2] != 0x90 {
			// Si erreur mais données déjà lues, on essaie d'extraire
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("Read error")
		}

		chunk := resp[:16]
		data = append(data, chunk...)

		// Arrêt anticipé si on détecte la fin des données NDEF (0xFE)
		if bytes.Contains(chunk, []byte{0xFE}) {
			break
		}
	}

	ndef := extractNDEF(data)
	if len(ndef) == 0 {
		return nil, fmt.Errorf("No NDEF")
	}
	return ndef, nil
}

//
// ================= NDEF =================
//

func extractNDEF(data []byte) []byte {
	for i := 0; i < len(data)-2; i++ {
		if data[i] == 0x03 {
			l := int(data[i+1])
			if l > 0 && i+2+l <= len(data) {
				return data[i+2 : i+2+l]
			}
		}
	}
	return nil
}

func parseNDEF(data []byte) (string, bool) {
	if len(data) < 3 {
		return "", false
	}

	buf := bytes.NewBuffer(data)

	buf.ReadByte()
	typeLen, _ := buf.ReadByte()
	payloadLen, _ := buf.ReadByte()

	if int(typeLen) > buf.Len() || int(payloadLen) > buf.Len() {
		return "", false
	}

	t := make([]byte, typeLen)
	buf.Read(t)

	p := make([]byte, payloadLen)
	buf.Read(p)

	switch string(t) {
	case "T":
		if len(p) > 0 && int(p[0])+1 < len(p) {
			text := string(p[1+p[0]:])
			return text, true
		}
	}

	fmt.Println("Unknown NDEF")
	return "", false
}
