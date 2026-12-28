// N2K-kalibrator v3
// Läser vind, fart genom vatten, kurs, djup, krängning och GPS från NMEA 2000,
// kalibrerar och skickar ut igen. Seglingsapp för platta på http://192.168.4.1/
// All kalibrerings- och analyslogik finns i core.h.

#include <Arduino.h>
#include <math.h>

#ifndef CAN_TX
#define CAN_TX 5
#endif
#ifndef CAN_RX
#define CAN_RX 4
#endif
#define ESP32_CAN_TX_PIN ((gpio_num_t)CAN_TX)
#define ESP32_CAN_RX_PIN ((gpio_num_t)CAN_RX)
#if BOARD_S3DISP
#include "NMEA2000_twai.h"   // ESP32-S3: chipets CAN via ESP-IDF:s TWAI-drivrutin
#else
#include <NMEA2000_esp32.h>
#endif
#include <N2kMessages.h>

#if DUAL_BUS
#include <NMEA2000_mcp.h>
#define MCP_CS_PIN  15
#define MCP_INT_PIN 27
#define MCP_CLOCK   MCP_8MHz
#endif

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <driver/gpio.h>
#include <esp_netif.h>
static void apNoGateway();
#include <ArduinoOTA.h>
#include <vector>
#include <ArduinoJson.h>
#include "core.h"
#include "page_app.h"
#include "page_menu.h"
#include "page_settings.h"
#include "page_devices.h"
#include "page_test.h"
#include <LittleFS.h>
#include "sdlog.h"
#include "replay.h"
#include "ydvr.h"
// Simulatorn (längre ner) och uppspelningen ersätter givarna: riktiga data används inte, och utdata kan stängas av.
namespace Sim { static bool on = false, out = true, hum = true; static const uint32_t GODIVA = 265123451UL; }
static uint32_t bootCount = 0;   // antal starter (sparas i prefs "sys")
static inline bool fakeIn() { return Replay::on || Sim::on; }
static inline bool fakeMute() { return (Replay::on && !Replay::out) || (Sim::on && !Sim::out); }

using namespace core;

static const char *AP_SSID = "N2K-Calibrator";
static const char *AP_PASS_DEFAULT = "sailing1234";   // fabriksläge – byt under Inställningar
static String apPass, staSsid;   // staSsid = båtens nät som är inlagt
#if BOARD_S3DISP
static const int LOG_RECORDS = 6 * 3600;   // 6 h vid 1 Hz – skärmkortet har 8 MB PSRAM
tNMEA2000_twai MainBus(ESP32_CAN_TX_PIN, ESP32_CAN_RX_PIN);
#else
static const int LOG_RECORDS = 3600;   // 1 h vid 1 Hz (halveras automatiskt om minnet inte räcker)
tNMEA2000_esp32 MainBus(ESP32_CAN_TX_PIN, ESP32_CAN_RX_PIN);
#endif
#if DUAL_BUS
tNMEA2000_mcp SensorBus(MCP_CS_PIN, MCP_CLOCK, MCP_INT_PIN);
#endif

const unsigned long TxPGNs[] PROGMEM = {128000L, 130306L, 128259L, 127250L, 128267L, 130310L, 130311L, 130312L, 130316L, 130313L, 129039L, 129809L, 129810L, 0};

WebServer web(80);

// Lägen: bara lyssna (skickar inget på bussen) och delad buss via ESP RX på serieporten
bool listenOnly = false, listenPref = false, busOpen = false;
bool oneBus = false;   // "En buss" (t.ex. B&G): läs givarna och skicka kalibrerat på samma buss, även om ESP RX är ansluten
#if defined(LINK_RX) && defined(LINK_TX)
#define HAS_LINK 1
#else
#define HAS_LINK 0
#endif
uint32_t linkT = 0, linkMsgs = 0;
char bIp[16] = "", bVer[16] = "";   // ESP RX:s adress och version (från livstecknet)
#ifndef FW_VER
#define FW_VER "dev"
#endif
#if BOARD_S3DISP
#define HW_ID "s3disp"   // appen väljer firmwarefil efter detta
#elif BOARD_TCAN485
#define HW_ID "tcan485"
#else
#define HW_ID "devkit"
#endif
static void canHwListenOnly(bool on);
static inline bool splitActive() { return !oneBus && (DUAL_BUS || (linkT && millis() - linkT < 5000)); }
Preferences prefs;
Cal cal;
Live live;
Analysis A;

static inline double nz(double v) { return N2kIsNA(v) ? NAN : v; }
static inline bool srcOk(uint8_t want, uint8_t got) { return want == 255 || want == got; }
static inline double toDeg(double rad) { return N2kIsNA(rad) ? NAN : RadToDeg(rad); }
static inline double toKn(double ms) { return N2kIsNA(ms) ? NAN : ms * 1.943844; }
static inline double fromDeg(double d) { return isnan(d) ? N2kDoubleNA : DegToRad(d); }
static inline double fromKn(double k) { return isnan(k) ? N2kDoubleNA : k / 1.943844; }

// ---------- Spara / läsa ----------
void saveCal() { prefs.begin("cal", false); prefs.putBytes("c", &cal, sizeof(cal)); prefs.end(); }
void loadCal() {
  bool migrated = false;
  prefs.begin("cal", true);
  size_t n = prefs.getBytesLength("c");
  if (n == sizeof(cal)) { Cal t; prefs.getBytes("c", &t, sizeof(t)); if (t.version == CAL_VERSION) cal = t; }
  else if (n > 0 && n < sizeof(cal)) {
    // Äldre versioner är en början av strukturen. Behåll fälten de har, resten får standardvärden.
    // Version 5: till och med sendTrue. Version 6: till och med vattentemperaturen (före vindstyrketabellerna). Version 7: före GPS-antennens plats. Version 8: före två GPS-källor.
    uint8_t buf[sizeof(Cal)]; prefs.getBytes("c", buf, n);
    size_t keep = buf[0] == 5 ? offsetof(Cal, sendTrue) + sizeof(bool) : buf[0] == 6 ? offsetof(Cal, twsBands) : buf[0] == 7 ? offsetof(Cal, gpsAft) : buf[0] == 8 ? offsetof(Cal, gpsSrc1) : buf[0] == 9 ? offsetof(Cal, srcCog) : buf[0] == 10 ? offsetof(Cal, leeOn) : buf[0] == 11 ? offsetof(Cal, leeShow) : buf[0] == 12 ? offsetof(Cal, twistOn) : 0;
    if (keep && n >= keep) { Cal t; memcpy(&t, buf, keep); t.version = CAL_VERSION; cal = t; migrated = true; }
  }
  prefs.end();
  if (migrated) saveCal();
}
void savePolar() {
  prefs.begin("polar", false); prefs.putBytes("p", &A.polar.v, sizeof(A.polar.v));
  prefs.putBytes("b", &A.polT[0].v, sizeof(A.polT[0].v)); prefs.putBytes("s", &A.polT[1].v, sizeof(A.polT[1].v)); prefs.end(); A.polarDirty = false;
}
void loadPolar() {
  prefs.begin("polar", true);
  if (prefs.getBytesLength("p") == sizeof(A.polar.v)) prefs.getBytes("p", &A.polar.v, sizeof(A.polar.v));
  if (prefs.getBytesLength("b") == sizeof(A.polT[0].v)) prefs.getBytes("b", &A.polT[0].v, sizeof(A.polT[0].v));
  if (prefs.getBytesLength("s") == sizeof(A.polT[1].v)) prefs.getBytes("s", &A.polT[1].v, sizeof(A.polT[1].v));
  prefs.end();
  A.polarCells = 0; for (auto &r : A.polar.v) for (auto x : r) if (x) A.polarCells++;
}


// ---------- Enhetslista och NMEA-flöde ----------
// Varje mottaget meddelande noteras per buss och källadress: senaste data per PGN (för appens
// enhetslista), adressanspråk (60928, tillverkare/typ) och produktinfo (126996, modell/version).
// Plotterbussen (0) kan kalibratorn fråga själv; givarbussen (1) hörs bara (ESP RX skickar ingen data
// där, den syns bara som enhet i plotterns enhetslista).
// Flödet är en ringbuffert med de senaste meddelandena, även de kalibratorn skickar (buss 2).
static const int DEV_N = 24, DEV_PG = 12, DEV_D = 24, FLOW_N = 160, FLOW_D = 24;
struct DevPgn { uint32_t pgn = 0, n = 0, t = 0; uint8_t len = 0; uint8_t d[DEV_D]; };
struct Dev {
  uint8_t bus = 0xFF, addr = 0; uint32_t last = 0, n = 0;
  uint64_t name = 0; bool hasName = false, hasProd = false;
  char model[33] = "", sw[25] = "", serial[25] = "";
  uint8_t req = 0; uint32_t reqT = 0;
  DevPgn pg[DEV_PG];
};
struct FlowRec { uint32_t seq = 0, t = 0, pgn = 0; uint8_t bus = 0, src = 0, dst = 0, len = 0; uint8_t d[FLOW_D]; };
static Dev devs[DEV_N];
static FlowRec flowBuf[FLOW_N];
static uint32_t flowSeq = 0, devGlobalReqT = 0, devViewT = 0;

static void flowPush(const tN2kMsg &m, uint8_t bus, uint8_t src) {
  FlowRec &f = flowBuf[flowSeq % FLOW_N];
  f.seq = ++flowSeq; f.t = millis(); f.pgn = m.PGN; f.bus = bus; f.src = src; f.dst = m.Destination;
  f.len = m.DataLen > 255 ? 255 : m.DataLen;
  memcpy(f.d, m.Data, m.DataLen < FLOW_D ? m.DataLen : FLOW_D);
}

static Dev *devFind(uint8_t bus, uint8_t addr) {
  Dev *free_ = nullptr, *oldest = &devs[0];
  for (auto &d : devs) {
    if (d.bus == bus && d.addr == addr) return &d;
    if (d.bus == 0xFF && !free_) free_ = &d;
    if (d.last < oldest->last) oldest = &d;
  }
  Dev *d = free_ ? free_ : oldest;
  *d = Dev(); d->bus = bus; d->addr = addr;
  return d;
}

// Text ur produktinfo: fältet är utfyllt med 0x00, 0xFF eller blanksteg
static void devStr(char *dst, int cap, const unsigned char *src, int len) {
  int k = 0;
  for (int i = 0; i < len && k < cap - 1; i++) {
    unsigned char c = src[i];
    if (c == 0 || c == 0xFF) break;
    dst[k++] = (c >= 32 && c < 127) ? (char)c : '?';
  }
  while (k > 0 && dst[k - 1] == ' ') k--;
  dst[k] = 0;
}

static void devNote(const tN2kMsg &m, uint8_t bus) {
  flowPush(m, bus, m.Source);
  if (m.Source > 251) return;
  uint32_t now = millis();
  Dev *d = devFind(bus, m.Source);
  if (m.PGN == 60928L && m.DataLen >= 8) {
    uint64_t nm = 0;
    for (int i = 7; i >= 0; i--) nm = (nm << 8) | m.Data[i];
    if (d->hasName && d->name != nm) { uint8_t b = d->bus, a = d->addr; *d = Dev(); d->bus = b; d->addr = a; }   // ny enhet på adressen
    d->name = nm; d->hasName = true;
  } else if (m.PGN == 126996L && m.DataLen >= 132) {
    devStr(d->model, sizeof(d->model), m.Data + 4, 32);
    devStr(d->sw, sizeof(d->sw), m.Data + 36, 32);
    devStr(d->serial, sizeof(d->serial), m.Data + 100, 32);
    d->hasProd = true;
  }
  d->last = now; d->n++;
  DevPgn *p = nullptr, *old = &d->pg[0];
  for (auto &q : d->pg) {
    if (q.n && q.pgn == m.PGN) { p = &q; break; }
    if (!q.n) { if (!p) p = &q; continue; }
    if (q.t < old->t) old = &q;
  }
  if (!p || (p->n && p->pgn != m.PGN)) { p = old; *p = DevPgn(); }
  if (!p->n) p->pgn = m.PGN;
  p->n++; p->t = now; p->len = m.DataLen > 255 ? 255 : m.DataLen;
  memcpy(p->d, m.Data, m.DataLen < DEV_D ? m.DataLen : DEV_D);
}

// Fråga enheter på plotterbussen om adressanspråk och produktinfo (bara när någon tittar på listan)
static void devRequests() {
  uint32_t now = millis();
  if (listenOnly || !busOpen || !devViewT || now - devViewT > 15000) return;
  tN2kMsg r;
  if (!devGlobalReqT || now - devGlobalReqT > 60000) {
    devGlobalReqT = now;
    SetN2kPGN59904(r, 0xFF, 60928L);             // alla: skicka adressanspråk
    MainBus.SendMsg(r);
    return;
  }
  for (auto &d : devs) {
    if (d.bus != 0 || d.addr == MainBus.GetN2kSource() || (d.hasName && d.hasProd) || d.req >= 3 || now - d.reqT < 3000) continue;
    if (now - d.last > 30000) continue;
    d.req++; d.reqT = now;
    SetN2kPGN59904(r, d.addr, d.hasName ? 126996L : 60928L);
    MainBus.SendMsg(r);
    return;                                      // en fråga åt gången
  }
}

// Sätt CAN-styrenheten i hårdvarans lyssningsläge (SJA1000 LOM): den skickar varken data,
// kvittenser (ACK) eller felramar – helt osynlig på bussen.
static void canHwListenOnly(bool on) {
#if BOARD_S3DISP
  MainBus.setListenOnly(on);
#else
  MODULE_CAN->MOD.B.RM = 1;
  MODULE_CAN->MOD.B.LOM = on ? 1 : 0;
  MODULE_CAN->MOD.B.RM = 0;
#endif
}

// ---------- Skicka ----------
static bool sendMain(tN2kMsg &m) { if (listenOnly || !busOpen || fakeMute()) return false; if (MainBus.SendMsg(m)) { live.tx++; flowPush(m, 2, MainBus.GetN2kSource()); SdLog::rec(m, MainBus.GetN2kSource()); return true; } return false; }
static bool isManagementPGN(unsigned long p) {
  switch (p) { case 59392L: case 59904L: case 60160L: case 60416L: case 60928L: case 65240L:
    case 126208L: case 126464L: case 126993L: case 126996L: case 126998L: return true; }
  return false;
}
// Tillverkarspecifika meddelanden (t.ex. Raymarines autopilot-, larm- och skärmsynk) hör ihop med
// avsändarens tillverkare och adress. Skickade vidare med kalibratorns adress blir de fel för plottern
// (t.ex. autopilotläge och larm från en okänd enhet), så de skickas aldrig vidare.
static bool isProprietaryPGN(unsigned long p) {
  return p == 61184L || (p >= 65280L && p <= 65535L) || p == 126720L || (p >= 130816L && p <= 131071L);
}
static bool passthrough(const tN2kMsg &m) {
  // Bara när givarna sitter på en egen buss (MCP2515 eller ESP RX) ska övrig data skickas vidare
  if (listenOnly || !busOpen) return false;
  if (fakeIn()) { if (fakeMute()) return false; }   // uppspelning/simulator: allt går ut till skärmarna, även med en buss
  else if (!splitActive()) return false;
  if (m.Destination != 0xFF || isManagementPGN(m.PGN) || isProprietaryPGN(m.PGN)) return false;
  tN2kMsg copy = m; if (MainBus.SendMsg(copy)) { live.pass++; flowPush(copy, 2, MainBus.GetN2kSource()); return true; }
  return false;
}

// ---------- Testsidan (/test): vad går faktiskt ut till plottern ----------
// Senast skickade värde per storhet (pass = skickat vidare oförändrat). Testläget lägger på en tydlig
// avvikelse i 30 s så att man ser på plottern att den visar kalibratorns värden. Djupet visas då grundare.
enum { Q_AWA, Q_AWS, Q_STW, Q_HDG, Q_DEP, Q_TMP, Q_N };
static const char *const QKEY[Q_N] = {"awa", "aws", "stw", "hdg", "dep", "tmp"};
static const double TEST_OFS[Q_N] = {15, 5, 1.0, 15, -1.0, 3};   // ° , kn, kn, °, m, °C
struct OutVal { double v = NAN; uint32_t t = 0, n = 0; bool pass = false; };
static OutVal outv[Q_N];
static int testQ = -1; static uint32_t testUntil = 0;
static inline bool testOn(int q) { return testQ == q && (int32_t)(testUntil - millis()) > 0; }
static inline double testOfs(int q) { return testOn(q) ? TEST_OFS[q] : 0; }
static inline void outNote(int q, double v, bool pass) { OutVal &o = outv[q]; o.v = v; o.t = millis(); o.n++; o.pass = pass; }


// ---------- AIS-mål ----------
struct AisT { uint32_t mmsi = 0; double lat = NAN, lon = NAN, cog = NAN, sog = NAN, hdg = NAN; char name[21] = ""; uint32_t t = 0; uint8_t cls = 0; };
static const int AIS_N = 80;
static AisT ais[AIS_N];
static AisT *aisSlot(uint32_t mmsi, bool create) {
  AisT *oldest = &ais[0];
  for (auto &a : ais) { if (a.mmsi == mmsi) return &a; if (a.t < oldest->t) oldest = &a; }
  if (!create) return nullptr;
  *oldest = AisT(); oldest->mmsi = mmsi; return oldest;
}
static void aisPos(uint32_t mmsi, double la, double lo, double cog, double sog, double hdg, uint8_t cls) {
  if (N2kIsNA(la) || N2kIsNA(lo) || mmsi == 0) return;
  AisT *a = aisSlot(mmsi, true);
  a->lat = la; a->lon = lo; a->cog = toDeg(cog); a->sog = toKn(sog); a->hdg = toDeg(hdg); a->cls = cls; a->t = millis();
}
static void aisName(uint32_t mmsi, const char *n) {
  AisT *a = aisSlot(mmsi, false); if (!a) return;
  int k = 0; for (int i = 0; n[i] && k < 20; i++) if (n[i] != '@') a->name[k++] = n[i];
  while (k > 0 && a->name[k - 1] == ' ') k--; a->name[k] = 0;
}

// ---------- Ta emot och kalibrera ----------
static uint32_t followMmsi = 0;                         // följd AIS-båt (se perfTick)
static double perfPct = NAN; static uint32_t perfT = 0;

// ---------- GPS-källor: följ upp till fyra, välj en ----------
struct GpsSrc { uint8_t src = 255; double lat = NAN, lon = NAN, hdop = NAN; int sats = -1; uint32_t t = 0, t25 = 0, t29 = 0; bool noFix = false; };
static GpsSrc gps[4];
static bool gpsFresh(const GpsSrc &g, uint32_t now) { return g.t && now - g.t < 3000 && !g.noFix && !isnan(g.lat); }
static GpsSrc *gpsBySrc(uint8_t s) { for (auto &g : gps) if (g.t && g.src == s) return &g; return nullptr; }
static void gpsPick(uint32_t now) {
  GpsSrc *g1 = cal.gpsSrc1 != 255 ? gpsBySrc(cal.gpsSrc1) : nullptr, *g2 = cal.gpsSrc2 != 255 ? gpsBySrc(cal.gpsSrc2) : nullptr;
  bool f1 = g1 && gpsFresh(*g1, now), f2 = g2 && gpsFresh(*g2, now);
  GpsSrc *best = nullptr;
  if (cal.gpsPick == 1 && f1) best = g1;
  else if (cal.gpsPick == 2 && f2) best = g2;
  else if (f1 && f2) {   // bästa HDOP, med marginal så att den inte hoppar fram och tillbaka
    GpsSrc *cur = live.posSrc == g1->src ? g1 : (live.posSrc == g2->src ? g2 : nullptr), *oth = cur == g1 ? g2 : g1;
    if (!cur) best = (isnan(g2->hdop) || (!isnan(g1->hdop) && g1->hdop <= g2->hdop)) ? g1 : g2;
    else best = (!isnan(oth->hdop) && !isnan(cur->hdop) && oth->hdop < cur->hdop * 0.7) ? oth : cur;
  } else if (f1) best = g1; else if (f2) best = g2;
  else {   // ingen inlagd GPS är aktuell: bäst HDOP bland alla som hörs, och håll kvar den valda om den inte är klart sämre
    GpsSrc *cur = nullptr; for (auto &g : gps) if (g.t && g.src == live.posSrc && gpsFresh(g, now)) cur = &g;
    for (auto &g : gps) {
      if (!gpsFresh(g, now)) continue;
      if (!best) { best = &g; continue; }
      double hb = isnan(best->hdop) ? 99 : best->hdop, hg = isnan(g.hdop) ? 99 : g.hdop;
      if (hg < hb) best = &g;
    }
    if (cur && best && best != cur) { double hc = isnan(cur->hdop) ? 99 : cur->hdop, hb = isnan(best->hdop) ? 99 : best->hdop; if (!(hb < hc * 0.7)) best = cur; }
  }
  if (best) { live.lat = best->lat; live.lon = best->lon; live.posT = best->t; live.posSrc = best->src; }
}
static void gpsNote(uint8_t src, double lat, double lon, double hdop, int sats, bool noFix, bool is29, uint32_t now) {
  GpsSrc *g = gpsBySrc(src);
  if (!g) { g = &gps[0]; for (auto &x : gps) { if (!x.t) { g = &x; break; } if (x.t < g->t) g = &x; } *g = GpsSrc(); g->src = src; }
  // Har källan både 129025 och 129029 används 129025 för positionen (kommer oftare), 129029 för HDOP och satelliter
  if (is29) {
    g->hdop = hdop; g->sats = sats; g->noFix = noFix; g->t29 = now;
    if (!g->t25 || now - g->t25 > 2000) { g->lat = lat; g->lon = lon; g->t = now; }
  } else { g->lat = lat; g->lon = lon; g->t25 = now; g->t = now; if (g->t29 && now - g->t29 > 5000) g->noFix = false; }
  gpsPick(now);
}

// Har den valda GPS-källan skickat COG/SOG nyligen? Då tas COG/SOG bara från den.
static uint32_t cogPosT = 0; static uint8_t cogPosSrc = 255;
static bool cogFromPos(uint32_t now) { return cogPosSrc == live.posSrc && cogPosT && now - cogPosT < 3000; }

void handleMsg(const tN2kMsg &m, bool fromSensors) {
  tN2kMsg out; unsigned char sid; uint32_t now = millis();
  switch (m.PGN) {
    case 130306L: {
      double ws, wa; tN2kWindReference ref;
      if (!ParseN2kPGN130306(m, sid, ws, wa, ref)) break;
      if (ref != N2kWind_Apparent) {
        // Annan enhets sanna vind (t.ex. RSW) – läses för RSW-testet
        static uint32_t waterT = 0;
        if (!N2kIsNA(ws) && !N2kIsNA(wa)) {
          if (ref == N2kWind_True_water || (ref == N2kWind_True_boat && now - waterT > 3000)) {
            if (ref == N2kWind_True_water) waterT = now;
            live.rTws.set(toKn(ws), toKn(ws), m.Source, now); live.rTwa.set(wrap180(toDeg(wa)), wrap180(toDeg(wa)), m.Source, now);
          } else if (ref == N2kWind_True_North) live.rTwd.set(toDeg(wa), toDeg(wa), m.Source, now);
          else if (ref == N2kWind_Magnetic) { double v = variation(cal, live, now); double d = wrap360(toDeg(wa) + (isnan(v) ? 0 : v)); live.rTwd.set(d, d, m.Source, now); }
        }
        if (fromSensors && cal.sendTrue) return;   // två bussar + egen sann vind: släpp inte igenom givarens
        passthrough(m); return;
      }
      if (!cal.enWind || !srcOk(cal.srcWind, m.Source) || N2kIsNA(wa) || N2kIsNA(ws)) {
        // Vindkorrigering av: läs ändå (för appen och RSW-testet) men skicka inget eget
        if (!N2kIsNA(wa) && !N2kIsNA(ws) && srcOk(cal.srcWind, m.Source)) {
          double awa = wrap180(toDeg(wa)), aws = toKn(ws);
          live.awa.set(awa, awa, m.Source, now); live.aws.set(aws, aws, m.Source, now);
        }
        if (passthrough(m) && !N2kIsNA(wa) && !N2kIsNA(ws) && srcOk(cal.srcWind, m.Source)) { outNote(Q_AWA, wrap180(toDeg(wa)), true); outNote(Q_AWS, toKn(ws), true); }
        return;
      }
      double awa = toDeg(wa), aws = toKn(ws), cAwa, cAws;
      calWind(cal, awa, aws, cAwa, cAws, A.twOk ? A.twsS : NAN);   // TWS väljer vindstyrka i det avancerade läget
      live.awa.set(wrap180(awa), cAwa, m.Source, now); live.aws.set(aws, cAws, m.Source, now);
      double sAwa = wrap180(cAwa + testOfs(Q_AWA)), sAws = cAws + testOfs(Q_AWS);
      SetN2kPGN130306(out, sid, fromKn(sAws), DegToRad(wrap360(sAwa)), ref);
      if (sendMain(out)) { outNote(Q_AWA, sAwa, false); outNote(Q_AWS, sAws, false); }
      double lee = leewayAt(cal, cAwa, live.stw.fresh(now) ? live.stw.cal : NAN, live.heel.fresh(now) ? live.heel.cal : NAN);
      static uint32_t tLee = 0;
      if (cal.leeOn && now - tLee >= 1000) {              // avdriften: 128000, och för plottrar som inte visar den (Raymarine) som en temperatur
        tLee = now; tN2kMsg t3; SetN2kPGN128000(t3, sid, DegToRad(lee)); sendMain(t3);
        if (cal.leeShow == 1 || cal.leeShow == 2) { tN2kMsg t4; SetN2kPGN130316(t4, sid, 0, cal.leeShow == 1 ? N2kts_DewPointTemperature : N2kts_ApparentWindChillTemperature, CToKelvin(lee)); sendMain(t4); }
        else if (cal.leeShow == 3) {   // samma PGN som vattentemperaturen ibland: skicka med den kalibrerade, annars blir den streck i plottern
          double wt = live.temp.fresh(now, 10000) ? CToKelvin(live.temp.cal) : N2kDoubleNA;
          tN2kMsg t4; SetN2kPGN130310(t4, sid, wt, CToKelvin(lee)); sendMain(t4);
        }
      }
      if (cal.sendTrue && live.stw.fresh(now)) {          // egen sann vind ur kalibrerade värden, med avdrift om den är på
        double tws, twa; trueWindLee(cAwa, cAws, live.stw.cal, lee, tws, twa);
        double v = variation(cal, live, now);
        bool hOk = live.hdg.fresh(now) && !isnan(v);
        double twd = hOk ? wrap360(live.hdg.cal + v + twa) : NAN;
        if (A.held) {                                     // före start i låg fart: håll den stadiga vinden
          tws = A.hTws; double h = A.hTwd();
          if (!isnan(h)) { twd = h; if (hOk) twa = wrap180(h - live.hdg.cal - v); }
        }
        tN2kMsg t1; SetN2kPGN130306(t1, sid, fromKn(tws), DegToRad(wrap360(twa)), N2kWind_True_water); sendMain(t1);
        if (!isnan(twd)) { tN2kMsg t2; SetN2kPGN130306(t2, sid, fromKn(tws), DegToRad(twd), N2kWind_True_North); sendMain(t2); }
      }
      return;
    }
    case 128259L: {
      double stw, sog; tN2kSpeedWaterReferenceType swrt;
      if (!ParseN2kPGN128259(m, sid, stw, sog, swrt)) break;
      if (!cal.enStw || !srcOk(cal.srcStw, m.Source) || N2kIsNA(stw)) {
        // Fartkorrigering av: visa ändå okorrigerad fart i appen (och använd den till egen sann vind)
        if (!N2kIsNA(stw) && srcOk(cal.srcStw, m.Source)) { double raw = toKn(stw); live.stwPre = raw; live.stw.set(raw, raw, m.Source, now); }
        if (passthrough(m) && !N2kIsNA(stw) && srcOk(cal.srcStw, m.Source)) outNote(Q_STW, toKn(stw), true);
        return;
      }
      double raw = toKn(stw);
      live.stwPre = raw * cal.stwFactor;
      double c = calStw(cal, raw, live.heel.cal, live.heel.fresh(now));
      live.stw.set(raw, c, m.Source, now);
      double sStw = c + testOfs(Q_STW);
      SetN2kPGN128259(out, sid, fromKn(sStw), sog, swrt); if (sendMain(out)) outNote(Q_STW, sStw, false);
      return;
    }
    case 127250L: {
      double h, dev, var; tN2kHeadingReference ref;
      if (!ParseN2kPGN127250(m, sid, h, dev, var, ref)) break;
      if (!N2kIsNA(var)) { live.varBus = toDeg(var); live.varT = now; }
      if (!cal.enHdg || !srcOk(cal.srcHdg, m.Source) || N2kIsNA(h)) {
        if (!N2kIsNA(h) && srcOk(cal.srcHdg, m.Source)) { double raw = toDeg(h); live.hdg.set(raw, raw, m.Source, now); }   // visa ändå
        if (passthrough(m) && !N2kIsNA(h) && srcOk(cal.srcHdg, m.Source)) outNote(Q_HDG, toDeg(h), true);
        return;
      }
      double raw = toDeg(h), c = calHdg(cal, raw);
      live.hdg.set(raw, c, m.Source, now);
      double sHdg = wrap360(c + testOfs(Q_HDG));
      SetN2kPGN127250(out, sid, DegToRad(sHdg), dev, var, ref); if (sendMain(out)) outNote(Q_HDG, sHdg, false);
      return;
    }
    case 128267L: {
      double d, off, range;
      if (!ParseN2kPGN128267(m, sid, d, off, range)) break;
      if (!cal.enDepth || !srcOk(cal.srcDepth, m.Source)) {
        if (srcOk(cal.srcDepth, m.Source))   // visa ändå, med givarens egen offset
          live.depth.set(nz(d), N2kIsNA(d) ? NAN : d + (N2kIsNA(off) ? 0 : off), m.Source, now);
        if (passthrough(m) && !N2kIsNA(d) && srcOk(cal.srcDepth, m.Source)) outNote(Q_DEP, d + (N2kIsNA(off) ? 0 : off), true);
        return;
      }
      double coff = cal.depthSetOffset ? cal.depthOffset : off;
      live.depth.set(nz(d), N2kIsNA(d) ? NAN : d + (N2kIsNA(coff) ? 0 : coff), m.Source, now);
      double sOff = testOn(Q_DEP) ? (N2kIsNA(coff) ? 0 : coff) + TEST_OFS[Q_DEP] : coff;
      SetN2kPGN128267(out, sid, d, sOff, range);
      if (sendMain(out) && !N2kIsNA(d)) outNote(Q_DEP, d + (N2kIsNA(sOff) ? 0 : sOff), false);
      return;
    }
    // ---- Vattentemperatur: 130312/130316 (källa hav), 130310, 130311 (källa hav) ----
    case 130312L: case 130316L: {
      unsigned char inst; tN2kTempSource ts; double t, set;
      bool ok = m.PGN == 130312L ? ParseN2kPGN130312(m, sid, inst, ts, t, set) : ParseN2kPGN130316(m, sid, inst, ts, t, set);
      if (!ok || ts != N2kts_SeaTemperature || N2kIsNA(t) || !srcOk(cal.srcTemp, m.Source)) { passthrough(m); return; }
      double raw = KelvinToC(t), c = cal.enTemp ? raw + cal.tempOffset : raw;
      live.temp.set(raw, c, m.Source, now);
      if (!cal.enTemp) { if (passthrough(m)) outNote(Q_TMP, raw, true); return; }
      c += testOfs(Q_TMP);
      if (m.PGN == 130312L) SetN2kPGN130312(out, sid, inst, ts, CToKelvin(c), set);
      else SetN2kPGN130316(out, sid, inst, ts, CToKelvin(c), set);
      if (sendMain(out)) outNote(Q_TMP, c, false);
      return;
    }
    case 130310L: {
      double wt, air, pr;
      if (!ParseN2kPGN130310(m, sid, wt, air, pr) || N2kIsNA(wt) || !srcOk(cal.srcTemp, m.Source)) { passthrough(m); return; }
      double raw = KelvinToC(wt), c = cal.enTemp ? raw + cal.tempOffset : raw;
      live.temp.set(raw, c, m.Source, now);
      if (!cal.enTemp) { if (passthrough(m)) outNote(Q_TMP, raw, true); return; }
      c += testOfs(Q_TMP);
      SetN2kPGN130310(out, sid, CToKelvin(c), air, pr); if (sendMain(out)) outNote(Q_TMP, c, false);
      return;
    }
    case 130311L: {
      tN2kTempSource ts; tN2kHumiditySource hs; double t, hum, pr;
      if (!ParseN2kPGN130311(m, sid, ts, t, hs, hum, pr) || ts != N2kts_SeaTemperature || N2kIsNA(t) || !srcOk(cal.srcTemp, m.Source)) { passthrough(m); return; }
      double raw = KelvinToC(t), c = cal.enTemp ? raw + cal.tempOffset : raw;
      live.temp.set(raw, c, m.Source, now);
      if (!cal.enTemp) { if (passthrough(m)) outNote(Q_TMP, raw, true); return; }
      c += testOfs(Q_TMP);
      SetN2kPGN130311(out, sid, ts, CToKelvin(c), hs, hum, pr); if (sendMain(out)) outNote(Q_TMP, c, false);
      return;
    }
    case 127245L: {   // Rodervinkel (autopilotens roderlägesgivare) – läses, skickas inte om
      double rp; unsigned char ins; tN2kRudderDirectionOrder dor; double ao;
      if (ParseN2kRudder(m, rp, ins, dor, ao) && ins == 0 && !N2kIsNA(rp) && srcOk(cal.srcRud, m.Source)) { live.rud = toDeg(rp); live.rudT = now; }
      break;
    }
    case 127257L: {   // Krängning och stampning – läses, skickas inte om
      double yaw, pitch, roll;
      if (ParseN2kPGN127257(m, sid, yaw, pitch, roll) && srcOk(cal.srcHeel, m.Source)) {
        if (!N2kIsNA(roll)) live.heel.set(toDeg(roll), toDeg(roll), m.Source, now);
        if (!N2kIsNA(pitch)) live.pitch.set(toDeg(pitch), toDeg(pitch), m.Source, now);
      }
      break;
    }
    case 127258L: {
      tN2kMagneticVariation src; uint16_t days; double var;
      if (ParseN2kPGN127258(m, sid, src, days, var) && !N2kIsNA(var) && srcOk(cal.srcVar, m.Source)) { live.varBus = toDeg(var); live.varT = now; }
      break;
    }
    case 129038L: {   // AIS klass A position
      uint8_t mid, sid, sec; tN2kAISRepeat rep; uint32_t mmsi; double la, lo, cog, sog, hdg, rot; bool acc, raim;
      tN2kAISNavStatus ns; tN2kAISTransceiverInformation ti;
      if (ParseN2kPGN129038(m, mid, rep, mmsi, la, lo, acc, raim, sec, cog, sog, hdg, rot, ns, ti, sid)) aisPos(mmsi, la, lo, cog, sog, hdg, 1);
      break;
    }
    case 129039L: {   // AIS klass B position
      uint8_t mid, sid, sec; tN2kAISRepeat rep; uint32_t mmsi; double la, lo, cog, sog, hdg; bool acc, raim, disp, dsc, band, m22, st;
      tN2kAISTransceiverInformation ti; tN2kAISUnit unit; tN2kAISMode mode;
      if (ParseN2kPGN129039(m, mid, rep, mmsi, la, lo, acc, raim, sec, cog, sog, ti, hdg, unit, disp, dsc, band, m22, mode, st, sid)) aisPos(mmsi, la, lo, cog, sog, hdg, 2);
      break;
    }
    case 129794L: {   // AIS klass A statisk data (namn)
      uint8_t mid, vt, sid; tN2kAISRepeat rep; uint32_t mmsi, imo; char cs[8], nm[21], dst[21]; double len, beam, ps, pb, etat, dr; uint16_t etad;
      tN2kAISVersion ver; tN2kGNSStype gt; tN2kAISDTE dte; tN2kAISTransceiverInformation ti;
      if (ParseN2kPGN129794(m, mid, rep, mmsi, imo, cs, sizeof(cs), nm, sizeof(nm), vt, len, beam, ps, pb, etad, etat, dr, dst, sizeof(dst), ver, gt, dte, ti, sid)) aisName(mmsi, nm);
      break;
    }
    case 129809L: {   // AIS klass B statisk data del A (namn)
      uint8_t mid, sid; tN2kAISRepeat rep; uint32_t mmsi; char nm[21]; tN2kAISTransceiverInformation ti;
      if (ParseN2kPGN129809(m, mid, rep, mmsi, nm, sizeof(nm), ti, sid)) aisName(mmsi, nm);
      break;
    }
    case 129025L: {
      double lat, lon;
      if (ParseN2kPGN129025(m, lat, lon) && !N2kIsNA(lat) && !N2kIsNA(lon)) gpsNote(m.Source, lat, lon, NAN, -1, false, false, now);
      break;
    }
    case 129029L: {   // ger också HDOP och antal satelliter
      unsigned char s2; uint16_t days; double secs, lat, lon, alt; tN2kGNSStype gt; tN2kGNSSmethod gm;
      unsigned char nSat; double hdop, pdop, geo; unsigned char nRef; tN2kGNSStype rt; uint16_t rid; double age;
      if (ParseN2kPGN129029(m, s2, days, secs, lat, lon, alt, gt, gm, nSat, hdop, pdop, geo, nRef, rt, rid, age) && !N2kIsNA(lat) && !N2kIsNA(lon))
        gpsNote(m.Source, lat, lon, N2kIsNA(hdop) ? NAN : hdop, nSat == 0xFF ? -1 : nSat, gm == N2kGNSSm_noGNSS, true, now);
      break;
    }
    case 129026L: {
      tN2kHeadingReference ref; double cog, sog;
      // COG/SOG: vald källa, annars samma GPS som positionen (om den skickar 129026), annars vilken som helst
      if (m.Source == live.posSrc) { cogPosT = now; cogPosSrc = m.Source; }
      bool cogOk = cal.srcCog != 255 ? m.Source == cal.srcCog
                 : (live.posSrc == 255 || m.Source == live.posSrc || !cogFromPos(now));
      if (cogOk && ParseN2kPGN129026(m, sid, ref, cog, sog)) {
        if (!N2kIsNA(sog)) live.sog.set(toKn(sog), toKn(sog), m.Source, now);
        if (!N2kIsNA(cog)) live.cog.set(toDeg(cog), toDeg(cog), m.Source, now);
      }
      break;
    }
  }
  if (fromSensors) passthrough(m);
}

void onMainMsg(const tN2kMsg &m) {
  devNote(m, 0);
  SdLog::rec(m, m.Source);
  if (m.Source == MainBus.GetN2kSource() || fakeIn()) return;   // under uppspelning/simulering används inte riktiga data
  if (splitActive()) {
    // Givarna sitter på sensorbussen; huvudbussen ger GPS, variation och krängning om de finns där
    if (m.PGN == 129026L || m.PGN == 129025L || m.PGN == 129029L || m.PGN == 127258L || m.PGN == 127257L) handleMsg(m, false);
  } else {
    handleMsg(m, false);
  }
}

// ---------- Länk från ESP RX (givarbussen) över serieport ----------
// Ram: A5 5A | PGN (3 byte LE) | källa | prio | reserv | längd (2 byte LE) | data | XOR-summa över huvud och data
#if HAS_LINK
static void linkPoll() {
  static uint8_t buf[240]; static int st = 0, n = 0, need = 0; static uint8_t ck = 0;
  int budget = 2048;
  while (Serial2.available() && budget-- > 0) {
    uint8_t c = Serial2.read();
    switch (st) {
      case 0: st = (c == 0xA5) ? 1 : 0; break;
      case 1: st = (c == 0x5A) ? 2 : (c == 0xA5 ? 1 : 0); n = 0; ck = 0; break;
      case 2:
        buf[n++] = c; ck ^= c;
        if (n == 8) { need = buf[6] | (buf[7] << 8); if (need > 223) st = 0; else st = need ? 3 : 4; }
        break;
      case 3: buf[n++] = c; ck ^= c; if (n == 8 + need) st = 4; break;
      case 4: {
        st = 0;
        if (c != ck) break;
        { static uint32_t lastOk = 0; static uint8_t good = 0;   // kräver flera giltiga ramar i rad (skydd mot brus på en lös ingång)
          uint32_t t = millis(); good = (t - lastOk < 3000) ? (good < 250 ? good + 1 : good) : 1; lastOk = t;
          if (good < 3) break; linkT = t; }
        uint32_t pgn = buf[0] | (buf[1] << 8) | ((uint32_t)buf[2] << 16);
        if (pgn == 0) {                           // livstecken: [IP 4 byte][version]
          if (need >= 4) {
            if (buf[8]) snprintf(bIp, sizeof(bIp), "%u.%u.%u.%u", buf[8], buf[9], buf[10], buf[11]); else bIp[0] = 0;
            int k = 0; for (int i = 12; i < 8 + need && k < 15; i++) bVer[k++] = (char)buf[i]; bVer[k] = 0;
          }
          break;
        }
        tN2kMsg m; m.Init(buf[4], pgn, buf[3], 0xFF);
        for (int i = 0; i < need; i++) m.AddByte(buf[8 + i]);
        linkMsgs++;
        devNote(m, 1);
        SdLog::rec(m, buf[3]);
        if (!fakeIn() && !oneBus) handleMsg(m, true);
      } break;
    }
  }
}
#endif
#if DUAL_BUS
void onSensorMsg(const tN2kMsg &m) { devNote(m, 1); SdLog::rec(m, m.Source); if (!fakeIn() && !oneBus) handleMsg(m, true); }
#endif

// ---------- Webb ----------
static void sendJson(JsonDocument &d) { String s; serializeJson(d, s); web.sendHeader("Cache-Control", "no-store"); web.send(200, "application/json", s); }

// ---------- Spökbåt: en AIS-båt bara på vår egen buss (ingen radio) ----------
// Läge 0: seglar målpolaren, 1: vår lärda polar, 2: vår båt från ett gammalt pass på SD-kortet.
// Med bana seglar den märkena (kryssar och länsar till lay-linjen), utan bana samma vindvinkel som vi.
// Försprång: + startar så många sekunder före oss, − startar så mycket senare från samma plats.
namespace Ghost {
static bool on = false, out = true, scanning = false, fin = false;
static uint8_t mode = 0; static int offS = 0;
static double lat = NAN, lon = NAN, cog = 0, sog = 0;
static uint32_t t0 = 0, tStep = 0, tSent = 0, tStat = 0, tackT = 0, holdUntil = 0;
static int tack = 0, mark = 0;
static char err[64] = "", logName[24] = "";
static const uint32_t MMSI[3] = {999000001UL, 999000002UL, 999000003UL};
static const char *NAME[3] = {"SPOKE MALPOLAR", "SPOKE VAR POLAR", "SPOKE GAMMALT PASS"};
// målpolar (från appens delade "tpol")
static float tT[12], tA[24], tV[12][24]; static int nT = 0, nA = 0;
// bana (från appens delade "course")
static double mLa[16], mLo[16]; static int nM = 0;
// gammalt pass
static YdvrReader rd; static tN2kMsg rm; static double anchorMs = -1, firstMs = -1, logAt = 0;
static double sLa = NAN, sLo = NAN;   // vår position när spöket startades (för att hitta samma plats i loggen)

static double idx(const float *X, int n, double x, int &i0) { if (x <= X[0]) { i0 = 0; return 0; } for (int i = 0; i < n - 1; i++) if (x <= X[i + 1]) { i0 = i; return (x - X[i]) / (X[i + 1] - X[i]); } i0 = n - 2; return 1; }
static double tpAt(double tws, double twa) {
  if (nT < 2 || nA < 2) return NAN;
  int i, j; double wi = idx(tT, nT, tws, i), wj = idx(tA, nA, fabs(twa), j);
  double v = (tV[i][j] * (1 - wj) + tV[i][j + 1] * wj) * (1 - wi) + (tV[i + 1][j] * (1 - wj) + tV[i + 1][j + 1] * wj) * wi;
  if (tws < tT[0]) v *= tws / tT[0];
  return v;
}
static double polDef(double tws, double twa) {   // grov reserv om polaren saknas
  double a = fabs(twa); if (a < 30) return 0;
  double hull = 7.8, f = a < 45 ? (a - 30) / 15 * 0.82 : a < 110 ? 0.82 + (a - 45) / 65 * 0.18 : 1 - (a - 110) / 70 * 0.2;
  return fmin(hull, 0.6 * tws + 1.5) * f;
}
static double vAt(double tws, double twa) {
  double v = NAN;
  if (mode == 0) v = tpAt(tws, twa);
  if (mode == 1 || isnan(v)) v = A.polar.at(tws, twa);
  if (isnan(v) && mode == 1) v = tpAt(tws, twa);
  if (isnan(v)) v = polDef(tws, twa);
  return v;
}
static double best(double tws, bool up) {   // vinkeln med bäst VMG mot/med vinden
  double ba = up ? 42 : 150, bv = 0;
  for (int a = up ? 30 : 90; a <= (up ? 90 : 180); a++) { double v = vAt(tws, a) * cos(d2r(a)) * (up ? 1 : -1); if (v > bv) { bv = v; ba = a; } }
  return ba;
}
static double brgTo(double la1, double lo1, double la2, double lo2) { double dn = (la2 - la1) * 111320.0, de = (lo2 - lo1) * 111320.0 * cos(d2r(la1)); return wrap360(r2d(atan2(de, dn))); }
static double distTo(double la1, double lo1, double la2, double lo2) { double dn = (la2 - la1) * 111320.0, de = (lo2 - lo1) * 111320.0 * cos(d2r(la1)); return sqrt(dn * dn + de * de); }

static void loadShared() {
  nT = nA = 0; nM = 0;
  File f = LittleFS.open("/st_tpol.json", "r");
  if (f) { JsonDocument d; if (!deserializeJson(d, f)) {
      JsonArray T = d["tws"], Aa = d["twa"], V = d["v"];
      if (T.size() >= 2 && Aa.size() >= 2) { nT = T.size() > 12 ? 12 : T.size(); nA = Aa.size() > 24 ? 24 : Aa.size();
        for (int i = 0; i < nT; i++) tT[i] = T[i] | 0.0f; for (int j = 0; j < nA; j++) tA[j] = Aa[j] | 0.0f;
        for (int i = 0; i < nT; i++) for (int j = 0; j < nA; j++) tV[i][j] = V[i][j] | 0.0f; } }
    f.close(); }
  f = LittleFS.open("/st_course.json", "r");
  if (f) { JsonDocument d; if (!deserializeJson(d, f)) {
      JsonArray M = d["marks"]; int act = d["act"] | 0;
      for (JsonObject o : M) { if (nM >= 16) break; if (o["la"].isNull() || o["lo"].isNull()) continue; mLa[nM] = o["la"]; mLo[nM] = o["lo"]; nM++; }
      mark = act < nM ? act : 0; } f.close(); }
}

static void step(double dt, uint32_t now) {   // polarläge: en sekund framåt
  if (!A.twOk) return;
  double twd = A.twdS(), tws = A.twsS; if (isnan(twd) || isnan(tws)) return;
  double h;
  if (nM) {
    if (mark >= nM) { sog = 0; fin = true; return; }
    if (distTo(lat, lon, mLa[mark], mLo[mark]) < 30) { mark++; tack = 0; if (mark >= nM) { sog = 0; fin = true; return; } }
    double brg = brgTo(lat, lon, mLa[mark], mLo[mark]), tw = wrap180(brg - twd), up = best(tws, true), dn = best(tws, false);
    if (fabs(tw) < up || fabs(tw) > dn) {   // kryss eller läns: håll bogen tills märket ligger på lay-linjen
      bool beat = fabs(tw) < up; double a = beat ? up : dn;
      double hP = wrap360(twd + a), hS = wrap360(twd - a);
      if (!tack) tack = fabs(wrap180(brg - hP)) <= fabs(wrap180(brg - hS)) ? 1 : -1;
      h = tack > 0 ? hP : hS;
    } else { if (tack) { tackT = now; } tack = 0; h = brg; }
  } else h = wrap360(twd + A.twaS());   // ingen bana: samma vindvinkel som vi
  if (tack && fabs(wrap180(h - cog)) > 40) tackT = now;   // slag eller gipp: tappar fart en stund
  double v = vAt(tws, wrap180(h - twd)); if (now - tackT < 8000) v *= 0.6;
  cog = h; sog = v;
  double d = v * 0.514444 * dt;
  lat += d * cos(d2r(h)) / 111320.0; lon += d * sin(d2r(h)) / (111320.0 * cos(d2r(lat)));
}

static void stop() { on = false; scanning = false; rd.close(); }

static bool start(uint8_t md, int off, bool sendOut, const char *log) {
  stop(); err[0] = 0; fin = false;
  double la, lo; bowPos(cal, live, millis(), la, lo);
  if (isnan(la)) { strcpy(err, "ingen GPS-position"); return false; }
  mode = md > 2 ? 0 : md; offS = off < -1800 ? -1800 : (off > 1800 ? 1800 : off); out = sendOut;
  sLa = la; sLo = lo; lat = la; lon = lo; cog = live.cog.fresh(millis(), 3000) ? live.cog.cal : 0; sog = 0; tack = 0; tackT = 0;
  t0 = millis(); tStep = t0; tStat = 0; holdUntil = offS < 0 ? t0 + (uint32_t)(-offS) * 1000 : 0;
  if (mode == 2) {
    if (!SdLog::ok) { strcpy(err, "inget SD-kort"); return false; }
    if (!rd.open(log)) { strcpy(err, "hittar inte loggen"); return false; }
    strncpy(logName, log, sizeof(logName) - 1); logName[sizeof(logName) - 1] = 0;
    anchorMs = firstMs = -1; scanning = true; on = true; return true;
  }
  loadShared();
  if (mode == 0 && nT < 2) strcpy(err, "ingen målpolar vald – seglar vår polar");
  on = true;
  for (int i = 0; i < offS; i++) step(1, t0);   // försprång: segla i förväg
  return true;
}

static bool posFrom(const tN2kMsg &m, double &la, double &lo) {
  if (m.PGN == 129025UL) return ParseN2kPGN129025(m, la, lo) && !N2kIsNA(la) && !N2kIsNA(lo);
  if (m.PGN == 129029UL) { unsigned char s2; uint16_t days; double secs, alt; tN2kGNSStype gt; tN2kGNSSmethod gm; unsigned char nSat; double hdop, pdop, geo; unsigned char nRef; tN2kGNSStype rt; uint16_t rid; double age;
    return ParseN2kPGN129029(m, s2, days, secs, la, lo, alt, gt, gm, nSat, hdop, pdop, geo, nRef, rt, rid, age) && !N2kIsNA(la) && !N2kIsNA(lo); }
  return false;
}

static void tick(uint32_t now) {
  if (!on) return;
  if (scanning) {   // leta upp platsen i loggen där vi är nu
    uint32_t ts = millis();
    while (millis() - ts < 20) {
      if (!rd.next(rm)) {   // hittade inte platsen: börja från loggens första position
        if (firstMs < 0) { strcpy(err, "loggen saknar position"); stop(); return; }
        anchorMs = firstMs; strcpy(err, "hittade inte platsen i loggen – börjar från loggens början");
        rd.rewind(); scanning = false; t0 = now; holdUntil = offS < 0 ? now + (uint32_t)(-offS) * 1000 : 0; logAt = 0; return;
      }
      double la, lo;
      if (posFrom(rm, la, lo)) {
        if (firstMs < 0) firstMs = rd.logMs;
        if (distTo(la, lo, sLa, sLo) < 100) { anchorMs = rd.logMs; lat = la; lon = lo; scanning = false; t0 = now; holdUntil = offS < 0 ? now + (uint32_t)(-offS) * 1000 : 0; logAt = rd.logMs; return; }
      }
    }
    return;
  }
  if (mode == 2) {
    double target = anchorMs + (holdUntil && now < holdUntil ? 0 : (double)(now - (holdUntil ? holdUntil : t0)) + (offS > 0 ? offS * 1000.0 : 0));
    uint32_t ts = millis();
    while (logAt < target && millis() - ts < 15) {
      if (!rd.next(rm)) { fin = true; sog = 0; break; }
      logAt = rd.logMs; double la, lo;
      if (rd.logMs < anchorMs) continue;
      if (posFrom(rm, la, lo)) { lat = la; lon = lo; }
      else if (rm.PGN == 129026UL) { unsigned char sid; tN2kHeadingReference ref; double c, s2; if (ParseN2kPGN129026(rm, sid, ref, c, s2)) { if (!N2kIsNA(c)) cog = r2d(c); if (!N2kIsNA(s2)) sog = s2 / 0.514444; } }
    }
  } else if (now - tStep >= 1000) {
    double dt = (now - tStep) / 1000.0; tStep = now;
    if (!(holdUntil && now < holdUntil) && !fin) step(dt > 5 ? 5 : dt, now);
  }
  if (!out || now - tSent < 2000) return;
  tSent = now;
  tN2kMsg m;
  SetN2kPGN129039(m, 18, N2kaisr_Initial, MMSI[mode], lat, lon, true, false, (now / 1000) % 60, d2r(cog), sog * 0.514444,
                  N2kaischannel_A_VDL_reception, d2r(cog), N2kaisunit_ClassB_CS, true, false, false, false, N2kaismode_Autonomous, false);
  sendMain(m);
  if (!tStat || now - tStat > 30000) {
    tStat = now;
    tN2kMsg s; SetN2kPGN129809(s, 24, N2kaisr_Initial, MMSI[mode], NAME[mode]); sendMain(s);
    tN2kMsg b; SetN2kPGN129810(b, 24, N2kaisr_Initial, MMSI[mode], 36, "SHCAL", "SPOKE", 11.6, 3.6, 1.8, 3.0, 0); sendMain(b);
  }
}
}  // namespace Ghost


// ---------- Start: nedräkning, startlinje och startpolar ----------
// Linjens ändar pingas från fören (GPS-positionen flyttad till fören) eller sätts med koordinater. Nedräkningen ligger i
// kalibratorn så att alla plattor ombord visar samma tid. Startpolaren = målpolaren (annars vår polar) gånger en faktor
// per vinkelområde (kryss, slör, läns utan gennaker). Under de sista 3 minuterna före varje start lär den sig vad båten
// faktiskt går jämfört med polaren, och hur snabbt den accelererar.
namespace Start {
static StartLine line;
static bool run = false; static uint32_t gunMs = 0; static int seqLen = 300;
static float defF[3] = {0.90f, 0.90f, 0.75f};        // kryss, slör, läns (utan gennaker före start)
static float lrnSum[3] = {0, 0, 0}; static uint32_t lrnN[3] = {0, 0, 0};
static float accel = 0.15f; static uint32_t accN = 0;  // kn/s
static bool learn = true; static bool dirty = false; static uint32_t tSave = 0;
static bool holdMan = false; static uint32_t holdManT = 0;   // "Håll vinden" för hand (släpps efter 15 min)
static double prevStw = NAN; static uint32_t prevT = 0;
static int band(double twa) { double a = fabs(twa); return a < 70 ? 0 : a < 115 ? 1 : 2; }
static void save() {
  Preferences p; p.begin("start", false);
  p.putBytes("line", &line, sizeof(line)); p.putBytes("def", defF, sizeof(defF)); p.putBytes("ls", lrnSum, sizeof(lrnSum)); p.putBytes("ln", lrnN, sizeof(lrnN));
  p.putFloat("acc", accel); p.putUInt("accN", accN); p.putBool("learn", learn); p.putInt("seq", seqLen); p.end(); dirty = false;
}
static void load() {
  Preferences p; p.begin("start", true);
  if (p.getBytesLength("line") == sizeof(line)) p.getBytes("line", &line, sizeof(line));
  if (p.getBytesLength("def") == sizeof(defF)) p.getBytes("def", defF, sizeof(defF));
  if (p.getBytesLength("ls") == sizeof(lrnSum)) p.getBytes("ls", lrnSum, sizeof(lrnSum));
  if (p.getBytesLength("ln") == sizeof(lrnN)) p.getBytes("ln", lrnN, sizeof(lrnN));
  accel = p.getFloat("acc", 0.15f); accN = p.getUInt("accN", 0); learn = p.getBool("learn", true); seqLen = p.getInt("seq", 300); p.end();
}
// faktor för ett vinkelområde: inlärd när det finns minst 2 minuter data, annars standard
static double factor(int b) { if (lrnN[b] >= 120) { double l = lrnSum[b] / lrnN[b]; double w = fmin(1.0, lrnN[b] / 600.0); return defF[b] * (1 - w) + l * w; } return defF[b]; }
static double target(double tws, double twa) {
  double v = Ghost::tpAt(tws, twa);
  if (isnan(v) || v < 0.3) v = A.polar.at(tws, twa);
  if (isnan(v) || v < 0.3) v = Ghost::polDef(tws, twa);
  return v;
}
static double vStart(double tws, double twa) { return target(tws, twa) * factor(band(twa)); }
static double upTwa(double tws) { double ba = 42, bv = 0; for (int a = 32; a <= 60; a++) { double v = vStart(tws, a) * cos(d2r(a)); if (v > bv) { bv = v; ba = a; } } return ba; }
static int toStart(uint32_t now) { return run ? (int)((int32_t)(gunMs - now) / 1000) : 0; }   // s, negativt efter start

static bool ping(bool pin) {
  double la, lo; uint32_t now = millis();
  if (!live.posT || now - live.posT > 5000 || isnan(live.lat)) return false;
  bowPos(cal, live, now, la, lo);
  if (pin) { line.pLa = la; line.pLo = lo; } else { line.bLa = la; line.bLo = lo; }
  save(); return true;
}

static void tick(uint32_t now) {   // 1 Hz
  if (run && (int32_t)(now - gunMs) > 3 * 3600 * 1000) run = false;   // stoppa klockan 3 h efter start
  // lär startpolaren: sista 3 min före start, stadig fart, känd vind
  int ts = toStart(now);
  if (learn && run && ts > 0 && ts <= 180 && A.twOk && live.stw.fresh(now) && live.stw.cal > 1.5) {
    double tg = target(A.twsS, A.twaS());
    if (!isnan(tg) && tg > 1) { int b = band(A.twaS()); lrnSum[b] += (float)fmin(1.3, live.stw.cal / tg); lrnN[b]++; dirty = true; }
    // acceleration: farten ökar på kryss eller slör
    if (!isnan(prevStw) && now - prevT < 2500 && fabs(A.twaS()) < 115) {
      double a = (live.stw.cal - prevStw) / ((now - prevT) / 1000.0);
      if (a > 0.05 && a < 1.0) { accN++; accel += (float)((a - accel) / fmin(accN, 30)); dirty = true; }
    }
  }
  prevStw = live.stw.fresh(now) ? live.stw.cal : NAN; prevT = now;
  // stadig vind till plottern: under startsekvensen (15 min före till 1 min efter skottet) eller för hand
  if (holdMan && now - holdManT > 15 * 60000UL) holdMan = false;
  A.holdReq = holdMan || (run && ts <= 900 && ts >= -60);
  if (dirty && (!run || ts <= 0) && now - tSave > 10000) { tSave = now; save(); }
}

static void json(JsonObject o, uint32_t now) {
  JsonObject s = o["start"].to<JsonObject>();
  s["run"] = run; s["seq"] = seqLen;
  if (run) s["t"] = round((int32_t)(gunMs - now) / 100.0) / 10.0;
  s["learn"] = learn; s["holdMan"] = holdMan; s["held"] = A.held; s["holdOn"] = cal.holdOn;
  if (A.hT) { s["hD"] = round(A.hTwd()); s["hAge"] = (now - A.hT) / 1000; }
  JsonArray f = s["f"].to<JsonArray>(); JsonArray n = s["n"].to<JsonArray>(); JsonArray d = s["def"].to<JsonArray>();
  for (int b = 0; b < 3; b++) { f.add(round(factor(b) * 100)); n.add(lrnN[b]); d.add(round(defF[b] * 100)); }
  s["acc"] = round(accel * 100) / 100.0;
  if (!isnan(line.bLa)) { JsonArray a = s["b"].to<JsonArray>(); a.add(line.bLa); a.add(line.bLo); }
  if (!isnan(line.pLa)) { JsonArray a = s["p"].to<JsonArray>(); a.add(line.pLa); a.add(line.pLo); }
  if (!line.ok() || !A.twOk) return;
  double la, lo; if (!live.posT || now - live.posT > 5000) return;
  bowPos(cal, live, now, la, lo);
  double var = variation(cal, live, now);
  double hdg = live.hdg.fresh(now) ? wrap360(live.hdg.cal + (isnan(var) ? 0 : var)) : (live.cog.fresh(now) && live.sog.fresh(now) && live.sog.cal > 1 ? live.cog.cal : NAN);
  double tws = A.twsS, up = upTwa(tws);
  double twd = A.held || (run && A.hT && now - A.hT < 600000) ? A.hTwd() : A.twdS();   // stadig vind för linjens bias före start
  StartRes r = startCalc(line, la, lo, twd, hdg, live.stw.fresh(now) ? live.stw.cal : NAN, [&](double twa) { return vStart(tws, twa); }, up, accel);
  if (!r.ok) return;
  JsonObject l = s["line"].to<JsonObject>();
  l["len"] = round(r.len); l["dtl"] = round(r.dtl * 10) / 10.0; l["bias"] = round(r.bias); l["biasM"] = round(r.biasM); l["fav"] = r.fav;
  l["over"] = r.over; l["out"] = r.outside; l["ttl"] = round(r.ttl * 10) / 10.0; l["v"] = round(r.v * 10) / 10.0; l["ch"] = r.closeHauled; l["up"] = up;
  if (run && gunMs > now) l["burn"] = round(((gunMs - now) / 1000.0 - r.ttl) * 10) / 10.0;
}
}  // namespace Start

void handleStart() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  uint32_t now = millis(); String err;
  if (d["ping"].is<const char *>()) { String w = d["ping"].as<String>(); if (!Start::ping(w == "pin")) err = "Ingen GPS-position"; }
  if (d["clear"] | false) { Start::line = StartLine(); Start::save(); }
  if (d["pin"].is<JsonArray>()) { Start::line.pLa = d["pin"][0]; Start::line.pLo = d["pin"][1]; Start::save(); }
  if (d["boat"].is<JsonArray>()) { Start::line.bLa = d["boat"][0]; Start::line.bLo = d["boat"][1]; Start::save(); }
  if (d["seq"].is<int>()) { int v = d["seq"]; Start::seqLen = v < 30 ? 30 : (v > 900 ? 900 : v); Start::save(); }
  String t = d["timer"] | "";
  if (t == "start") { Start::run = true; Start::gunMs = now + (uint32_t)Start::seqLen * 1000; }
  else if (t == "stop") Start::run = false;
  else if (t == "sync" && Start::run) {   // till närmaste hela minut (vid en signal)
    int32_t rem = (int32_t)(Start::gunMs - now); int32_t m = (rem + 30000) / 60000; if (rem > 0) Start::gunMs = now + (uint32_t)(m * 60000);
  }
  else if (t == "plus" && Start::run) Start::gunMs += 60000;
  else if (t == "minus" && Start::run) Start::gunMs -= 60000;
  else if (t == "gun") { Start::run = true; Start::gunMs = now; }   // start nu (klockan räknar seglad tid)
  if (d["learn"].is<bool>()) { Start::learn = d["learn"]; Start::save(); }
  if (d["hold"].is<bool>()) { Start::holdMan = d["hold"]; Start::holdManT = now; }
  if (d["def"].is<JsonArray>()) { for (int b = 0; b < 3; b++) { float v = d["def"][b] | 0.0f; if (v >= 40 && v <= 110) Start::defF[b] = v / 100.0f; } Start::save(); }
  if (d["reset"] | false) { for (int b = 0; b < 3; b++) { Start::lrnSum[b] = 0; Start::lrnN[b] = 0; } Start::accel = 0.15f; Start::accN = 0; Start::save(); }
  if (err.length()) { web.send(400, "application/json", String("{\"err\":\"") + err + "\"}"); return; }
  JsonDocument r; Start::json(r.to<JsonObject>(), now); String out; serializeJson(r, out); web.send(200, "application/json", out);
}


// ---------- Kryss: VMG mot krängning och roder ----------
// På kryss (TWA 25–65°, stadig bog i 30 s, STW > 2 kn) samlas VMG i procent av vår bästa VMG enligt polaren
// (eller målpolaren) per krängning (2°-steg) och lovartsroder (1°-steg), i tre vindstyrkor. Sparas i LittleFS.
namespace Helm {
static const int NB = 3, NH = 16, NR = 21;   // roder −5..+14 och en rad för okänt roder
static float sum[NB][NH][NR]; static uint16_t cnt[NB][NH][NR];
static bool dirty = false; static uint32_t tSave = 0, tackT = 0; static int lastSide = 0; static uint32_t total = 0;
static int band(double tws) { return tws < 8 ? 0 : tws < 14 ? 1 : 2; }
static void save() { File f = LittleFS.open("/helm.bin", "w"); if (f) { f.write((uint8_t *)sum, sizeof(sum)); f.write((uint8_t *)cnt, sizeof(cnt)); f.close(); } dirty = false; }
static void load() { File f = LittleFS.open("/helm.bin", "r"); if (f && f.size() == sizeof(sum) + sizeof(cnt)) { f.read((uint8_t *)sum, sizeof(sum)); f.read((uint8_t *)cnt, sizeof(cnt)); } if (f) f.close();
  total = 0; for (auto &a : cnt) for (auto &b : a) for (auto c : b) total += c; }
static void reset() { memset(sum, 0, sizeof(sum)); memset(cnt, 0, sizeof(cnt)); total = 0; save(); }
static double bestUpVmg(double tws) {   // bästa VMG mot vinden ur vår polar, annars målpolaren
  double best = 0;
  for (int a = 30; a <= 70; a += 2) {
    double v = A.polar.at(tws, a); if (isnan(v)) v = Ghost::tpAt(tws, a);
    if (!isnan(v)) { double g = v * cos(d2r(a)); if (g > best) best = g; }
  }
  return best;
}
static void tick(uint32_t now) {   // 1 Hz
  if (!A.twOk || !live.heel.fresh(now, 3000) || isnan(A.vmgS) || isnan(A.stwS)) return;
  double twa = A.twaS(), tws = A.twsS;
  int side = twa >= 0 ? 1 : -1;
  if (side != lastSide) { lastSide = side; tackT = now; return; }
  if (now - tackT < 30000 || fabs(twa) < 25 || fabs(twa) > 65 || A.stwS < 2 || isnan(tws) || tws < 3) return;
  double best = bestUpVmg(tws); if (best < 1) return;
  double pct = 100.0 * A.vmgS / best; if (pct < 40 || pct > 140) return;
  int h = (int)(fabs(live.heel.cal) / 2); if (h >= NH) h = NH - 1;
  int r = NR - 1;
  if (live.rudT && now - live.rudT < 3000) { double rw = -live.rud * side; int ri = (int)lround(rw) + 5; r = ri < 0 ? 0 : (ri > NR - 2 ? NR - 2 : ri); }   // + = lovartsroder (rodret mot lä)
  int b = band(tws);
  if (cnt[b][h][r] < 60000) { sum[b][h][r] += pct; cnt[b][h][r]++; total++; dirty = true; }
  if (dirty && now - tSave > 300000) { tSave = now; save(); }
}
}  // namespace Helm

void handleHelm() {
  if (web.method() == HTTP_POST) { if (web.arg("plain").indexOf("reset") >= 0) Helm::reset(); web.send(200, "application/json", "{\"ok\":true}"); return; }
  String s; s.reserve(6000);
  s = "{\"total\":"; s += Helm::total; s += ",\"rud\":"; s += (live.rudT && millis() - live.rudT < 3000) ? String(live.rud, 1) : String("null");
  s += ",\"heel\":"; s += live.heel.fresh(millis(), 3000) ? String(live.heel.cal, 1) : String("null"); s += ",\"b\":[";
  for (int b = 0; b < Helm::NB; b++) {
    if (b) s += ','; s += '['; bool first = true;
    for (int h = 0; h < Helm::NH; h++) for (int r = 0; r < Helm::NR; r++) { uint16_t n = Helm::cnt[b][h][r]; if (!n) continue;
      if (!first) s += ','; first = false; s += '['; s += h; s += ','; s += r; s += ','; s += n; s += ','; s += String(Helm::sum[b][h][r] / n, 1); s += ']'; }
    s += ']';
  }
  s += "]}";
  web.sendHeader("Cache-Control", "no-store"); web.send(200, "application/json", s);
}

void handleGhost() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  if (d["stop"] | false) Ghost::stop();
  else if (d["mode"].is<int>()) {
    if (!Ghost::start(d["mode"] | 0, d["off"] | 0, d["out"] | true, d["n"] | "")) { web.send(400, "application/json", String("{\"err\":\"") + Ghost::err + "\"}"); return; }
  } else if (d["out"].is<bool>()) Ghost::out = d["out"];
  web.send(200, "application/json", "{\"ok\":true}");
}


// ---------- Simulator: en seglande båt på bussen, utan logg och utan givare ----------
// Skapar vind, fart, kurs, krängning, roder, djup, vattentemperatur, GPS och tre AIS-båtar som om de kom från givarna.
// Värdena går genom kalibratorn som vanligt (kalibreras, analyseras) och ut till skärmarna om "out" är på.
// Med "fel" läggs typiska givarfel in (vindvinkel +4°, logg 6 % låg, kompass +3°) så att kalibreringen har något att hitta.
namespace Sim {
static uint8_t mode = 0;           // 0 kryss (slår var 3:e min), 1 slör, 2 läns (gippar var 4:e min), 3 bana, 4 till Shetland
static float k = 1;                // tidsfaktor: 1 = verklig tid, 60 = en timme per minut
static double simEpoch = 0;        // simulerad tid (unix s) – följer prognosens klocka
// Till Shetland: ut ur Skagerrak söder om Norge och över Nordsjön till Lerwick
static const double SHL_LA[] = {57.85, 57.80, 57.85, 59.00, 59.80, 60.10, 60.155};
static const double SHL_LO[] = {10.60, 8.00, 6.00, 3.50, 0.50, -1.05, -1.145};
static const int SHL_N = 7;
// Prognos (Open-Meteo) för simulatorns plats, hämtas över båtens WiFi
static bool fcOn = false; static float fcS[168], fcD[168]; static uint32_t fcT0 = 0; static int fcN = 0;
static double fcLa = NAN, fcLo = NAN; static uint32_t fcTry = 0; static char fcMsg[48] = "";
static float twsBase = 10, twdBase = 225; static bool errs = true;
static double lat = NAN, lon = NAN, hdg = 0, stw = 0, heel = 0, rud = 0, depth = 15, twd = 225, tws = 10, awa = 0, aws = 0;
static int side = 1, mk = 0; static uint32_t tStart = 0, tStep = 0, tSlow = 0, tAis = 0, tStat = 0, tTack = 0, tMan = 0;
static uint8_t sid = 0;
static const uint8_t SRC_WIND = 201, SRC_DST = 202, SRC_HDG = 203, SRC_GPS = 204, SRC_AP = 205, SRC_AIS = 206;
struct Boat { uint32_t m; const char *n; double la, lo, c, s; };
static Boat ais[3] = {{265123451, "GODIVA", 0, 0, 0, 0}, {265123452, "SNABBA LISA", 0, 0, 0, 0}, {265123453, "MOTORBATEN", 0, 0, 0, 0}};
static double noise(double a) { return a * ((esp_random() % 2001) / 1000.0 - 1.0); }
static void feed(tN2kMsg &m, uint8_t src) { m.Source = src; m.Destination = 0xFF; handleMsg(m, true); }

static void start(uint8_t md, float tw, float twdir, bool o, bool e) {
  mode = md > 4 ? 0 : md; fcOn = mode == 4; fcN = 0; fcT0 = 0; fcLa = NAN; fcMsg[0] = 0; simEpoch = 0; twsBase = tw < 2 ? 2 : (tw > 35 ? 35 : tw); twdBase = twdir; out = o; errs = e;
  double la, lo; bowPos(cal, live, millis(), la, lo);
  if (isnan(la)) { la = 57.62; lo = 11.62; }   // Vinga om ingen GPS
  lat = la; lon = lo; side = 1; stw = 4; heel = 0; tws = twsBase; twd = twdBase;
  hdg = wrap360(twd + side * (mode == 0 ? 42 : mode == 1 ? 100 : 150));
  tStart = tStep = tSlow = millis(); tTack = tStart; tMan = 0; tAis = tStat = 0;
  for (int i = 0; i < 3; i++) { double a = d2r(60.0 + 110 * i), d = 300 + 250 * i; ais[i].la = lat + d * cos(a) / 111320; ais[i].lo = lon + d * sin(a) / (111320 * cos(d2r(lat))); }
  if (!Ghost::on) Ghost::loadShared();
  mk = Ghost::mark;
  on = true;
}
static void stop() { on = false; }

static void step(double dt, uint32_t now) {
  double tt = (now - tStart) / 1000.0;   // vindens svängningar i verklig tid (syns i appen även när tiden går fortare)
  // vind: långsamma skift ±8° och byar ±20 %
  double bS = twsBase, bD = twdBase;
  if (fcOn && fcN && simEpoch > 0) {   // prognosens vind just nu i simulerad tid
    double h = (simEpoch - fcT0) / 3600.0; int i = (int)floor(h); double w = h - i;
    if (i >= 0 && i < fcN - 1) { bS = fcS[i] * (1 - w) + fcS[i + 1] * w; bD = wrap360(fcD[i] + wrap180(fcD[i + 1] - fcD[i]) * w); }
    else if (i >= fcN - 1) { bS = fcS[fcN - 1]; bD = fcD[fcN - 1]; }
  }
  twd = wrap360(bD + 6 * sin(tt / 240.0) + 3 * sin(tt / 37.0));
  tws = fmax(0.5, bS * (1 + 0.10 * sin(tt / 53.0) + 0.07 * sin(tt / 11.0)) + noise(0.3));
  // kurs: kryss/slör/läns, eller banans märken som spökbåten
  double target;
  const double *ML = mode == 4 ? SHL_LA : Ghost::mLa, *MO = mode == 4 ? SHL_LO : Ghost::mLo; int MN = mode == 4 ? SHL_N : Ghost::nM;
  if ((mode == 3 || mode == 4) && MN) {
    if (mk >= MN) mk = mode == 4 ? MN - 1 : 0;
    if (Ghost::distTo(lat, lon, ML[mk], MO[mk]) < (mode == 4 ? 400 : 30)) { if (mode == 4 && mk == MN - 1) { stw = 0; return; } mk = (mk + 1) % MN; }   // i Lerwick: stanna
    double brg = Ghost::brgTo(lat, lon, ML[mk], MO[mk]), tw = wrap180(brg - twd);
    if (fabs(tw) < 42) { if (side * tw < 0 && now - tTack > 20000 && fabs(tw) > 38) { side = -side; tTack = now; } target = wrap360(twd + side * 42); }
    else if (fabs(tw) > 150) { if (side * tw < 0 && now - tTack > 20000 && fabs(tw) < 155) { side = -side; tTack = now; } target = wrap360(twd + side * 150); }
    else { side = tw >= 0 ? 1 : -1; target = brg; }
  } else {
    double a = mode == 0 ? 42 : mode == 1 ? 100 : 150; uint32_t every = mode == 0 ? 180000 : mode == 2 ? 240000 : 0;
    if (every && now - tTack > every) { side = -side; tTack = now; }
    target = wrap360(twd + side * a);
  }
  double dh = wrap180(target - hdg), turn = 12 * dt; hdg = wrap360(hdg + (fabs(dh) < turn ? dh : (dh > 0 ? turn : -turn)) + noise(0.4));
  // fart mot polaren (målpolaren om den finns), lite långsammare och med tröghet
  double twa = wrap180(hdg - twd), v = Ghost::tpAt(tws, twa); if (isnan(v)) v = Ghost::polDef(tws, twa);
  if (fabs(dh) > 25) v *= 0.55;   // i slag/gipp
  stw += (v * 0.96 - stw) * fmin(1.0, dt / 6.0); if (stw < 0) stw = 0;
  // skenbar vind
  double tx = tws * sin(d2r(twa)), ty = tws * cos(d2r(twa)) + stw;
  aws = sqrt(tx * tx + ty * ty); awa = r2d(atan2(tx, ty));
  heel += (fmin(28.0, 0.13 * aws * aws * fabs(sin(d2r(awa)))) * (awa >= 0 ? -1 : 1) - heel) * fmin(1.0, dt / 3.0);   // vind från styrbord: babord nere (− i N2K)
  rud = -(awa >= 0 ? 1 : -1) * (0.18 * fabs(heel) + 0.5) + noise(0.6);   // lovartsroder som ökar med krängningen
  depth += noise(0.15) + (15 + 10 * sin(tt / 300.0) - depth) * 0.01; if (depth < 3) depth = 3;
  // rörelse med ström 0,3 kn från 200°
  double vn = stw * cos(d2r(hdg)) + 0.3 * cos(d2r(20)), ve = stw * sin(d2r(hdg)) + 0.3 * sin(d2r(20));
  lat += vn * 0.514444 * dt / 111320.0; lon += ve * 0.514444 * dt / (111320.0 * cos(d2r(lat)));
  for (int i = 0; i < 3; i++) {   // AIS-båtarna seglar samma vind, Godiva lite snabbare
    Boat &b = ais[i];
    if (i == 2) { b.c = wrap360(twdBase + 90 + 30 * sin(tt / 400.0)); b.s = 7; }   // motorbåt som korsar
    else { double a = (mode == 0 || mode == 3) ? (i == 0 ? 40 : 46) : (mode == 1 ? 100 : 150); int sd = i == 0 ? side : -side;   // Godiva följer våra slag, Lisa går på andra bogen
      b.c = wrap360(twd + sd * a); double pv = Ghost::tpAt(tws, a); if (isnan(pv)) pv = Ghost::polDef(tws, a); b.s = pv * (i == 0 ? 1.01 : 0.93); }
    b.la += b.s * cos(d2r(b.c)) * 0.514444 * dt / 111320.0; b.lo += b.s * sin(d2r(b.c)) * 0.514444 * dt / (111320.0 * cos(d2r(b.la)));
  }
}


// Hämtar vindprognosen för simulatorns plats (Open-Meteo, 7 dygn, timvärden) när båten flyttat sig 20 nm eller prognosen tar slut.
static void fcTick(uint32_t now) {
  if (!fcOn) return;
  bool need = !fcN || isnan(fcLa) || Ghost::distTo(lat, lon, fcLa, fcLo) > 37000 || (simEpoch > 0 && simEpoch > fcT0 + 3600.0 * (fcN - 2));
  if (!need || (fcTry && now - fcTry < 60000)) return;
  fcTry = now;
  if (WiFi.status() != WL_CONNECTED) { strcpy(fcMsg, "ingen internet (båtens WiFi) – fast vind"); return; }
  WiFiClientSecure cli; cli.setInsecure(); HTTPClient h; h.setTimeout(6000); h.setConnectTimeout(5000);
  char url[200];
  long startH = simEpoch > 0 ? (long)(simEpoch / 3600) * 3600 : 0;
  snprintf(url, sizeof(url), "https://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f&hourly=wind_speed_10m,wind_direction_10m&wind_speed_unit=kn&timeformat=unixtime&forecast_days=7&current=wind_speed_10m", lat, lon);
  if (!h.begin(cli, url)) { strcpy(fcMsg, "prognosen gick inte att hämta"); return; }
  int code = h.GET();
  if (code != 200) { snprintf(fcMsg, sizeof(fcMsg), "prognosen svarade %d", code); h.end(); return; }
  JsonDocument filt; filt["current"]["time"] = true; filt["hourly"]["time"] = true; filt["hourly"]["wind_speed_10m"] = true; filt["hourly"]["wind_direction_10m"] = true;
  JsonDocument d; DeserializationError e = deserializeJson(d, h.getStream(), DeserializationOption::Filter(filt)); h.end();
  if (e) { strcpy(fcMsg, "prognosen kunde inte läsas"); return; }
  JsonArray T = d["hourly"]["time"], S = d["hourly"]["wind_speed_10m"], D = d["hourly"]["wind_direction_10m"];
  int n = T.size(); if (n < 2) { strcpy(fcMsg, "tom prognos"); return; }
  if (n > 168) n = 168;
  fcT0 = T[0]; for (int i = 0; i < n; i++) { fcS[i] = S[i] | 0.0f; fcD[i] = D[i] | 0.0f; } fcN = n; fcLa = lat; fcLo = lon;
  if (simEpoch <= 0) simEpoch = d["current"]["time"] | (double)fcT0;
  (void)startH;
  snprintf(fcMsg, sizeof(fcMsg), "prognos %.2f N %.2f E", lat, lon);
}
static void tick(uint32_t now) {
  if (!on || now - tStep < 200) return;   // 5 Hz
  double dt = (now - tStep) / 1000.0; tStep = now; if (dt > 1) dt = 1;
  double sdt = dt * k; if (simEpoch > 0) simEpoch += sdt;
  while (sdt > 0) { double d = sdt > 2 ? 2 : sdt; step(d, now); sdt -= d; }   // fortare tid: flera steg om högst 2 s
  sid++;
  fcTick(now);
  double eA = errs ? 4 : 0, eL = errs ? 0.94 : 1, eH = errs ? 3 : 0;
  tN2kMsg m;
  SetN2kPGN130306(m, sid, aws * 0.514444, d2r(wrap360(awa + eA + noise(1.5))), N2kWind_Apparent); feed(m, SRC_WIND);
  SetN2kPGN128259(m, sid, stw * eL * 0.514444 + noise(0.03)); feed(m, SRC_DST);
  SetN2kPGN127250(m, sid, d2r(wrap360(hdg + eH + noise(0.5) - 5)), N2kDoubleNA, d2r(5), N2khr_magnetic); feed(m, SRC_HDG);
  SetN2kPGN127257(m, sid, N2kDoubleNA, d2r(noise(1)), d2r(heel + noise(0.5))); feed(m, SRC_DST);
  SetN2kRudder(m, d2r(rud)); feed(m, SRC_AP);
  double vn = stw * cos(d2r(hdg)) + 0.3 * cos(d2r(20)), ve = stw * sin(d2r(hdg)) + 0.3 * sin(d2r(20));
  SetN2kPGN129025(m, lat, lon); feed(m, SRC_GPS);
  SetN2kPGN129026(m, sid, N2khr_true, d2r(wrap360(r2d(atan2(ve, vn)))), sqrt(vn * vn + ve * ve) * 0.514444); feed(m, SRC_GPS);
  if (now - tSlow >= 1000) {
    tSlow = now;
    SetN2kPGN128267(m, sid, depth, 0.5); feed(m, SRC_DST);
    SetN2kPGN130316(m, sid, 0, N2kts_SeaTemperature, CToKelvin(16.2 + noise(0.05))); feed(m, SRC_DST);
    SetN2kPGN127258(m, sid, N2kmagvar_Calc, 0, d2r(5)); feed(m, SRC_GPS);
    SetN2kPGN129029(m, sid, 0, 0, lat, lon, 20, N2kGNSSt_GPS, N2kGNSSm_GNSSfix, 10, 0.8, 1.4, 0, 0, N2kGNSSt_GPS, 0, 0); feed(m, SRC_GPS);
  }
  if (now - tAis >= 3000) {
    tAis = now;
    for (auto &b : ais) { SetN2kPGN129039(m, 18, N2kaisr_Initial, b.m, b.la, b.lo, true, false, (now / 1000) % 60, d2r(b.c), b.s * 0.514444,
                          N2kaischannel_A_VDL_reception, d2r(b.c), N2kaisunit_ClassB_CS, true, false, false, false, N2kaismode_Autonomous, false); feed(m, SRC_AIS); }
    if (!tStat || now - tStat > 30000) { tStat = now; for (auto &b : ais) { SetN2kPGN129809(m, 24, N2kaisr_Initial, b.m, b.n); feed(m, SRC_AIS); } }
  }
}
}  // namespace Sim

void handleSim() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  if (d["stop"] | false) Sim::stop();
  else if (d["start"] | false) { if (Replay::on) Replay::stop(); { float v = d["k"] | 1.0f; Sim::k = v < 1 ? 1 : (v > 120 ? 120 : v); } Sim::hum = d["hum"] | true; Sim::start(d["mode"] | 0, d["tws"] | 10.0f, d["twd"] | 225.0f, d["out"] | true, d["err"] | true); }
  else {
    if (d["tws"].is<float>()) { float v = d["tws"]; Sim::twsBase = v < 2 ? 2 : (v > 35 ? 35 : v); }
    if (d["twd"].is<float>()) Sim::twdBase = d["twd"];
    if (d["mode"].is<int>()) { Sim::mode = d["mode"]; if (Sim::mode > 4) Sim::mode = 0; Sim::fcOn = Sim::mode == 4; }
    if (d["k"].is<float>()) { float v = d["k"]; Sim::k = v < 1 ? 1 : (v > 120 ? 120 : v); }
    if (d["hum"].is<bool>()) Sim::hum = d["hum"];
    if (d["out"].is<bool>()) Sim::out = d["out"];
    if (d["err"].is<bool>()) Sim::errs = d["err"];
  }
  web.send(200, "application/json", "{\"ok\":true}");
}

void handleLive() {
  JsonDocument d; JsonObject o = d.to<JsonObject>();
  buildLive(o, cal, live, A, millis());
  o["addr"] = MainBus.GetN2kSource(); o["dual"] = DUAL_BUS;
  o["fw"] = FW_VER; o["hw"] = HW_ID; o["bIp"] = bIp; o["bVer"] = bVer;
  {  // drift: hur länge kalibratorn varit igång, varför den startade senast och minnet (för felsökning av omstarter)
    static const char *RR[] = {"okänd", "ström på", "extern reset", "omstart från programmet", "programfel (krasch)", "vakthund (avbrott)", "vakthund (uppgift)", "vakthund (annan)", "djupsömn", "spänningsfall", "SDIO"};
    int rr = (int)esp_reset_reason(); JsonObject u = o["sys"].to<JsonObject>();
    u["up"] = millis() / 1000; u["rr"] = rr >= 0 && rr <= 10 ? RR[rr] : "okänd"; u["boots"] = bootCount;
    u["heap"] = ESP.getFreeHeap(); u["minHeap"] = ESP.getMinFreeHeap(); u["blk"] = ESP.getMaxAllocHeap();
#if BOARD_S3DISP
    u["psram"] = ESP.getFreePsram();
#endif
  }
  Start::json(o, millis());
  o["listen"] = listenPref; o["listenEff"] = listenOnly; o["oneBus"] = oneBus; o["link"] = splitActive() && !DUAL_BUS; o["linkMsgs"] = linkMsgs;
  o["sta"] = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("");
  {  // vilket WiFi kalibratorn sitter på: båtens nät (om inlagt) och hur många som är anslutna till N2K-Calibrator
    JsonObject w = o["wifi"].to<JsonObject>();
    wl_status_t st = WiFi.status();
    w["ssid"] = staSsid;
    w["on"] = st == WL_CONNECTED;
    if (st == WL_CONNECTED) { w["ip"] = WiFi.localIP().toString(); w["rssi"] = WiFi.RSSI(); w["ch"] = WiFi.channel(); }
    else if (staSsid.length()) w["err"] = st == WL_NO_SSID_AVAIL ? "hittar inte nätet" : st == WL_CONNECT_FAILED ? "fel lösenord?" : "ansluter…";
    w["ap"] = AP_SSID; w["apIp"] = WiFi.softAPIP().toString(); w["apN"] = WiFi.softAPgetStationNum();
  }
  {  // GPS-källor
    uint32_t now = millis(); JsonArray ga = o["gps"].to<JsonArray>();
    double b1la = NAN, b1lo = NAN, b2la = NAN, b2lo = NAN;
    for (auto &g : gps) {
      if (!g.t || now - g.t > 60000) continue;
      JsonObject j = ga.add<JsonObject>(); j["s"] = g.src; j["a"] = (now - g.t) / 1000;
      if (!isnan(g.hdop)) j["hdop"] = round(g.hdop * 10) / 10; if (g.sats >= 0) j["sat"] = g.sats; if (g.noFix) j["nofix"] = true;
      j["use"] = g.src == live.posSrc;
      if (g.src == cal.gpsSrc1) j["n"] = 1; else if (g.src == cal.gpsSrc2) j["n"] = 2;
      double la, lo; bowPosOf(cal, live, now, g.lat, g.lon, g.src, la, lo);
      if (gpsFresh(g, now) && g.src == cal.gpsSrc1) { b1la = la; b1lo = lo; }
      if (gpsFresh(g, now) && g.src == cal.gpsSrc2) { b2la = la; b2lo = lo; }
    }
    if (!isnan(b1la) && !isnan(b2la)) {
      double dn = (b2la - b1la) * 111320.0, de = (b2lo - b1lo) * 111320.0 * cos(d2r(b1la)), dd = sqrt(dn * dn + de * de);
      o["gpsDiff"] = round(dd * 10) / 10;
      if (cal.gpsAlarm > 0) { o["alarm"]["gps"] = cal.gpsAlarm; if (dd > cal.gpsAlarm) o["alarm"]["gpsOn"] = true; }
    }
  }
  if (followMmsi) { JsonObject p = o["follow"].to<JsonObject>(); p["m"] = followMmsi; if (!isnan(perfPct) && millis() - perfT < 10000) p["pct"] = round(perfPct); p["hum"] = cal.humOn; }
  if (Ghost::on || Ghost::err[0]) {
    JsonObject g = o["ghost"].to<JsonObject>(); g["on"] = Ghost::on; g["mode"] = Ghost::mode; g["m"] = Ghost::MMSI[Ghost::mode]; g["scan"] = Ghost::scanning;
    g["fin"] = Ghost::fin; g["out"] = Ghost::out; g["off"] = Ghost::offS; if (Ghost::err[0]) g["msg"] = Ghost::err;
    if (Ghost::mode == 2) g["n"] = Ghost::logName; else { g["marks"] = Ghost::nM; g["mark"] = Ghost::mark; }
    if (Ghost::on && !Ghost::scanning) { double la, lo; bowPos(cal, live, millis(), la, lo); if (!isnan(la)) g["d"] = round(Ghost::distTo(la, lo, Ghost::lat, Ghost::lon)); }
  }
  if (Sim::on) { JsonObject m = o["sim"].to<JsonObject>(); m["on"] = true; m["mode"] = Sim::mode; m["tws"] = Sim::twsBase; m["twd"] = Sim::twdBase; m["out"] = Sim::out; m["err"] = Sim::errs; m["sendOk"] = !listenOnly && busOpen;
    m["k"] = Sim::k; m["hum"] = Sim::hum; if (Sim::simEpoch > 0) m["t"] = (uint32_t)Sim::simEpoch;
    if (Sim::mode == 4) { m["mk"] = Sim::mk; m["mn"] = Sim::SHL_N; m["left"] = round(Ghost::distTo(Sim::lat, Sim::lon, Sim::SHL_LA[Sim::SHL_N - 1], Sim::SHL_LO[Sim::SHL_N - 1]) / 1852.0); }
    if (Sim::fcMsg[0]) m["fc"] = Sim::fcMsg; if (Sim::fcN) { m["ftws"] = round(Sim::tws * 10) / 10; m["ftwd"] = round(Sim::twd); } }
  if (Replay::on || Replay::err[0]) {
    JsonObject r = o["replay"].to<JsonObject>(); r["on"] = Replay::on;
    if (Replay::on) {
      r["n"] = Replay::name; r["pct"] = round(Replay::progress()); r["t"] = (uint32_t)(Replay::logMs / 1000); r["speed"] = Replay::speed; r["out"] = Replay::out;
      r["pause"] = Replay::paused; r["msgs"] = Replay::msgs; r["rep"] = Replay::repeat; r["loops"] = Replay::loops; r["hl"] = Replay::hl; r["scan"] = Replay::scanning;
      r["sendOk"] = !listenOnly && busOpen;
      if (Replay::hl && !Replay::scanning) {
        r["cur"] = Replay::cur; JsonArray ca = r["clips"].to<JsonArray>();
        for (int i = 0; i < Replay::nClips; i++) { JsonObject c = ca.add<JsonObject>(); c["k"] = Replay::KNAME[Replay::clips[i].kind]; c["v"] = round(Replay::clips[i].val * 10) / 10; c["u"] = Replay::KUNIT[Replay::clips[i].kind]; c["t"] = (uint32_t)(Replay::clips[i].t / 1000); }
      }
    }
    else r["msg"] = Replay::err;
  }
  JsonObject sd = o["sd"].to<JsonObject>(); sd["ok"] = SdLog::ok; sd["on"] = SdLog::on; sd["cur"] = SdLog::cur; sd["bytes"] = SdLog::fileBytes; if (!SdLog::ok && SdLog::why[0]) sd["why"] = SdLog::why; if (SdLog::ok) sd["mhz"] = SdLog::mhz;
  sendJson(d);
}
void handleAis() {
  JsonDocument d; JsonArray arr = d.to<JsonArray>(); uint32_t now = millis();
  for (auto &a : ais) {
    if (!a.mmsi || now - a.t > 600000UL) continue;
    JsonObject o = arr.add<JsonObject>();
    o["m"] = a.mmsi; o["la"] = round(a.lat * 1e6) / 1e6; o["lo"] = round(a.lon * 1e6) / 1e6;
    if (!isnan(a.cog)) o["c"] = round(a.cog); if (!isnan(a.sog)) o["s"] = round(a.sog * 10) / 10; if (!isnan(a.hdg)) o["h"] = round(a.hdg);
    if (a.name[0]) o["n"] = a.name; o["a"] = (now - a.t) / 1000; o["cl"] = a.cls;
  }
  if (Ghost::on && !Ghost::scanning && !isnan(Ghost::lat)) {
    JsonObject o = arr.add<JsonObject>(); o["m"] = Ghost::MMSI[Ghost::mode]; o["la"] = round(Ghost::lat * 1e6) / 1e6; o["lo"] = round(Ghost::lon * 1e6) / 1e6;
    o["c"] = round(Ghost::cog); o["s"] = round(Ghost::sog * 10) / 10; o["h"] = round(Ghost::cog); o["n"] = Ghost::NAME[Ghost::mode]; o["a"] = 0; o["cl"] = 2; o["g"] = 1;
  }
  sendJson(d);
}

// ---------- Enhetslista och flöde som JSON (skickas i bitar för att spara minne) ----------
static void hexTo(String &s, const uint8_t *d, int n) {
  static const char H[] = "0123456789ABCDEF";
  for (int i = 0; i < n; i++) { s += H[d[i] >> 4]; s += H[d[i] & 15]; }
}
static void jsonStr(String &s, const char *t) {
  s += '"';
  for (; *t; t++) { if (*t == '"' || *t == '\\') s += '\\'; s += *t; }
  s += '"';
}
static void chunkStart() {
  web.sendHeader("Cache-Control", "no-store");
  web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  web.send(200, "application/json", "");
}

void handleDevices() {
  uint32_t now = millis(); devViewT = now;
  chunkStart();
  String s; s.reserve(1500);
  s = "{\"split\":"; s += splitActive() ? "true" : "false";
  s += ",\"dual\":"; s += DUAL_BUS ? "true" : "false";
  s += ",\"listen\":"; s += listenOnly ? "true" : "false";
  s += ",\"own\":"; s += (unsigned long)MainBus.GetN2kSource();
  s += ",\"devs\":[";
  bool first = true;
  for (auto &d : devs) {
    if (d.bus == 0xFF) continue;
    if (!first) s += ',';
    first = false;
    s += "{\"b\":"; s += (unsigned long)d.bus; s += ",\"a\":"; s += (unsigned long)d.addr;
    s += ",\"age\":"; s += (unsigned long)(now - d.last); s += ",\"n\":"; s += (unsigned long)d.n;
    if (d.hasName) {
      char nb[20]; snprintf(nb, sizeof(nb), "%08lX%08lX", (unsigned long)(d.name >> 32), (unsigned long)(d.name & 0xFFFFFFFFUL));
      s += ",\"nm\":\""; s += nb; s += '"';
    }
    if (d.hasProd) { s += ",\"m\":"; jsonStr(s, d.model); s += ",\"sw\":"; jsonStr(s, d.sw); s += ",\"sn\":"; jsonStr(s, d.serial); }
    s += ",\"p\":[";
    bool fp = true;
    for (auto &q : d.pg) {
      if (!q.n) continue;
      if (!fp) s += ',';
      fp = false;
      s += '['; s += (unsigned long)q.pgn; s += ','; s += (unsigned long)q.n; s += ','; s += (unsigned long)(now - q.t);
      s += ','; s += (unsigned long)q.len; s += ",\""; hexTo(s, q.d, q.len < DEV_D ? q.len : DEV_D); s += "\"]";
    }
    s += "]}";
    web.sendContent(s); s = "";
  }
  s += "]}";
  web.sendContent(s);
  web.sendContent("");
}

void handleFlow() {
  uint32_t now = millis();
  uint32_t since = web.hasArg("since") ? strtoul(web.arg("since").c_str(), nullptr, 10) : 0;
  if (since > flowSeq) since = 0;                       // kalibratorn har startat om
  uint32_t firstSeq = flowSeq > (uint32_t)FLOW_N ? flowSeq - FLOW_N + 1 : 1;
  uint32_t from = since + 1 < firstSeq ? firstSeq : since + 1;
  chunkStart();
  String s; s.reserve(1500);
  s = "{\"seq\":"; s += (unsigned long)flowSeq; s += ",\"lost\":"; s += (unsigned long)(from - since - 1);
  s += ",\"own\":"; s += (unsigned long)MainBus.GetN2kSource(); s += ",\"m\":[";
  int k = 0;
  for (uint32_t i = from; i <= flowSeq && flowSeq; i++) {
    const FlowRec &f = flowBuf[(i - 1) % FLOW_N];
    if (f.seq != i) continue;
    if (k++) s += ',';
    s += '['; s += (unsigned long)f.seq; s += ','; s += (unsigned long)(now - f.t); s += ','; s += (unsigned long)f.bus;
    s += ','; s += (unsigned long)f.src; s += ','; s += (unsigned long)f.dst; s += ','; s += (unsigned long)f.pgn;
    s += ','; s += (unsigned long)f.len; s += ",\""; hexTo(s, f.d, f.len < FLOW_D ? f.len : FLOW_D); s += "\"]";
    if (s.length() > 1200) { web.sendContent(s); s = ""; }
  }
  s += "]}";
  web.sendContent(s);
  web.sendContent("");
}

// Testsidan: råvärde från givaren, förväntat kalibrerat värde, vad som senast skickades ut, och
// vilka andra källor på plotterbussen som skickar samma sak (då måste plottern ställas på kalibratorn).
static bool sameQuantity(int q, const DevPgn &p) {
  switch (q) {
    case Q_AWA: case Q_AWS: return p.pgn == 130306UL && p.len >= 6 && (p.d[5] & 7) == 2;   // skenbar vind
    case Q_STW: return p.pgn == 128259UL;
    case Q_HDG: return p.pgn == 127250UL;
    case Q_DEP: return p.pgn == 128267UL;
    case Q_TMP: return p.pgn == 130310UL || p.pgn == 130311UL || p.pgn == 130312UL || p.pgn == 130316UL;
  }
  return false;
}
void handleVerify() {
  uint32_t now = millis();
  JsonDocument d;
  d["split"] = splitActive(); d["listen"] = listenOnly; d["own"] = MainBus.GetN2kSource();
  d["test"] = testOn(testQ) ? testQ : -1; d["testLeft"] = testOn(testQ) ? (int)((testUntil - now + 999) / 1000) : 0;
  const Val *lv[Q_N] = {&live.awa, &live.aws, &live.stw, &live.hdg, &live.depth, &live.temp};
  const bool en[Q_N] = {cal.enWind, cal.enWind, cal.enStw, cal.enHdg, cal.enDepth, cal.enTemp};
  JsonArray qa = d["q"].to<JsonArray>();
  for (int i = 0; i < Q_N; i++) {
    JsonObject o = qa.add<JsonObject>();
    o["k"] = QKEY[i]; o["en"] = en[i]; o["ofs"] = TEST_OFS[i];
    const Val &v = *lv[i];
    if (v.t) { o["ra"] = now - v.t; o["src"] = v.src; }
    if (!isnan(v.raw)) o["r"] = round(v.raw * 100) / 100;
    if (!isnan(v.cal)) o["c"] = round(v.cal * 100) / 100;
    if (outv[i].t) { o["o"] = round(outv[i].v * 100) / 100; o["oa"] = now - outv[i].t; o["on"] = outv[i].n; o["op"] = outv[i].pass; }
    JsonArray os = o["others"].to<JsonArray>();
    for (auto &dv : devs) {
      if (dv.bus != 0) continue;
      for (auto &p : dv.pg) if (p.n && now - p.t < 10000 && sameQuantity(i, p)) {
        JsonObject x = os.add<JsonObject>(); x["a"] = dv.addr; if (dv.hasProd) x["m"] = dv.model; break;
      }
    }
  }
  sendJson(d);
}

void handleStats() { JsonDocument d; JsonObject o = d.to<JsonObject>(); buildStats(o, cal, A, millis()); sendJson(d); }
void handlePolar() { JsonDocument d; JsonObject o = d.to<JsonObject>(); buildPolar(o, A); sendJson(d); }

void handleGetConfig() {
  JsonDocument d;
  d["enWind"] = cal.enWind; d["enStw"] = cal.enStw; d["enHdg"] = cal.enHdg; d["enDepth"] = cal.enDepth;
  d["awaOffset"] = cal.awaOffset;
  JsonArray a1 = d["awaCorr"].to<JsonArray>(); for (float v : cal.awaCorr) a1.add(v);
  JsonArray a2 = d["aws"].to<JsonArray>(); for (float v : cal.aws) a2.add(v);
  d["stwFactor"] = cal.stwFactor; d["heelOn"] = cal.heelOn;
  JsonArray a3 = d["heel"].to<JsonArray>(); for (float v : cal.heel) a3.add(v);
  d["hdgOffset"] = cal.hdgOffset;
  JsonArray a4 = d["dev"].to<JsonArray>(); for (float v : cal.dev) a4.add(v);
  d["depthSetOffset"] = cal.depthSetOffset; d["depthOffset"] = cal.depthOffset;
  d["enTemp"] = cal.enTemp; d["tempOffset"] = cal.tempOffset; d["srcTemp"] = cal.srcTemp;
  d["varMode"] = cal.varMode; d["varManual"] = cal.varManual;
  d["alarmDepth"] = cal.alarmDepth; d["alarmTws"] = cal.alarmTws;
  d["sendTrue"] = cal.sendTrue;
  d["leeOn"] = cal.leeOn; d["leeK"] = cal.leeK; d["holdOn"] = cal.holdOn; d["holdKn"] = cal.holdKn;
  d["leeShow"] = cal.leeShow; d["stripOn"] = cal.stripOn; d["polTackOn"] = cal.polTackOn;
  d["twistOn"] = cal.twistOn; d["twistP"] = cal.twistK[0]; d["twistS"] = cal.twistK[1];
  d["twsBands"] = cal.twsBands; d["gpsAft"] = cal.gpsAft; d["gpsStb"] = cal.gpsStb;
  d["gpsSrc1"] = cal.gpsSrc1; d["gpsSrc2"] = cal.gpsSrc2; d["gpsAft2"] = cal.gpsAft2; d["gpsStb2"] = cal.gpsStb2; d["gpsPick"] = cal.gpsPick; d["gpsAlarm"] = cal.gpsAlarm;
  d["humOn"] = cal.humOn; d["humInst"] = cal.humInst; d["humMode"] = cal.humMode;
  JsonArray bt = d["bandTws"].to<JsonArray>(); for (float v : cal.bandTws) bt.add(v);
  JsonArray bc = d["awaCorrB"].to<JsonArray>(); for (auto &r : cal.awaCorrB) { JsonArray x = bc.add<JsonArray>(); for (float v : r) x.add(v); }
  JsonArray bw = d["awsB"].to<JsonArray>(); for (auto &r : cal.awsB) { JsonArray x = bw.add<JsonArray>(); for (float v : r) x.add(v); }
  d["srcCog"] = cal.srcCog; d["srcVar"] = cal.srcVar; d["srcRud"] = cal.srcRud; d["srcWind"] = cal.srcWind; d["srcStw"] = cal.srcStw; d["srcHdg"] = cal.srcHdg; d["srcDepth"] = cal.srcDepth; d["srcHeel"] = cal.srcHeel;
  prefs.begin("wifi", true); d["staSsid"] = prefs.getString("ssid", ""); d["apDefault"] = !prefs.isKey("apPass"); prefs.end();
  sendJson(d);
}

template <size_t N> static void readArr(JsonDocument &d, const char *k, float (&dst)[N], float lo, float hi) {
  if (d[k].is<JsonArray>() && d[k].size() == N) for (size_t i = 0; i < N; i++) dst[i] = clampd(d[k][i] | dst[i], lo, hi);
}
template <size_t M, size_t N> static void readArr2(JsonDocument &d, const char *k, float (&dst)[M][N], float lo, float hi) {
  if (!d[k].is<JsonArray>() || d[k].size() != M) return;
  for (size_t j = 0; j < M; j++) if (d[k][j].is<JsonArray>() && d[k][j].size() == N)
    for (size_t i = 0; i < N; i++) dst[j][i] = clampd(d[k][j][i] | dst[j][i], lo, hi);
}

void handlePostConfig() {
  JsonDocument d;
  if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  Cal c = cal;
  c.enWind = d["enWind"] | c.enWind; c.enStw = d["enStw"] | c.enStw; c.enHdg = d["enHdg"] | c.enHdg; c.enDepth = d["enDepth"] | c.enDepth;
  c.awaOffset = clampd(d["awaOffset"] | c.awaOffset, -180, 180);
  readArr(d, "awaCorr", c.awaCorr, -15, 15);
  readArr(d, "aws", c.aws, 0.6, 1.4);
  c.stwFactor = clampd(d["stwFactor"] | c.stwFactor, 0.5, 1.5);
  c.heelOn = d["heelOn"] | c.heelOn;
  readArr(d, "heel", c.heel, 0.7, 1.3);
  c.hdgOffset = clampd(d["hdgOffset"] | c.hdgOffset, -180, 180);
  readArr(d, "dev", c.dev, -45, 45);
  c.depthSetOffset = d["depthSetOffset"] | c.depthSetOffset;
  c.depthOffset = clampd(d["depthOffset"] | c.depthOffset, -10, 10);
  c.enTemp = d["enTemp"] | c.enTemp; c.tempOffset = clampd(d["tempOffset"] | c.tempOffset, -10, 10); c.srcTemp = d["srcTemp"] | c.srcTemp;
  c.varMode = d["varMode"] | c.varMode; c.varManual = clampd(d["varManual"] | c.varManual, -60, 60);
  c.alarmDepth = clampd(d["alarmDepth"] | c.alarmDepth, 0, 100); c.alarmTws = clampd(d["alarmTws"] | c.alarmTws, 0, 80);
  c.srcWind = d["srcWind"] | c.srcWind; c.srcStw = d["srcStw"] | c.srcStw; c.srcHdg = d["srcHdg"] | c.srcHdg;
  c.srcDepth = d["srcDepth"] | c.srcDepth; c.srcHeel = d["srcHeel"] | c.srcHeel;
  c.srcCog = d["srcCog"] | c.srcCog; c.srcVar = d["srcVar"] | c.srcVar; c.srcRud = d["srcRud"] | c.srcRud;
  c.sendTrue = d["sendTrue"] | c.sendTrue;
  c.leeOn = d["leeOn"] | c.leeOn; c.leeK = clampd(d["leeK"] | c.leeK, 0, 25); c.holdOn = d["holdOn"] | c.holdOn; c.holdKn = clampd(d["holdKn"] | c.holdKn, 1, 6);
  c.leeShow = (uint8_t)clampd(d["leeShow"] | (int)c.leeShow, 0, 3); c.stripOn = d["stripOn"] | c.stripOn; c.polTackOn = d["polTackOn"] | c.polTackOn;
  c.twistOn = d["twistOn"] | c.twistOn; c.twistK[0] = clampd(d["twistP"] | c.twistK[0], -10, 10); c.twistK[1] = clampd(d["twistS"] | c.twistK[1], -10, 10);
  // Avancerat: vindtabeller per vindstyrka
  readArr(d, "bandTws", c.bandTws, 2, 40);
  for (int b = 1; b < NB; b++) if (c.bandTws[b] < c.bandTws[b - 1] + 1) c.bandTws[b] = c.bandTws[b - 1] + 1;   // stigande, minst 1 kn isär
  readArr2(d, "awaCorrB", c.awaCorrB, -15, 15);
  readArr2(d, "awsB", c.awsB, 0.6, 1.4);
  c.twsBands = d["twsBands"] | c.twsBands;
  c.gpsAft = clampd(d["gpsAft"] | c.gpsAft, 0, 40); c.gpsStb = clampd(d["gpsStb"] | c.gpsStb, -10, 10);
  c.gpsSrc1 = d["gpsSrc1"] | c.gpsSrc1; c.gpsSrc2 = d["gpsSrc2"] | c.gpsSrc2;
  c.gpsAft2 = clampd(d["gpsAft2"] | c.gpsAft2, 0, 40); c.gpsStb2 = clampd(d["gpsStb2"] | c.gpsStb2, -10, 10);
  c.gpsPick = (uint8_t)clampd(d["gpsPick"] | (int)c.gpsPick, 0, 2); c.gpsAlarm = clampd(d["gpsAlarm"] | c.gpsAlarm, 0, 500);
  c.humOn = d["humOn"] | c.humOn; c.humInst = d["humInst"] | c.humInst; c.humMode = (uint8_t)clampd(d["humMode"] | (int)c.humMode, 0, 1);
  if (c.twsBands && !cal.twsBands && bandsUntouched(c)) bandsFromSingle(c);   // slås på första gången: börja från de vanliga tabellerna
  // Ändrad vind-, kurs- eller loggkalibrering: tvistmätningen hör till de gamla värdena
  bool hdgNew = c.hdgOffset != cal.hdgOffset || c.awaOffset != cal.awaOffset || memcmp(c.dev, cal.dev, sizeof(c.dev)) || c.twistOn != cal.twistOn || c.enWind != cal.enWind || c.enHdg != cal.enHdg;
  bool legNew = memcmp(c.twistK, cal.twistK, sizeof(c.twistK)) || memcmp(c.awaCorr, cal.awaCorr, sizeof(c.awaCorr)) || memcmp(c.awaCorrB, cal.awaCorrB, sizeof(c.awaCorrB)) || c.twsBands != cal.twsBands ||
    memcmp(c.aws, cal.aws, sizeof(c.aws)) || memcmp(c.awsB, cal.awsB, sizeof(c.awsB)) || c.stwFactor != cal.stwFactor || c.leeOn != cal.leeOn || c.leeK != cal.leeK;
  if (hdgNew) A.twist.reset(); else if (legNew) A.twist.resetLegs();
  if (hdgNew || legNew) { A.all.resetTack(); for (auto &w : A.band) w.resetTack(); }
  cal = c; saveCal();
  web.send(200, "application/json", "{\"ok\":true}");
}

// POST /api/action?do=...
void handleAction() {
  String a = web.arg("do"); uint32_t now = millis(); bool ok = true; String msg = "ok";
  // band = vindstyrka (0 lätt, 1 medel, 2 hård) i det avancerade läget
  int band = web.hasArg("band") ? web.arg("band").toInt() : -1;
  if (!cal.twsBands) band = -1;
  const char *inBand = band >= 0 ? " i den här vindstyrkan" : "";
  if ((a == "applyAws" || a == "applyTwa") && cal.twsBands && (band < 0 || band >= NB)) { ok = false; msg = "Välj vindstyrka"; }
  else if (a == "applyAws") { ok = applyAws(cal, A, band); if (ok) saveCal(); else msg = String("För lite data") + inBand + " – segla kryss och läns minst en minut vardera"; }
  else if (a == "applyTwa") { ok = applyTwa(cal, A, band); if (ok) saveCal(); else msg = String("För lite data") + inBand + " – segla kryss minst en minut på varje bog"; }
  else if (a == "applyLee") { ok = applyLee(cal, A, band); if (ok) saveCal(); else msg = String("För lite data") + inBand + " – segla kryss minst en minut på varje bog, med krängningsgivare"; }
  else if (a == "leeOff") { cal.leeOn = false; saveCal(); A.twist.resetLegs(); A.all.resetTack(); for (auto &w : A.band) w.resetTack(); }
  else if (a == "twistRef") { ok = cal.twistOn; if (ok) twistRefStart(A, now); else msg = "Slå på Masttvist under Inställningar"; }
  else if (a == "twistRefStop") A.twist.refRun = false;
  else if (a == "applyTwist") { ok = applyTwist(cal, A); if (ok) saveCal(); else msg = "För lite data – segla kryss minst en minut på varje bog"; }
  else if (a == "twistZero") { cal.twistK[0] = cal.twistK[1] = 0; saveCal(); A.all.resetTack(); for (auto &w : A.band) w.resetTack(); A.twist.reset(); }
  else if (a == "applyHeel") { ok = applyHeel(cal, A); if (ok) saveCal(); else msg = "För lite data – behöver mätning både rak och krängd"; }
  else if (a == "heelOff") { cal.heelOn = false; saveCal(); }
  else if (a == "swingStart") { for (auto &s : A.swing) s.reset(); A.swingOn = true; A.swingUntil = now + 15 * 60000UL; }
  else if (a == "swingStop") { A.swingOn = false; }
  else if (a == "applySwing") { int n = applySwing(cal, A); ok = n > 0; if (ok) { A.twist.reset(); saveCal(); msg = String(n) + " sektorer"; } else msg = "Ingen sektor har tillräckligt med data"; }
  else if (a == "resetBins") A.resetBins();
  else if (a == "resetHeel") A.resetHeel();
  else if (a == "resetRsw") A.resetRsw();
  else if (a == "resetSession") A.resetSession(now);
  else if (a == "savePolar") savePolar();
  else if (a == "resetPolar") { A.polar.clear(); A.polT[0].clear(); A.polT[1].clear(); A.polarCells = 0; savePolar(); }
  else if (a == "test") {
    String q = web.arg("q"); testQ = -1;
    for (int i = 0; i < Q_N; i++) if (q == QKEY[i]) testQ = i;
    ok = testQ >= 0; if (ok) testUntil = now + 30000; else msg = "Okänt värde";
  }
  else if (a == "testStop") { testQ = -1; testUntil = 0; }
  else { ok = false; msg = "Okänd åtgärd"; }
  JsonDocument d; d["ok"] = ok; d["msg"] = msg;
  String s; serializeJson(d, s); web.send(ok ? 200 : 409, "application/json", s);
}

// CSV-logg, strömmas i bitar
void handleLog() {
  web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  web.sendHeader("Content-Disposition", "attachment; filename=segling.csv");
  web.send(200, "text/csv", "");
  web.sendContent("sek,awa,aws_kn,stw_kn,hdg,krang,sog_kn,cog,tws_kn,twa,twd,djup_m\n");
  String buf; buf.reserve(2048);
  int start = (A.logI - A.logN + A.logCap) % (A.logCap ? A.logCap : 1);
  uint32_t t0 = A.logN ? A.log[start].t : 0;
  auto f = [&](int16_t v, double k) { if (v == INT16_MIN) buf += ","; else { buf += ","; buf += String(v / k, k >= 100 ? 2 : 1); } };
  for (int n = 0; n < A.logN; n++) {
    const LogRec &r = A.log[(start + n) % A.logCap];
    buf += String((r.t - t0) / 1000);
    f(r.awa, 10); f(r.aws, 10); f(r.stw, 100); f(r.hdg, 10); f(r.heel, 10); f(r.sog, 100); f(r.cog, 10); f(r.tws, 10); f(r.twa, 10); f(r.twd, 10); f(r.depth, 10);
    buf += "\n";
    if (buf.length() > 1800) { web.sendContent(buf); buf = ""; MainBus.ParseMessages(); }
  }
  if (buf.length()) web.sendContent(buf);
  web.sendContent("");
}

// GET /api/strip?s=1800: stripchart, äldst först. t = sekunder sedan. Värden ×10 (stw ×100), null = saknas.
void handleStrip() {
  uint32_t now = millis(); int sec = web.hasArg("s") ? web.arg("s").toInt() : 1800;
  String o; o.reserve(4096); o = "{\"dt\":2,\"k\":[\"twd\",\"twdR\",\"tws\",\"twsR\",\"stw\",\"heel\",\"lee\",\"f\"],\"r\":[";
  web.setContentLength(CONTENT_LENGTH_UNKNOWN); web.send(200, "application/json", "");
  int start = (A.stripI - A.stripN + (A.stripCap ? A.stripCap : 1)) % (A.stripCap ? A.stripCap : 1); bool first = true;
  auto v = [&](int16_t x) { if (x == INT16_MIN) o += "null"; else o += x; };
  for (int n = 0; n < A.stripN; n++) {
    const StripRec &r = A.strip[(start + n) % A.stripCap];
    uint32_t ago = (now - r.t) / 1000; if ((int)ago > sec) continue;
    if (!first) o += ","; first = false;
    o += "["; o += ago; o += ","; v(r.twd); o += ","; v(r.twdR); o += ","; v(r.tws); o += ","; v(r.twsR); o += ","; v(r.stw); o += ","; v(r.heel); o += ","; v(r.lee); o += ","; o += r.flags; o += "]";
    if (o.length() > 3500) { web.sendContent(o); o = ""; MainBus.ParseMessages(); }
  }
  o += "]}"; web.sendContent(o); web.sendContent("");
}

void handleWifi() {
  JsonDocument d;
  if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  prefs.begin("wifi", false); prefs.putString("ssid", (const char *)(d["ssid"] | "")); prefs.putString("pass", (const char *)(d["pass"] | "")); prefs.end();
  web.send(200, "application/json", "{\"ok\":true}"); delay(500); ESP.restart();
}


// Byt lösenord på kalibratorns WiFi. ESP RX får det nya lösenordet först (över WiFi), sedan startar A om.
void handleApPass() {
  JsonDocument d;
  if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  String np = (const char *)(d["pass"] | "");
  if (np.length() < 8 || np.length() > 63) { web.send(400, "text/plain", "Lösenordet måste ha 8–63 tecken"); return; }
  bool bOk = false;
  if (bIp[0] && splitActive()) {
    HTTPClient h; h.setTimeout(3000);
    if (h.begin(String("http://") + bIp + "/api/appass")) {
      h.addHeader("Content-Type", "application/json");
      JsonDocument o; o["pass"] = np; String body; serializeJson(o, body);
      bOk = h.POST(body) == 200; h.end();
    }
  }
  prefs.begin("wifi", false); prefs.putString("apPass", np); prefs.end();
  web.send(200, "application/json", bOk ? "{\"ok\":true,\"b\":true}" : "{\"ok\":true,\"b\":false}");
  delay(500); ESP.restart();
}

// Namn och lösenord för QR-koden som andra enheter skannar för att ansluta till N2K-Calibrator.
// Lämnas bara ut till den som redan är ansluten till kalibratorns eget nät, inte till enheter på båtens WiFi.
void handleApQr() {
  IPAddress r = web.client().remoteIP(), ap = WiFi.softAPIP();
  JsonDocument d;
  if (!(r[0] == ap[0] && r[1] == ap[1] && r[2] == ap[2])) {
    web.send(403, "application/json", "{\"err\":\"QR-koden visas bara för enheter som är anslutna till N2K-Calibrator.\"}");
    return;
  }
  d["ssid"] = AP_SSID; d["pass"] = apPass;
  sendJson(d);
}

// ---------- Uppdatering över WiFi (OTA) ----------
#define FW_BUILD __DATE__ " " __TIME__
const char OTA_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html><html lang="sv"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Ladda upp firmware</title><style>:root{--bg:#0C151A;--card:#121F26;--card2:#18282F;--fg:#E4ECEF;--mut:#8599A2;--line:#24363F;--acc:#D95A96}body.day{--bg:#F3F6F7;--card:#FFFFFF;--card2:#EEF2F4;--fg:#14232B;--mut:#66777F;--line:#D5DEE2;--acc:#B8246E}body.red{--bg:#000;--card:#120000;--card2:#1e0000;--fg:#ff3b30;--mut:#a3261f;--acc:#ff3b30;--line:#2a0000}body{font-family:system-ui,sans-serif;background:var(--bg);color:var(--fg);margin:0}main{padding:0 16px 20px;max-width:640px}
a{color:var(--acc)}h1{font-size:22px}.c{background:var(--card);border-radius:14px;padding:16px;margin:14px 0}
button,input{font:inherit;font-size:17px}button{background:var(--acc);color:#fff;border:0;border-radius:10px;padding:12px 18px;font-weight:600}
progress{width:100%;height:22px}.m{color:var(--mut);font-size:14px}.pnav{display:flex;gap:8px;flex-wrap:wrap;padding:0 16px 12px}.pnav a{flex:1;min-width:max-content;text-align:center;padding:12px 14px;border-radius:12px;background:var(--card,#1b263b);border:1px solid var(--line,#2b3a55);color:var(--fg,#e0e6ed);text-decoration:none;font-weight:600;font-size:15px}.pnav a.on{background:var(--acc,#4cc9f0);border-color:var(--acc,#4cc9f0);color:#000}</style></head><body>
<div id="tbar" data-title="Ladda upp firmware"></div><script src="meny.js"></script><main>
<div class="c"><div class="m">Nuvarande version byggd</div><b>%BUILD%</b></div>
<div class="c"><p>Välj filen <b>%FILE%</b> från appens sida på GitHub (Releases), eller <b>firmware.bin</b> från ett eget bygge. Filerna som slutar på <b>-hel.bin</b> är bara för USB.</p>
<input type="file" id="f" accept=".bin"><p><button onclick="up()">Ladda upp och starta om</button></p>
<progress id="p" max="100" value="0"></progress><p id="s" class="m">Kalibratorn fortsätter arbeta under uppladdningen och startar om när filen är kontrollerad. Blir något fel startar den gamla versionen.</p></div>
<script>
function up(){const f=document.getElementById('f').files[0],s=document.getElementById('s'),p=document.getElementById('p');
 if(!f){s.textContent='Välj en fil först.';return}if(!/\.bin$/i.test(f.name)){s.textContent='Filen ska sluta på .bin';return}
 const x=new XMLHttpRequest(),fd=new FormData();fd.append('fw',f,f.name);
 x.upload.onprogress=e=>{if(e.lengthComputable){p.value=e.loaded/e.total*100;s.textContent='Laddar upp… '+Math.round(p.value)+' %'}};
 x.onload=()=>{if(x.status==200){s.textContent='Klart! Startar om – sidan laddas om om 15 s.';setTimeout(()=>location.href='/',15000)}else s.textContent='Fel: '+x.responseText};
 x.onerror=()=>s.textContent='Tappade kontakten under uppladdningen. Försök igen.';
 x.open('POST','/ota');x.send(fd);s.textContent='Laddar upp…'}
</script></main></body></html>)rawliteral";

static String otaErr;

// ---------- SD-loggar ----------
static bool safeName(const String &n) { if (n.length() < 5 || n.length() > 20) return false; for (char c : n) if (!isalnum((unsigned char)c) && c != '.' && c != '_' && c != '-') return false; return true; }
void handleSdList() {
  JsonDocument d; d["ok"] = SdLog::ok; d["on"] = SdLog::on; d["cur"] = SdLog::cur; d["why"] = SdLog::why;
  if (SdLog::ok) {
    d["total"] = (double)SDX.totalBytes(); d["used"] = (double)SDX.usedBytes();
    JsonArray a = d["files"].to<JsonArray>();
    File dir = SDX.open("/logs");
    if (dir) { for (File e = dir.openNextFile(); e; e = dir.openNextFile()) { if (!e.isDirectory()) { JsonObject o = a.add<JsonObject>(); o["n"] = e.name(); o["size"] = (double)e.size(); o["t"] = (double)e.getLastWrite(); } e.close(); } dir.close(); }
  }
  sendJson(d);
}
void handleSdSet() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  if (d["on"].is<bool>()) SdLog::setOn(d["on"]);
  handleSdList();
}
// ---------- Offline-karta på SD-kortet: /karta/{z}/{x}/{y}.pbf (vektorrutor, se tools/karta) ----------
void handleTile() {
  int z = web.arg("z").toInt(), x = web.arg("x").toInt(), y = web.arg("y").toInt();
  if (!SdLog::ok || z < 0 || z > 20 || x < 0 || y < 0) { web.send(404, "text/plain", ""); return; }
  char p[48]; snprintf(p, sizeof(p), "/karta/%d/%d/%d.pbf", z, x, y);
  File f = SDX.open(p, FILE_READ);
  web.sendHeader("Cache-Control", "max-age=86400");
  web.sendHeader("Access-Control-Allow-Origin", "*");
  if (!f) { web.send(204, "application/x-protobuf", ""); return; }   // ingen ruta här: tomt (bara hav eller utanför kartan)
  web.streamFile(f, "application/x-protobuf"); f.close();
}
void handleKarta() {
  web.sendHeader("Cache-Control", "no-store");
  File f = SdLog::ok ? SDX.open("/karta/karta.json", FILE_READ) : File();
  if (!f) { web.send(200, "application/json", "{\"ok\":false}"); return; }
  String s = f.readString(); f.close();
  web.send(200, "application/json", String("{\"ok\":true,\"meta\":") + s + "}");
}

void handleSdFile() {
  String n = web.arg("n"); if (!SdLog::ok || !safeName(n)) { web.send(404, "text/plain", "Finns inte"); return; }
  if (n == SdLog::cur) { SdLog::flushBuf(); if (SdLog::f) SdLog::f.flush(); }
  File f = SDX.open(String("/logs/") + n, FILE_READ); if (!f) { web.send(404, "text/plain", "Finns inte"); return; }
  web.sendHeader("Content-Disposition", String("attachment; filename=\"") + n + "\"");
  web.sendHeader("Cache-Control", "no-store");
  web.streamFile(f, "application/octet-stream"); f.close();
}
void handleSdDel() {
  String n = web.arg("n"); if (!SdLog::ok || !safeName(n) || n == SdLog::cur) { web.send(400, "text/plain", "Kan inte ta bort"); return; }
  SDX.remove(String("/logs/") + n); handleSdList();
}

// ---------- Delat läge för alla skärmar: rutt, markerade båtar, prognosbetyg ----------
// ---------- Följd båt: prestanda till plottern som luftfuktighet (130313) ----------
// Vår VMG i procent av den följda AIS-båtens, längs vindaxeln (mot vinden på kryss, med vinden på läns).
// Plottern visar den som luftfuktighet. Utjämnas över ungefär en minut.
static void followLoad() {
  followMmsi = 0;
  File f = LittleFS.open("/st_follow.json", "r"); if (!f) return;
  JsonDocument d; if (!deserializeJson(d, f)) followMmsi = d["m"] | 0UL; f.close();
}
static void perfTick(uint32_t now) {
  uint32_t fm = followMmsi ? followMmsi : (Sim::on ? Sim::GODIVA : 0);   // i simulatorn: Godiva om ingen båt följs
  AisT *t = fm ? aisSlot(fm, false) : nullptr;
  bool ok = t && now - t->t < 60000 && !isnan(t->sog) && !isnan(t->cog) && live.sog.fresh(now, 3000) && live.cog.fresh(now, 3000) && A.twOk;
  double ax = NAN;
  if (ok) {
    double twd = A.twdS(), us = live.cog.cal;
    double rel = fabs(fmod(us - twd + 540, 360) - 180);    // vår vinkel mot vinden enligt kurs över grund
    ax = rel < 90 ? twd : fmod(twd + 180, 360);
    double vUs = live.sog.cal * cos(d2r(us - ax)), vThem = t->sog * cos(d2r(t->cog - ax));
    if (vThem > 0.3 && vUs > -1) {
      double p = 100.0 * vUs / vThem; if (p < 0) p = 0; if (p > 200) p = 200;
      perfPct = (isnan(perfPct) || now - perfT > 10000) ? p : perfPct + (p - perfPct) * 0.05;   // ca 1 min vid 1 Hz
      perfT = now;
    }
  }
  if (!(cal.humOn || (Sim::on && Sim::hum)) || isnan(perfPct) || now - perfT > 10000) return;
  double v = cal.humMode == 1 ? 50 + (perfPct - 100) : perfPct;
  if (v < 0) v = 0; if (v > 200) v = 200;
  tN2kMsg m; SetN2kPGN130313(m, 0xFF, cal.humInst, N2khs_OutsideHumidity, v); m.Priority = 5;
  sendMain(m);
}


// ---------- Uppspelning av logg från SD-kortet ----------
static void replayMsg(const tN2kMsg &m) { handleMsg(m, true); }
// ESP RX slutar skicka givardata över länken under uppspelning. Förnyas var 10:e s; släpper av sig själv efter 30 s.
static void rxPause(bool on) {
  if (!bIp[0] || !splitActive()) return;
  HTTPClient h; h.setTimeout(400); h.setConnectTimeout(400);
  if (h.begin(String("http://") + bIp + "/api/pause")) { h.addHeader("Content-Type", "application/json"); h.POST(on ? "{\"s\":30}" : "{\"s\":0}"); h.end(); }
}
static void rxPauseTick(uint32_t now) {
  static bool was = false; static uint32_t t = 0;
  bool f = fakeIn(); if (f != was || (f && now - t > 10000)) { was = f; t = now; rxPause(f); }
}
void handleReplay() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  if (d["stop"] | false) Replay::stop();
  else if (d["n"].is<const char *>()) {
    if (!SdLog::ok) { web.send(400, "application/json", "{\"err\":\"inget SD-kort\"}"); return; }
    String n = d["n"].as<String>();
    if (n == SdLog::cur) { web.send(400, "application/json", "{\"err\":\"loggen skrivs just nu\"}"); return; }
    Replay::handler = replayMsg; Sim::stop();
    if (!Replay::start(n.c_str(), d["speed"] | 1.0f, d["out"] | true, d["hl"] | false, d["repeat"] | false)) { web.send(400, "application/json", String("{\"err\":\"") + Replay::err + "\"}"); return; }
  } else {
    if (d["pause"].is<bool>()) Replay::paused = d["pause"];
    if (d["speed"].is<float>()) { float v = d["speed"]; Replay::speed = v < 0.25f ? 0.25f : (v > 50 ? 50 : v); }
    if (d["out"].is<bool>()) Replay::out = d["out"];
    if (d["repeat"].is<bool>()) Replay::repeat = d["repeat"];
    if (d["next"] | false) { if (Replay::hl && Replay::nClips && !Replay::scanning) { Replay::cur = (Replay::cur + 1) % Replay::nClips; Replay::seekTo(Replay::clips[Replay::cur].off, Replay::clips[Replay::cur].t); } }
  }
  web.send(200, "application/json", "{\"ok\":true}");
}

static const char *ST_KEYS[] = {"route", "rivs", "fcLong", "recPlan", "follow", "aisPol", "tpol", "course"};
static const int ST_N = 8;
static uint32_t stVer[ST_N] = {0};
static int stKey(const String &k) { for (int i = 0; i < ST_N; i++) if (k == ST_KEYS[i]) return i; return -1; }
void handleStateGet() {
  String k = web.arg("k"); int i = stKey(k);
  if (i < 0) { JsonDocument d; for (int j = 0; j < ST_N; j++) d[ST_KEYS[j]] = stVer[j]; sendJson(d); return; }
  web.sendHeader("Cache-Control", "no-store"); web.sendHeader("X-Ver", String(stVer[i]));
  File f = LittleFS.open(String("/st_") + k + ".json", "r");
  if (!f) { web.send(200, "application/json", "null"); return; }
  web.streamFile(f, "application/json"); f.close();
}
void handleStatePost() {
  String k = web.arg("k"); int i = stKey(k); const String &b = web.arg("plain");
  if (i < 0 || b.length() > 120000) { web.send(400, "text/plain", "Fel nyckel eller för stort"); return; }
  File f = LittleFS.open(String("/st_") + k + ".json", "w"); if (!f) { web.send(500, "text/plain", "Kan inte spara"); return; }
  f.print(b); f.close(); stVer[i]++;
  if (k == "follow") followLoad();
  if (k == "tpol" && !Ghost::on) Ghost::loadShared();
  web.send(200, "application/json", String("{\"ok\":true,\"ver\":") + stVer[i] + "}");
}

// ---------- Spår för alla skärmar: position, sann vind och ström var 10:e sekund, 8 timmar ----------
struct TrkPt { float la, lo; int16_t twd, tws10, set, drift100; uint32_t t; };
static const int TRK_N = 1440;   // 4 h var 10:e s (35 kB)
static TrkPt *trk = nullptr; static int trkHead = 0, trkCount = 0;
static double curE = 0, curN = 0; static int curK = 0;
static void trackTick(uint32_t now) {
  // ström = rörelse över grund minus rörelse genom vattnet längs sann kurs, medel över intervallet
  double var = variation(cal, live, now); if (isnan(var)) var = 0;
  if (live.sog.t && live.cog.t && live.stw.t && live.hdg.t && now - live.sog.t < 3000 && now - live.stw.t < 3000 && now - live.hdg.t < 3000) {
    double ht = d2r(live.hdg.cal + var), cr = d2r(live.cog.cal);
    curE += live.sog.cal * sin(cr) - live.stw.cal * sin(ht); curN += live.sog.cal * cos(cr) - live.stw.cal * cos(ht); curK++;
  }
  static uint32_t last = 0; if (now - last < 10000) return; last = now;
  if (!trk || isnan(live.lat) || !live.posT || now - live.posT > 10000) { curE = curN = 0; curK = 0; return; }
  double bla, blo; bowPos(cal, live, now, bla, blo);
  TrkPt &p = trk[trkHead]; p.la = bla; p.lo = blo; p.t = now;
  double d = A.twdS(), sp = A.twsS;
  p.twd = (isnan(d) || isnan(sp)) ? -1 : (int16_t)lround(fmod(d + 360, 360)); p.tws10 = isnan(sp) ? -1 : (int16_t)lround(sp * 10);
  if (curK) { double e = curE / curK, n = curN / curK; p.drift100 = (int16_t)lround(sqrt(e * e + n * n) * 100); p.set = (int16_t)lround(fmod(r2d(atan2(e, n)) + 360, 360)); }
  else { p.drift100 = -1; p.set = -1; }
  curE = curN = 0; curK = 0;
  trkHead = (trkHead + 1) % TRK_N; if (trkCount < TRK_N) trkCount++;
}
void handleTrack() {
  // [lat, lon, TWD, TWS, strömmen sätter mot, strömfart, ålder i ms] – äldst först; ?since=ms ger bara nyare punkter
  uint32_t now = millis(), since = web.hasArg("since") ? strtoul(web.arg("since").c_str(), nullptr, 10) : 0;
  chunkStart(); String s; s.reserve(1500); s = "[";
  int k = 0;
  for (int i = 0; i < trkCount; i++) {
    const TrkPt &p = trk[(trkHead - trkCount + i + TRK_N) % TRK_N];
    uint32_t age = now - p.t; if (since && age >= since) continue;
    if (k++) s += ',';
    char b[110]; snprintf(b, sizeof(b), "[%.6f,%.6f,%s,%s,%s,%s,%lu]", p.la, p.lo,
      p.twd < 0 ? "null" : String(p.twd).c_str(), p.tws10 < 0 ? "null" : String(p.tws10 / 10.0, 1).c_str(),
      p.set < 0 ? "null" : String(p.set).c_str(), p.drift100 < 0 ? "null" : String(p.drift100 / 100.0, 2).c_str(), (unsigned long)age);
    s += b; if (s.length() > 1200) { web.sendContent(s); s = ""; }
  }
  s += "]"; web.sendContent(s); web.sendContent("");
}
void handleOtaPage() {
  String h = FPSTR(OTA_HTML); char vb[64]; snprintf(vb, sizeof(vb), "version %s · %s", FW_VER, FW_BUILD); h.replace("%BUILD%", vb);
#if BOARD_S3DISP
  h.replace("%FILE%", "firmware-skarm-fnk0104s.bin");
#else
  h.replace("%FILE%", "firmware-espA-devkit.bin");
#endif
  web.send(200, "text/html", h);
}
// Fel fil gör kortet obrukbart tills det flashas med USB: ESP RX:s firmware, skärmkortets eller en hel USB-fil (-hel.bin,
// som börjar med startprogrammet). Kollas på filnamnet innan något skrivs.
static const char *otaWrongFile(String n) {
  n.toLowerCase();
  if (n.indexOf("-hel") >= 0 || n.indexOf("merged") >= 0) return "filen är för USB (-hel.bin) – välj den utan -hel";
  if (n.indexOf("givare") >= 0 || n.indexOf("espb") >= 0) return "det här är ESP RX:s firmware";
#if BOARD_S3DISP
  if (n.indexOf("devkit") >= 0 || n.indexOf("espa") >= 0) return "det här är ESP TX/RX:s firmware, inte skärmkortets";
#else
  if (n.indexOf("skarm") >= 0 || n.indexOf("fnk") >= 0) return "det här är skärmkortets firmware";
#endif
  return nullptr;
}
void handleOtaUpload() {
  HTTPUpload &u = web.upload();
  if (u.status == UPLOAD_FILE_START) {
    otaErr = "";
    if (const char *w = otaWrongFile(u.filename)) { otaErr = String("Fel fil: ") + w + ". Inget har ändrats."; return; }
    if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) otaErr = Update.errorString();
  } else if (u.status == UPLOAD_FILE_WRITE) {
    if (!otaErr.length() && Update.write(u.buf, u.currentSize) != u.currentSize) otaErr = Update.errorString();
    MainBus.ParseMessages();
  } else if (u.status == UPLOAD_FILE_END) {
    if (!otaErr.length() && !Update.end(true)) otaErr = Update.errorString();
  } else if (u.status == UPLOAD_FILE_ABORTED) {
    if (Update.isRunning()) Update.abort();
    otaErr = "avbruten";
  }
}
void handleOtaDone() {
  if (otaErr.length() || Update.hasError()) { web.send(500, "text/plain", otaErr.length() ? otaErr : String(Update.errorString())); return; }
  web.send(200, "text/plain", "OK"); delay(800); ESP.restart();
}

// Fabriksåterställning: inställningar och kalibrering, valfritt det inlärda och WiFi. SD-kortets loggar rörs aldrig.
// Kortets N2K-adress och loggarnas löpnummer behålls (adressen hittas annars om, och loggar ska inte skrivas över).
void handleFactory() {
  JsonDocument d; if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  bool learned = d["learned"] | false, wifi = d["wifi"] | false;
  Ghost::stop(); Sim::stop(); Replay::stop();
  { Preferences p; p.begin("cal", false); p.clear(); p.end(); }
  { Preferences p; p.begin("n2k", false); p.remove("listen"); p.remove("oneBus"); p.end(); }
  { Preferences p; p.begin("sd", false); p.remove("on"); p.end(); }
  { Preferences p; p.begin("start", false);
    if (learned) p.clear(); else { p.remove("line"); p.remove("def"); p.remove("seq"); p.remove("learn"); }
    p.end(); }
  if (learned) {
    { Preferences p; p.begin("polar", false); p.clear(); p.end(); }
    LittleFS.remove("/helm.bin");
    File root = LittleFS.open("/"); std::vector<String> del;
    if (root) { for (File e = root.openNextFile(); e; e = root.openNextFile()) { String n = e.name(); e.close(); int s = n.lastIndexOf('/'); if (s >= 0) n = n.substring(s + 1); if (n.startsWith("st_")) del.push_back("/" + n); } root.close(); }
    for (auto &n : del) LittleFS.remove(n);
  }
  if (wifi) { Preferences p; p.begin("wifi", false); p.clear(); p.end(); }
  A.polarDirty = false;   // spara inte polaren från minnet igen
  web.send(200, "application/json", "{\"ok\":true}"); delay(800); ESP.restart();
}

void handleMode() {
  JsonDocument d;
  if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
  prefs.begin("n2k", false); prefs.putBool("listen", d["listen"] | false); prefs.putBool("oneBus", d["oneBus"] | false); prefs.end();
  web.send(200, "application/json", "{\"ok\":true}"); delay(500); ESP.restart();
}

// ---------- Setup / loop ----------
void setupBus(tNMEA2000 &bus, const char *model, int addr, uint32_t unique, bool tx) {
  bus.SetN2kCANSendFrameBufSize(250); bus.SetN2kCANReceiveFrameBufSize(250);
  bus.SetProductInformation("VAGA-CAL-3", 100, model, "3.0.0", model);  // plottern visar sista fältet som namn
  bus.SetDeviceInformation(unique, 130, 25, 2046);
  bus.SetMode(listenOnly ? tNMEA2000::N2km_ListenOnly : tNMEA2000::N2km_ListenAndNode, addr);
  bus.EnableForward(false);
  if (tx) bus.ExtendTransmitMessages(TxPGNs);
}

#if BOARD_S3DISP
#include "display.h"
#endif

void setup() {
  Serial.begin(115200);
#if BOARD_S3DISP
  Serial.setTxTimeoutMs(0);   // USB-serien: vänta aldrig på en dator som inte är ansluten (laddare i båten)
#endif
#if BOARD_S3DISP
  Disp::begin();   // startbilden visas medan resten startar
#endif
#ifdef BOARD_TCAN485
  pinMode(23, OUTPUT); digitalWrite(23, LOW);
  pinMode(16, OUTPUT); digitalWrite(16, HIGH);
#endif
  loadCal();
  // Spår och filsystem tas först, sedan får loggen det som blir över.
  // Lämna minst 200 kB till WiFi, webbserver och SD-kortet (v1.0.30-32 tog spåret efter loggen och WiFi svalt)
  LittleFS.begin(true);
  trk = (TrkPt *)malloc(sizeof(TrkPt) * TRK_N);
  followLoad();
  Helm::load();
  Ghost::loadShared();   // målpolaren till krängnings- och roderanalysen
  Start::load();
#if BOARD_S3DISP
  long room = ((long)ESP.getFreePsram() - 1500000L) / (long)sizeof(LogRec);   // stora block hamnar i PSRAM; spara 1,5 MB till skärmen m.m.
#else
  long room = ((long)ESP.getFreeHeap() - 218000L) / (long)sizeof(LogRec);   // 18 kB till stripchartet
#endif
  A.init(millis(), (int)(room < 300 ? 300 : (room > LOG_RECORDS ? LOG_RECORDS : room)));
  loadPolar();

  uint8_t mac[6]; WiFi.macAddress(mac);
  uint32_t unique = ((uint32_t)mac[3] << 16 | mac[4] << 8 | mac[5]) & 0x1FFFFF;
  prefs.begin("n2k", true); int addrMain = prefs.getUChar("addrM", 36); listenPref = prefs.getBool("listen", false); listenOnly = listenPref; oneBus = prefs.getBool("oneBus", false);
#if DUAL_BUS
  int addrSens = prefs.getUChar("addrS", 37);
#endif
  prefs.end();

#if HAS_LINK
  // Är ESP RX (givarbussen) ansluten? Då sitter plottern bara på vår buss och vi måste skicka,
  // så "bara lyssna" gäller bara när kalibratorn sitter ensam på en odelad buss.
  Serial2.setRxBufferSize(4096);
  Serial2.begin(921600, SERIAL_8N1, LINK_RX, LINK_TX);
  gpio_pullup_en((gpio_num_t)LINK_RX);   // håll ingången stilla när ESP RX inte är inkopplad
  for (uint32_t t0 = millis(); millis() - t0 < 3500 && !linkT; ) { linkPoll(); delay(5); }
  if (linkT && !oneBus) listenOnly = false;
#endif
  setupBus(MainBus, "Spruce Hill Calibrator", addrMain, unique, true);
  MainBus.SetMsgHandler(onMainMsg); MainBus.Open(); busOpen = true;
  if (listenOnly) canHwListenOnly(true);
#if DUAL_BUS
  setupBus(SensorBus, "N2K Kalibrator (givarsida)", addrSens, (unique + 1) & 0x1FFFFF, false);
  SensorBus.SetMsgHandler(onSensorMsg); SensorBus.Open();
#endif

  SdLog::begin(MainBus.GetN2kSource());
  prefs.begin("wifi", true); String ssid = prefs.getString("ssid", ""), pass = prefs.getString("pass", ""); prefs.end();
  staSsid = ssid;
  WiFi.mode(ssid.length() ? WIFI_AP_STA : WIFI_AP);
  prefs.begin("wifi", true); apPass = prefs.getString("apPass", AP_PASS_DEFAULT); prefs.end();
  if (apPass.length() < 8) apPass = AP_PASS_DEFAULT;
  WiFi.softAP(AP_SSID, apPass.c_str()); WiFi.setSleep(false);
  apNoGateway();
  if (ssid.length()) WiFi.begin(ssid.c_str(), pass.c_str());
  MDNS.begin("calibrator");
  { Preferences pr; pr.begin("sys", false); bootCount = pr.getUInt("boots", 0) + 1; pr.putUInt("boots", bootCount); pr.end(); }
  Serial.printf("Ledigt minne efter start: %u (största block %u)\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());

  web.on("/", HTTP_GET, [] { web.send_P(200, "text/html", APP_HTML); });
  web.on("/meny.js", HTTP_GET, [] { web.sendHeader("Cache-Control", "max-age=300"); web.send_P(200, "application/javascript", MENU_JS); });
  web.on("/installningar", HTTP_GET, [] { web.send_P(200, "text/html", SETTINGS_HTML); });
  web.on("/enheter", HTTP_GET, [] { web.send_P(200, "text/html", DEVICES_HTML); });
  web.on("/api/devices", HTTP_GET, handleDevices);
  web.on("/api/flow", HTTP_GET, handleFlow);
  web.on("/test", HTTP_GET, [] { web.send_P(200, "text/html", TEST_HTML); });
  web.on("/api/verify", HTTP_GET, handleVerify);
  web.on("/api/live", HTTP_GET, handleLive);
  web.on("/api/ais", HTTP_GET, handleAis);
  web.on("/api/stats", HTTP_GET, handleStats);
  web.on("/api/polar", HTTP_GET, handlePolar);
  web.on("/api/config", HTTP_GET, handleGetConfig);
  web.on("/api/config", HTTP_POST, handlePostConfig);
  web.on("/api/action", HTTP_POST, handleAction);
  web.on("/api/log.csv", HTTP_GET, handleLog);
  web.on("/api/wifi", HTTP_POST, handleWifi);
  web.on("/api/mode", HTTP_POST, handleMode);
  web.on("/api/factory", HTTP_POST, handleFactory);
  web.on("/api/appass", HTTP_POST, handleApPass);
  web.on("/api/apqr", HTTP_GET, handleApQr);
  web.on("/api/sd", HTTP_GET, handleSdList);
  web.on("/api/sd", HTTP_POST, handleSdSet);
  web.on("/api/replay", HTTP_POST, handleReplay);
  web.on("/api/ghost", HTTP_POST, handleGhost);
  web.on("/api/helm", handleHelm);
  web.on("/api/sim", HTTP_POST, handleSim);
  web.on("/api/start", HTTP_POST, handleStart);
  web.on("/api/tile", HTTP_GET, handleTile);
  web.on("/api/karta", HTTP_GET, handleKarta);
  web.on("/api/sdfile", HTTP_GET, handleSdFile);
  web.on("/api/sddel", HTTP_POST, handleSdDel);
  web.on("/api/state", HTTP_GET, handleStateGet);
  web.on("/api/state", HTTP_POST, handleStatePost);
  web.on("/api/track", HTTP_GET, handleTrack);
  web.on("/api/strip", HTTP_GET, handleStrip);
  web.on("/ota", HTTP_GET, handleOtaPage);
  web.on("/ota", HTTP_POST, handleOtaDone, handleOtaUpload);
  web.begin();
  MDNS.addService("http", "tcp", 80);

  // Uppladdning direkt från PlatformIO över WiFi (miljö devkit_ota)
  ArduinoOTA.setHostname("calibrator");
  ArduinoOTA.setPassword(apPass.c_str());
  ArduinoOTA.setMdnsEnabled(false);   // mDNS är redan startat ovan
  ArduinoOTA.begin();
}

// Kalibratorns WiFi har inget internet. Säg det till anslutna enheter genom att DHCP inte delar ut
// någon standardgateway: telefoner och surfplattor behåller då mobildata (eller annat WiFi) för internet
// och visar "Inget internet" för det här nätet. Kontrolleras om och om igen ifall WiFi-biblioteket
// skulle starta om DHCP-servern med standardinställningarna.
static void apNoGateway() {
  esp_netif_t *ap = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
  if (!ap) return;
  uint8_t router = 0;
  if (esp_netif_dhcps_option(ap, ESP_NETIF_OP_GET, ESP_NETIF_ROUTER_SOLICITATION_ADDRESS, &router, sizeof(router)) != ESP_OK) return;
  if (!router) return;                       // redan av
  router = 0;
  esp_netif_dhcps_stop(ap);
  esp_netif_dhcps_option(ap, ESP_NETIF_OP_SET, ESP_NETIF_ROUTER_SOLICITATION_ADDRESS, &router, sizeof(router));
  esp_netif_dhcps_start(ap);
  Serial.println("WiFi: ingen gateway delas ut (inget internet)");
}

void loop() {
  { static uint32_t gwT = 0; if (millis() - gwT > 5000) { gwT = millis(); apNoGateway(); } }
  MainBus.ParseMessages();
#if BOARD_S3DISP
  MainBus.tick();
  Disp::loopTick();
#endif
#if DUAL_BUS
  SensorBus.ParseMessages();
#endif
  web.handleClient();
  ArduinoOTA.handle();
#if HAS_LINK
  linkPoll();
  if (listenOnly && linkT && millis() > 10000) ESP.restart();   // ESP RX kopplades in: starta om som sändande nod
#endif

  { static uint32_t tReq = 0; if (millis() - tReq >= 500) { tReq = millis(); devRequests(); } }
  static uint32_t t10 = 0, t1 = 0, tPol = 0;
  uint32_t now = millis();
  if (now - t10 >= 100) { t10 = now; update10Hz(A, cal, live, now); }
  if (now - t1 >= 1000) { t1 = now; update1Hz(A, cal, live, now); }
  { static uint32_t tT = 0; if (now - tT >= 1000) { tT = now; trackTick(now); } }
  SdLog::tick();
  Replay::tick();
  rxPauseTick(now);
  Ghost::tick(now);
  Sim::tick(now);
  { static uint32_t tH = 0; if (now - tH >= 1000) { tH = now; Helm::tick(now); } }
  { static uint32_t tP = 0; if (now - tP >= 1000) { tP = now; perfTick(now); } }
  { static uint32_t tS = 0; if (now - tS >= 1000) { tS = now; Start::tick(now); } }
  if (MainBus.GetN2kSource() != SdLog::ownSrc) SdLog::ownSrc = MainBus.GetN2kSource();
  if (A.polarDirty && now - tPol >= 300000) { tPol = now; savePolar(); }   // spara polaren var 5:e min vid ändring

  if (MainBus.ReadResetAddressChanged()) { prefs.begin("n2k", false); prefs.putUChar("addrM", MainBus.GetN2kSource()); prefs.end(); }
#if DUAL_BUS
  if (SensorBus.ReadResetAddressChanged()) { prefs.begin("n2k", false); prefs.putUChar("addrS", SensorBus.GetN2kSource()); prefs.end(); }
#endif
}
