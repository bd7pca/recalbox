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
	
	// Cache pour les clés d'authentification réussies
	successfulKeys = make(map[string]keyCache)
	keyCacheMutex  sync.RWMutex
)

type keyCache struct {
	keyIndex int
	mode     byte
}

//
// ================= MAIN =================
//

func main() {
	// Initialiser la connexion UDP au démarrage
	if err := initUDPConnection(); err != nil {
		fmt.Println("Warning: UDP connection failed:", err)
	}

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

		err = ctx.GetStatusChange(rs, -1)

		if err != nil {
			errorCount++
			fmt.Printf("Error (%d/%d): %v\n", errorCount, maxErrors, err)

			if errorCount >= maxErrors {
				fmt.Println("Too many errors, restarting context...")
				return fmt.Errorf("too many errors")
			}

			time.Sleep(500 * time.Millisecond)
			currentState = scard.StateUnaware
			continue
		}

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
	// Connexion plus agressive avec timeout court
	var card *scard.Card
	var err error

	// Réduire le nombre de retries et le délai
	for i := 0; i < 2; i++ {
		card, err = ctx.Connect(reader, scard.ShareShared, scard.ProtocolAny)
		if err == nil {
			break
		}
		time.Sleep(50 * time.Millisecond) // Réduit de 100ms à 50ms
	}

	if err != nil {
		fmt.Println("Erreur connexion carte:", err)
		return
	}
	defer card.Disconnect(scard.LeaveCard)

	// Lire l'UID en premier pour déduplication
	uid := readUID(card)
	if uid != nil {
		cardMutex.Lock()
		isDuplicate := bytes.Equal(uid, lastCardUID)
		if !isDuplicate {
			lastCardUID = make([]byte, len(uid))
			copy(lastCardUID, uid)
		}
		cardMutex.Unlock()
		
		if isDuplicate {
			return // Carte déjà traitée
		}
	}

	// Lire les deux types de cartes EN PARALLÈLE pour gagner du temps
	type result struct {
		text string
		ok   bool
	}
	
	resultChan := make(chan result, 2)
	var wg sync.WaitGroup
	wg.Add(2)

	// Goroutine 1: Ultralight
	go func() {
		defer wg.Done()
		if ndef, err := readUltralightNDEF(card); err == nil && len(ndef) > 0 {
			if text, ok := parseNDEF(ndef); ok {
				select {
				case resultChan <- result{text, true}:
				default:
				}
			}
		}
	}()

	// Goroutine 2: Mifare Classic
	go func() {
		defer wg.Done()
		if ndef, err := readMifareClassicNDEF(card); err == nil && len(ndef) > 0 {
			if text, ok := parseNDEF(ndef); ok {
				select {
				case resultChan <- result{text, true}:
				default:
				}
			}
		}
	}()

	// Attendre le premier résultat ou timeout
	select {
	case res := <-resultChan:
		if res.ok {
			startGame(res.text)
			// Ne pas attendre la fin des autres goroutines
			return
		}
	case <-time.After(500 * time.Millisecond):
		fmt.Println("Timeout reading card")
	}

	// Attendre que toutes les goroutines se terminent
	wg.Wait()
	
	// Si aucun résultat reçu
	select {
	case res := <-resultChan:
		if res.ok {
			startGame(res.text)
			return
		}
	default:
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

	// Construction optimisée du message
	msg := "START|" + data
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
	data := make([]byte, 0, 144)

	// Lecture optimisée : lire par blocs de 16 bytes au lieu de 4
	for page := 4; page < 40; page += 4 {
		resp, err := card.Transmit([]byte{
			0xFF, 0xB0, 0x00, byte(page), 0x10,
		})

		if err != nil || len(resp) < 2 || resp[len(resp)-2] != 0x90 {
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("No NTAG")
		}

		chunk := resp[:len(resp)-2]
		data = append(data, chunk...)

		// Arrêt anticipé si on détecte la fin (0xFE)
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

func authenticate(card *scard.Card, block byte, uid []byte) bool {
	// Créer une clé de cache basée sur l'UID
	cacheKey := fmt.Sprintf("%x-%d", uid, block/4)
	
	// Vérifier le cache en premier
	keyCacheMutex.RLock()
	cached, found := successfulKeys[cacheKey]
	keyCacheMutex.RUnlock()
	
	if found {
		// Utiliser la clé en cache
		if authenticateWithKey(card, block, cached.keyIndex, cached.mode) {
			return true
		}
	}

	// Sinon, essayer toutes les clés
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
			if authenticateWithKey(card, block, slot, mode) {
				// Sauvegarder dans le cache
				keyCacheMutex.Lock()
				successfulKeys[cacheKey] = keyCache{keyIndex: slot, mode: mode}
				keyCacheMutex.Unlock()
				return true
			}
		}
	}
	return false
}

func authenticateWithKey(card *scard.Card, block byte, slot int, mode byte) bool {
	apdu := []byte{
		0xFF, 0x86, 0x00, 0x00, 0x05,
		0x01, 0x00, block, mode, byte(slot),
	}
	resp, _ := card.Transmit(apdu)
	return resp != nil && len(resp) >= 2 && resp[len(resp)-2] == 0x90
}

func readMifareClassicNDEF(card *scard.Card) ([]byte, error) {
	// Lire l'UID pour le cache
	uid := readUID(card)
	
	data := make([]byte, 0, 768)
	authenticatedSectors := make(map[byte]bool)

	for block := byte(4); block < 64; block++ {
		// Ignorer les blocs de contrôle (secteur trailer)
		if (block+1)%4 == 0 {
			continue
		}

		sector := block / 4

		// Authentifier une seule fois par secteur
		if !authenticatedSectors[sector] {
			if !authenticate(card, block, uid) {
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

		if err != nil || len(resp) < 18 || resp[len(resp)-2] != 0x90 {
			if len(data) > 0 {
				break
			}
			return nil, fmt.Errorf("Read error")
		}

		chunk := resp[:16]
		data = append(data, chunk...)

		// Arrêt anticipé si on détecte la fin (0xFE)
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
	// Optimisation : recherche plus efficace
	dataLen := len(data)
	for i := 0; i < dataLen-2; i++ {
		if data[i] == 0x03 {
			l := int(data[i+1])
			if l > 0 && i+2+l <= dataLen {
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
