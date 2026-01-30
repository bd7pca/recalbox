package main

import (
	"bytes"
	"encoding/hex"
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

	successfulKeys = make(map[string]keyCache)
	keyCacheMutex  sync.RWMutex

	ndefQueue = make(chan NDEFJob, 16)
)

type keyCache struct {
	keyIndex int
	mode     byte
}

type NDEFJob struct {
	UID  []byte
	Raw  []byte
	Type string
}

//
// ================= MAIN =================
//

func main() {
	go ndefWorker()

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

//
// ================= WORKER ASYNC =================
//

func ndefWorker() {
	for job := range ndefQueue {
		fmt.Printf(
			"\n📦 NDEF DUMP [%s]\nUID=%s\nLEN=%d\nRAW=%s\n",
			job.Type,
			hex.EncodeToString(job.UID),
			len(job.Raw),
			hex.EncodeToString(job.Raw),
		)

		records := parseAllNDEF(job.Raw)

		for _, r := range records {
			startGame(r)
		}
	}
}

//
// ================= CARD LOOP =================
//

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

	for {
		rs := []scard.ReaderState{{
			Reader:       reader,
			CurrentState: currentState,
		}}

		if err := ctx.GetStatusChange(rs, -1); err != nil {
			currentState = scard.StateUnaware
			continue
		}

		if rs[0].EventState&scard.StatePresent != 0 &&
			currentState&scard.StatePresent == 0 {
			handleCard(ctx, reader)
		}

		if rs[0].EventState&scard.StateEmpty != 0 &&
			currentState&scard.StateEmpty == 0 {
			cardMutex.Lock()
			lastCardUID = nil
			cardMutex.Unlock()
			fmt.Println("Card removed")
		}

		currentState = rs[0].EventState
	}
}

//
// ================= CARD =================
//

func handleCard(ctx *scard.Context, reader string) {
	card, err := ctx.Connect(reader, scard.ShareShared, scard.ProtocolAny)
	if err != nil {
		return
	}
	defer card.Disconnect(scard.LeaveCard)

	uid := readUID(card)
	if uid == nil {
		return
	}

	cardMutex.Lock()
	if bytes.Equal(uid, lastCardUID) {
		cardMutex.Unlock()
		return
	}
	lastCardUID = append([]byte{}, uid...)
	cardMutex.Unlock()

	// NTAG
	if ndef, err := readUltralightNDEF(card); err == nil {
		ndefQueue <- NDEFJob{UID: uid, Raw: ndef, Type: "NTAG"}
	}

	// MIFARE
	if ndef, err := readMifareClassicNDEF(card); err == nil {
		ndefQueue <- NDEFJob{UID: uid, Raw: ndef, Type: "MIFARE"}
	}
}

//
// ================= UDP =================
//

func initUDPConnection() error {
	var err error
	udpAddr, err = net.ResolveUDPAddr("udp", fmt.Sprintf("%s:%d", UDP_IP, UDP_PORT))
	if err != nil {
		return err
	}
	udpConn, err = net.DialUDP("udp", nil, udpAddr)
	return err
}

func startGame(data string) {
	udpConnOnce.Do(func() {
		_ = initUDPConnection()
	})
	udpConn.Write([]byte("START|" + data))
	fmt.Println("🎮 START:", data)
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
// ================= NDEF =================
//

func extractNDEF(data []byte) []byte {
	for i := 0; i < len(data)-2; i++ {
		if data[i] == 0x03 {
			l := int(data[i+1])
			if i+2+l <= len(data) {
				return data[i+2 : i+2+l]
			}
		}
	}
	return nil
}

func parseAllNDEF(data []byte) []string {
	var results []string
	buf := bytes.NewBuffer(data)

	for buf.Len() > 0 {
		if buf.Len() < 3 {
			break
		}

		header, _ := buf.ReadByte()
		typeLen, _ := buf.ReadByte()
		payloadLen, _ := buf.ReadByte()

		if int(typeLen)+int(payloadLen) > buf.Len() {
			break
		}

		t := make([]byte, typeLen)
		buf.Read(t)

		p := make([]byte, payloadLen)
		buf.Read(p)

		if string(t) == "T" && len(p) > 1 {
			lang := int(p[0])
			if 1+lang < len(p) {
				results = append(results, string(p[1+lang:]))
			}
		}

		if header&0x40 != 0 {
			break
		}
	}
	return results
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
