package main

import (
	"bytes"
	"encoding/hex"
	"fmt"
	"log"
	"net"
	"os"
	"sync"
	"sync/atomic"
	"time"
	"io"
	"strings"

	"github.com/ebfe/scard"
)

const (
	UDP_DEFAULT_IP = "127.0.0.1"
	UDP_PORT = 1337

	// Limites optimisées pour vitesse maximale
	MAX_ULTRALIGHT_PAGES = 20
	MAX_MIFARE_BLOCKS    = 48
	WORKER_POOL_SIZE     = 4 // Pool de workers pour traitement parallèle
)

var (
	UDP_IP string
	lastCardUID atomic.Value // []byte
	udpConn     *net.UDPConn

	// Cache des authentifications
	authCache sync.Map

	// Channel optimisé avec buffer pour éviter les blocages
	ndefQueue = make(chan *NDEFJob, 32)

	// Pool pour réutiliser les jobs
	jobPool = sync.Pool{
		New: func() interface{} {
			return &NDEFJob{}
		},
	}

	// Statistiques
	stats struct {
		totalCards    uint64
		processedJobs uint64
		droppedJobs   uint64
	}

	// Loggers avec préfixes
	logInfo    *log.Logger
	logErr     *log.Logger
	logDebug   *log.Logger
	logWarning *log.Logger
)

type cachedAuth struct {
	slot int
	mode byte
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
	// Initialiser les loggers
	logInfo = log.New(os.Stdout, "[INFO]    ", log.LstdFlags)
	logErr = log.New(os.Stderr, "[ERROR]   ", log.LstdFlags)
	logWarning = log.New(os.Stdout, "[WARNING] ", log.LstdFlags)
	
	// Debug désactivé par défaut, activer avec DEBUG=1
	if os.Getenv("DEBUG") == "1" {
		logDebug = log.New(os.Stdout, "[DEBUG]   ", log.LstdFlags)
	} else {
		logDebug = log.New(io.Discard, "", 0)
	}

	logInfo.Println("NFC Reader starting...")

	// Démarrer le pool de workers
	for i := 0; i < WORKER_POOL_SIZE; i++ {
		go ndefWorker(i)
	}

	// Initialiser UDP
	UDP_IP = os.Getenv("UDP_IP")
	if UDP_IP == "" {
		UDP_IP = UDP_DEFAULT_IP
	}
	if err := initUDP(); err != nil {
		logErr.Printf("UDP init failed: %v", err)
		return
	} else {
		logDebug.Printf("UDP init %s:%d", UDP_IP, UDP_PORT)
	}

	// Boucle principale
	for {
		if err := runCardReader(); err != nil {
			logErr.Printf("Card reader error: %v, restarting in 2s", err)
			time.Sleep(2 * time.Second)
		}
	}
}

//
// ================= WORKERS ASYNC =================
//

func ndefWorker(id int) {
	for job := range ndefQueue {
		processNDEFJob(job)
		
		// Remettre le job dans le pool
		job.UID = nil
		job.Raw = nil
		jobPool.Put(job)
		
		atomic.AddUint64(&stats.processedJobs, 1)
	}
}

func processNDEFJob(job *NDEFJob) {
	// DUMP complet avec structure détaillée
	logDebug.Printf("NDEF [%s] UID=%s LEN=%d", 
		job.Type, 
		hex.EncodeToString(job.UID),
		len(job.Raw))

	// Parser et envoyer tous les records
	records := parseAllNDEF(job.Raw)
	
	if len(records) == 0 {
		logWarning.Println("No valid text records found")
		return
	}

	for i, record := range records {
		logDebug.Printf("Record[%d]: %s", i+1, record)
		sendGame(record)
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
		return fmt.Errorf("No NFC reader")
	}

	reader := readers[0]
	logDebug.Printf("Using reader: %s", reader)
	logInfo.Println("NFC reader ready, waiting for cards...")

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

		// Carte détectée
		if rs[0].EventState&scard.StatePresent != 0 && currentState&scard.StatePresent == 0 {
			handleCardFast(ctx, reader)
		}

		// Carte retirée
		if rs[0].EventState&scard.StateEmpty != 0 && currentState&scard.StateEmpty == 0 {
			lastCardUID.Store([]byte(nil))
		}

		currentState = rs[0].EventState
	}
}

//
// ================= TRAITEMENT CARTE OPTIMISÉ =================
//

func handleCardFast(ctx *scard.Context, reader string) {
	// Connexion rapide
	card, err := ctx.Connect(reader, scard.ShareShared, scard.ProtocolAny)
	if err != nil {
		logErr.Printf("Failed to connect to card: %v", err)
		return
	}
	defer card.Disconnect(scard.LeaveCard)

	// Lire UID pour déduplication
	uid := readUID(card)
	logInfo.Printf("Card detected (UID=%X)", uid)

	if uid == nil {
		logErr.Println("Failed to read UID")
		return
	}
	
	if isDuplicate(uid) {
		logDebug.Println("Duplicate card detected, skipping")
		return
	}

	atomic.AddUint64(&stats.totalCards, 1)

	var responded uint32
	// Lire NTAG et Mifare en parallèle
	var wg sync.WaitGroup
	wg.Add(2)

	// NTAG
	go func() {
		defer wg.Done()
		if ndef := tryReadUltralight(card); ndef != nil {
			atomic.StoreUint32(&responded, 1)
			submitJob(uid, ndef, "NTAG")
		}
	}()

	// MIFARE
	go func() {
		defer wg.Done()
		if ndef := tryReadMifare(card, uid); ndef != nil {
			atomic.StoreUint32(&responded, 1)
			submitJob(uid, ndef, "MIFARE")
		}
	}()
	
	wg.Wait()

	if atomic.LoadUint32(&responded) == 0 {
		logWarning.Printf(
			"No NDEF response (UID=%X)",
			uid,
		)
	}
}

func submitJob(uid, ndef []byte, cardType string) {
	job := jobPool.Get().(*NDEFJob)
	job.UID = append([]byte(nil), uid...)
	job.Raw = append([]byte(nil), ndef...)
	job.Type = cardType

	// Envoi non-bloquant
	select {
	case ndefQueue <- job:
		// Job envoyé
	default:
		// Queue pleine - log et drop
		atomic.AddUint64(&stats.droppedJobs, 1)
		logWarning.Println("Queue full, job dropped")
		jobPool.Put(job)
	}
}

//
// ================= LECTURE OPTIMISÉE =================
//

func tryReadUltralight(card *scard.Card) []byte {
	data := make([]byte, 0, 96)

	for page := 4; page < MAX_ULTRALIGHT_PAGES; page += 4 {
		resp, err := card.Transmit([]byte{0xFF, 0xB0, 0x00, byte(page), 0x10})

		if err != nil || len(resp) < 2 || resp[len(resp)-2] != 0x90 {
			break
		}

		chunk := resp[:len(resp)-2]
		data = append(data, chunk...)

		if bytes.IndexByte(chunk, 0xFE) != -1 {
			break
		}
	}

	return extractNDEF(data)
}

func tryReadMifare(card *scard.Card, uid []byte) []byte {
	data := make([]byte, 0, 512)
	uidKey := fmt.Sprintf("%x", uid)
	sectors := make(map[byte]bool)

	for block := byte(4); block < MAX_MIFARE_BLOCKS; block++ {
		if (block+1)%4 == 0 {
			continue
		}

		sector := block / 4
		if !sectors[sector] {
			if !authFast(card, block, sector, uidKey) {
				break
			}
			sectors[sector] = true
		}

		resp, err := card.Transmit([]byte{0xFF, 0xB0, 0x00, block, 0x10})
		if err != nil || len(resp) < 18 || resp[len(resp)-2] != 0x90 {
			break
		}

		chunk := resp[:16]
		data = append(data, chunk...)

		if bytes.IndexByte(chunk, 0xFE) != -1 {
			break
		}
	}

	return extractNDEF(data)
}

//
// ================= AUTHENTIFICATION =================
//

var keys = [3][6]byte{
	{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
	{0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5},
	{0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5},
}

func authFast(card *scard.Card, block, sector byte, uidKey string) bool {
	cacheKey := uidKey + string(rune(sector))

	// Check cache
	if val, ok := authCache.Load(cacheKey); ok {
		cached := val.(cachedAuth)
		if tryAuth(card, block, cached.slot, cached.mode) {
			return true
		}
	}

	// Essayer toutes les clés
	for slot := 0; slot < 3; slot++ {
		load := [11]byte{0xFF, 0x82, 0x00, byte(slot), 0x06}
		copy(load[5:], keys[slot][:])

		resp, _ := card.Transmit(load[:])
		if resp == nil || len(resp) < 2 || resp[len(resp)-2] != 0x90 {
			continue
		}

		for _, mode := range [2]byte{0x60, 0x61} {
			if tryAuth(card, block, slot, mode) {
				authCache.Store(cacheKey, cachedAuth{slot: slot, mode: mode})
				return true
			}
		}
	}
	return false
}

func tryAuth(card *scard.Card, block byte, slot int, mode byte) bool {
	apdu := [10]byte{0xFF, 0x86, 0x00, 0x00, 0x05, 0x01, 0x00, block, mode, byte(slot)}
	resp, _ := card.Transmit(apdu[:])
	return resp != nil && len(resp) >= 2 && resp[len(resp)-2] == 0x90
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

func isDuplicate(uid []byte) bool {
	last := lastCardUID.Load()
	if last != nil {
		if bytes.Equal(uid, last.([]byte)) {
			return true
		}
	}
	lastCardUID.Store(append([]byte(nil), uid...))
	return false
}

//
// ================= NDEF PARSING =================
//

func extractNDEF(data []byte) []byte {
	n := len(data) - 2
	for i := 0; i < n; i++ {
		if data[i] == 0x03 {
			l := int(data[i+1])
			if l > 0 && i+2+l <= len(data) {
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

		// Parser les records de type Text
		if len(t) == 1 && t[0] == 'T' && len(p) > 1 {
			langLen := int(p[0] & 0x3F)
			if 1+langLen < len(p) {
				results = append(results, string(p[1+langLen:]))
			}
		}

		// Message End flag
		if header&0x40 != 0 {
			break
		}
	}
	return results
}

//
// ================= UDP =================
//

func initUDP() error {
	addr, err := net.ResolveUDPAddr("udp", fmt.Sprintf("%s:%d", UDP_IP, UDP_PORT))
	if err != nil {
		logErr.Printf("Connect to UDP %s:%d %v", UDP_IP, UDP_PORT, err)
		return err
	}
	udpConn, err = net.DialUDP("udp", nil, addr)
	if err != nil {
		logErr.Printf("Connect to UDP %s:%d %v", UDP_IP, UDP_PORT, err)
		return err
	}
	return nil
}

func sendGame(data string) {
	if udpConn == nil {
		logErr.Println("UDP connection not available")
		return
	}

	// Validation du format <system>|<path_rom>
	parts := strings.Split(data, "|")
	
	if len(parts) != 2 {
		logErr.Printf("Invalid game format (expected <system>|<path_rom>): %q", data)
		return
	}

	system := strings.TrimSpace(parts[0])
	path := strings.TrimSpace(parts[1])

	msg := []byte("START|" + system + "|" + path)

	_, err := udpConn.Write(msg)
	if err != nil {
		logErr.Printf("UDP write failed: %v", err)
		return
	}

	logInfo.Printf("Sent game: system=%s rom=%s", system, path)
}
