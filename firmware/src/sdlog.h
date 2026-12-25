#pragma once
// SD-loggning på ESP TX/RX: all N2K-trafik från båda bussarna plus det kalibratorn själv skickar, i
// YDVR-04-format (samma som Yacht Devices voyage recorder) så att Kölvatten läser filerna direkt.
// Modul: microSD med AMS1117 + 74LVC125A. VCC→VIN (5 V), GND. Stiften står i platformio.ini (DevKit: CS 32, SCK 14, MISO 27, MOSI 13).
// Sitter inget kort i fortsätter allt annat som vanligt.
#include "sdfs.h"
#include <SPI.h>
#include <Preferences.h>
#include "kv_pgns.h"
#ifndef FW_VER
#define FW_VER "dev"
#endif

namespace SdLog {
#ifndef SD_CS
#define SD_CS 5        // standard om inget anges. DevKit (platformio.ini): CS 32, SCK 14, MISO 27, MOSI 13. T-CAN485: CS 13, SCK 14, MISO 2, MOSI 15
#define SD_SCK 18
#define SD_MISO 19
#define SD_MOSI 23
#endif
static const int PIN_CS = SD_CS, PIN_SCK = SD_SCK, PIN_MISO = SD_MISO, PIN_MOSI = SD_MOSI;
static const uint32_t GAP_MS = 10UL * 60 * 1000;        // ny fil efter 10 min utan trafik
static const uint32_t MAX_FILE = 64UL * 1024 * 1024;     // ny fil efter 64 MB
static const uint64_t KEEP_FREE = 200ULL * 1024 * 1024;  // radera äldsta loggar när mindre än 200 MB är ledigt

static bool ok = false, on = true;
static const char *why = "";   // varför kortet inte monterades, visas i appen
static float mhz = 0;
static File f;
static char cur[24] = "";
static uint32_t lastMsg = 0, fileBytes = 0, lastFlush = 0, lastCheck = 0, nextNo = 1, written = 0, dropped = 0;
static uint8_t buf[8192];
static int bn = 0;
static uint8_t ownSrc = 0;
static bool infoDone = false;

static void flushBuf() {
  if (!bn) return;
  if (f) { size_t w = f.write(buf, bn); if ((int)w != bn) { dropped++; ok = false; f.close(); } }
  bn = 0;
}

static void put(const uint8_t *d, int n) {
  if (bn + n > (int)sizeof(buf)) flushBuf();
  if (n > (int)sizeof(buf)) return;
  memcpy(buf + bn, d, n); bn += n; fileBytes += n;
}

static void header(uint32_t pid, uint16_t mm) {
  uint8_t h[6] = {(uint8_t)mm, (uint8_t)(mm >> 8), (uint8_t)pid, (uint8_t)(pid >> 8), (uint8_t)(pid >> 16), (uint8_t)(pid >> 24)};
  put(h, 6);
}

static uint32_t pidOf(uint32_t pgn, uint8_t prio, uint8_t src, uint8_t dst) {
  uint8_t pf = (pgn >> 8) & 0xFF, ps = pgn & 0xFF;
  if (pf < 240) ps = dst;   // PDU1: destination i PS
  return ((uint32_t)(prio & 7) << 26) | ((uint32_t)((pgn >> 16) & 1) << 24) | ((uint32_t)pf << 16) | ((uint32_t)ps << 8) | src;
}

static void cleanup() {
  if (!ok) return;
  while (SDX.totalBytes() - SDX.usedBytes() < KEEP_FREE) {
    File d = SDX.open("/logs"); if (!d) return;
    String oldest; for (File e = d.openNextFile(); e; e = d.openNextFile()) { String n = e.name(); if (!e.isDirectory() && n != cur && (oldest == "" || n < oldest)) oldest = n; e.close(); }
    d.close();
    if (oldest == "") return;
    SDX.remove(String("/logs/") + oldest);
  }
}

static void productInfo(uint8_t src);

static void openNew() {
  cleanup();
  snprintf(cur, sizeof(cur), "L%05lu.DAT", (unsigned long)nextNo);
  Preferences p; p.begin("sd", false); p.putUInt("n", ++nextNo); p.end();
  f = SDX.open(String("/logs/") + cur, FILE_WRITE);
  if (!f) { ok = false; cur[0] = 0; return; }
  fileBytes = 0; infoDone = false;
  uint16_t mm = millis() % 60000;
  uint8_t h[14] = {(uint8_t)mm, (uint8_t)(mm >> 8), 0xFF, 0xFF, 0xFF, 0xFF, 'Y', 'D', 'V', 'R', ' ', 'v', '0', '4'};
  put(h, 14);
}

static void close() { flushBuf(); if (f) f.close(); cur[0] = 0; }

// Ett meddelande till loggen. src = avsändare på bussen (vår egen adress för det vi skickar).
static void rec(const tN2kMsg &m, uint8_t src) {
  if (!ok || !on) return;
  uint32_t p = m.PGN;
  if (!kvKnown(p)) return;
  uint32_t now = millis();
  if (!f) openNew();
  if (!f) return;
  lastMsg = now;
  if (!infoDone && ownSrc) { infoDone = true; productInfo(ownSrc); }
  uint16_t mm = now % 60000;
  header(pidOf(p, m.Priority, src, m.Destination), mm);
  if (p == 59904UL) { uint8_t d[3] = {0xFF, 0xFF, 0xFF}; for (int i = 0; i < 3 && i < m.DataLen; i++) d[i] = m.Data[i]; put(d, 3); }
  else if (kvFast(p)) { static uint8_t seq = 0; uint8_t h2[2] = {(uint8_t)((seq++ & 7) << 5), (uint8_t)m.DataLen}; put(h2, 2); put(m.Data, m.DataLen); }
  else { uint8_t d[8]; memset(d, 0xFF, 8); memcpy(d, m.Data, m.DataLen < 8 ? m.DataLen : 8); put(d, 8); }
  written++;
  if (fileBytes > MAX_FILE) close();
}

// Kalibratorn presenterar sig i loggen så att Kölvatten kan skilja kalibrerat från rått
static void productInfo(uint8_t src) {
  tN2kMsg m; m.Init(6, 126996UL, src, 0xFF);
  m.Add2ByteUInt(2100); m.Add2ByteUInt(100);
  m.AddStr("Spruce Hill Calibrator", 32); m.AddStr(FW_VER, 32); m.AddStr("3", 32); m.AddStr("VAGA", 32);
  m.AddByte(1); m.AddByte(1);
  infoDone = true; rec(m, src);
}

static bool mount() {
#if defined(SD_MMC_CLK)
  // Kortplatsen på skärmkortet: SDIO med fyra databitar
  static bool pins = false;
  if (!pins) { SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0, SD_MMC_D1, SD_MMC_D2, SD_MMC_D3); pins = true; }
  if (SD_MMC.begin("/sdcard", false, false, 20000)) { why = ""; mhz = 20; return true; }
  why = "hittar inget kort i kortplatsen (FAT32?)"; return false;
#else
  // Prova lägre klockfart om det inte går: långa kopplingssladdar och vissa moduler klarar inte 20 MHz
  static bool spi = false;
  if (!spi) { SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS); spi = true; }
  static const uint32_t hz[] = {20000000, 8000000, 4000000, 1000000};
  for (uint32_t f : hz) {
    if (SD.begin(PIN_CS, SPI, f)) {
      mhz = f / 1000000.0f;
      if (SD.cardType() == CARD_NONE) { SD.end(); why = "kortet svarar inte"; continue; }
      why = ""; return true;
    }
    SD.end();
  }
  why = "hittar inget kort (koppling, 5 V eller FAT32?)";
  return false;
#endif
}

// Nästa filnummer efter det högsta på kortet, så att en fil aldrig skrivs över (t.ex. om inställningarna nollställts
// eller kortet flyttats från en annan kalibrator)
static void nextFromCard() {
  File d = SDX.open("/logs"); if (!d) return;
  uint32_t hi = 0;
  for (File e = d.openNextFile(); e; e = d.openNextFile()) {
    const char *n = e.name(); const char *b = strrchr(n, '/'); b = b ? b + 1 : n;
    if (b[0] == 'L') { uint32_t v = strtoul(b + 1, nullptr, 10); if (v > hi) hi = v; }
    e.close();
  }
  d.close();
  if (hi + 1 > nextNo) nextNo = hi + 1;
}

static void begin(uint8_t own) {
  ownSrc = own;
  Preferences p; p.begin("sd", true); on = p.getBool("on", true); nextNo = p.getUInt("n", 1); p.end();
  ok = mount();
  if (!ok) { Serial.printf("SD: %s\n", why); return; }
  SDX.mkdir("/logs");
  nextFromCard();
  Serial.printf("SD: %llu MB, %llu MB använt\n", SDX.totalBytes() >> 20, SDX.usedBytes() >> 20);
}

static void tick() {
  uint32_t now = millis();
  if (!ok) { if (now - lastCheck > 15000) { lastCheck = now; ok = mount(); if (ok) { SDX.mkdir("/logs"); nextFromCard(); } } return; }
  if (f && now - lastFlush > 2000) { lastFlush = now; flushBuf(); if (f) f.flush(); }
  if (f && now - lastMsg > GAP_MS) close();
}

static void setOn(bool v) { on = v; Preferences p; p.begin("sd", false); p.putBool("on", v); p.end(); if (!v) close(); }
}  // namespace SdLog
