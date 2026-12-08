// Victron Bluetooth (Instant readout) på ESP RX.
// Lyssnar passivt på Victron-enheternas krypterade Bluetooth-annonser, låser upp dem med varje enhets
// nyckel och gör om värdena till NMEA 2000 (127508 batteri, 127506 SOC/tid kvar, 127507 laddarstatus).
// Enheterna (MAC, nyckel, namn, N2K-instans) läggs in i appen under Victron och sparas här på ESP RX.
//
// Paketformat (Victron "Extra manufacturer data", produktannons 0x10):
//   [0..1] tillverkare 0x02E1  [2] 0x10  [3] längd  [4..5] produkt-id  [6] posttyp  [7..8] nonce  [9] nyckelns byte 0
//   [10..] krypterad data (AES-128 CTR, räknare = nonce i de två första byten)
// Bara annonser med 0x10 i byte 2 är Instant readout. Enheter i VE.Smart-nätverk skickar även andra poster.
#pragma once
#include <Arduino.h>
#include <NimBLEDevice.h>
#include <mbedtls/aes.h>
#include <Preferences.h>
#include <N2kMessages.h>
#include <math.h>

namespace vic {

static const int MAX = 8, SEEN_N = 12;

struct Cfg {
  uint8_t mac[6] = {0};     // som i VictronConnect: AA:BB:CC:DD:EE:FF -> {AA,BB,...}
  uint8_t key[16] = {0};
  char name[24] = "";
  uint8_t inst = 0;         // N2K-instans (batteri/laddare)
  bool en = true;
};

// Senaste avkodade värden. NAN = finns inte för den här enhetstypen eller saknas just nu.
struct St {
  uint32_t t = 0, n = 0, bad = 0, sentN = 0, sentT = 0;
  int8_t rssi = 0;
  uint8_t rec = 0xFF;       // Victrons posttyp (0x01 laddare, 0x02 batterimonitor, ...)
  uint16_t pid = 0;         // produkt-id
  float v = NAN, a = NAN, soc = NAN, temp = NAN, pv = NAN, vin = NAN, ain = NAN, yield = NAN, cah = NAN;
  int32_t ttg = -1;         // minuter, -1 = saknas
  uint8_t state = 0xFF, err = 0xFF;
};

struct Seen { uint8_t mac[6]; uint16_t pid; uint8_t rec; int8_t rssi; uint32_t t; };

Cfg cfg[MAX]; int cnt = 0;
St st[MAX];
Seen seen[SEEN_N]; int seenN = 0;
uint32_t advTotal = 0, advVictron = 0;
static portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
bool started = false;

inline int enabledCount() { int k = 0; for (int i = 0; i < cnt; i++) if (cfg[i].en) k++; return k; }

// ---------- Spara / läsa ----------
inline void load() {
  Preferences p; p.begin("victron", true);
  cnt = p.getUChar("n", 0); if (cnt > MAX) cnt = 0;
  if (cnt && p.getBytesLength("c") == sizeof(Cfg) * cnt) p.getBytes("c", cfg, sizeof(Cfg) * cnt); else cnt = 0;
  p.end();
}
inline void save() {
  Preferences p; p.begin("victron", false);
  p.putUChar("n", cnt);
  if (cnt) p.putBytes("c", cfg, sizeof(Cfg) * cnt); else p.remove("c");
  p.end();
}

// ---------- Avkodning ----------
static inline uint32_t bits(const uint8_t *b, int start, int n) {   // little endian, bit 0 = LSB i byte 0
  uint64_t v = 0;
  for (int i = 0; i < 8 && (start / 8 + i) < 32; i++) v |= (uint64_t)b[start / 8 + i] << (8 * i);
  return (uint32_t)((v >> (start % 8)) & ((n >= 32) ? 0xFFFFFFFFull : ((1ull << n) - 1)));
}
static inline int32_t sbits(const uint8_t *b, int start, int n) {
  uint32_t v = bits(b, start, n);
  if (v & (1u << (n - 1))) v |= ~((1u << n) - 1);
  return (int32_t)v;
}
static inline float u16f(const uint8_t *b, int i, float k) { uint16_t v = b[i] | b[i + 1] << 8; return v == 0xFFFF ? NAN : v * k; }
static inline float s16f(const uint8_t *b, int i, float k) { int16_t v = (int16_t)(b[i] | b[i + 1] << 8); return v == 0x7FFF ? NAN : v * k; }

// Fyller s ur dekrypterad data d (len byte). Returnerar false om posttypen inte stöds.
static bool decode(uint8_t rec, const uint8_t *d, int len, St &s) {
  s.v = s.a = s.soc = s.temp = s.pv = s.vin = s.ain = s.yield = s.cah = NAN; s.ttg = -1; s.state = s.err = 0xFF;
  switch (rec) {
    case 0x01:   // Laddare (SmartSolar, BlueSolar med dongel)
      if (len < 12) return false;
      s.state = d[0]; s.err = d[1];
      s.v = s16f(d, 2, 0.01f); s.a = s16f(d, 4, 0.1f);
      s.yield = u16f(d, 6, 0.01f); s.pv = u16f(d, 8, 1.0f);
      return true;
    case 0x02: { // Batterimonitor (SmartShunt, BMV-712)
      if (len < 15) return false;
      uint16_t ttg = d[0] | d[1] << 8; if (ttg != 0xFFFF) s.ttg = ttg;
      s.v = s16f(d, 2, 0.01f);
      uint16_t aux = d[6] | d[7] << 8; uint8_t auxIn = bits(d, 64, 2);
      if (auxIn == 2 && aux != 0xFFFF) s.temp = aux * 0.01f - 273.15f;   // temperatur i 0,01 K
      if (bits(d, 66, 22) != 0x1FFFFF) s.a = sbits(d, 66, 22) * 0.001f;           // mA, 0x1FFFFF = saknas
      if (bits(d, 88, 20) != 0xFFFFF) s.cah = -sbits(d, 88, 20) * 0.1f;           // förbrukade Ah = -värdet
      uint32_t soc = bits(d, 108, 10); if (soc != 0x3FF) s.soc = soc * 0.1f;
      return true;
    }
    case 0x04:   // DC/DC (Orion-Tr Smart)
      if (len < 10) return false;
      s.state = d[0]; s.err = d[1];
      s.vin = u16f(d, 2, 0.01f); s.v = s16f(d, 4, 0.01f);
      return true;
    case 0x0A: { // (Lynx Smart) BMS
      if (len < 16) return false;
      s.err = d[0];
      uint16_t ttg = d[1] | d[2] << 8; if (ttg != 0xFFFF) s.ttg = ttg;
      s.v = s16f(d, 3, 0.01f); s.a = s16f(d, 5, 0.1f);
      uint32_t soc = bits(d, 90, 10); if (soc != 0x3FF) s.soc = soc * 0.1f;
      uint32_t cah = bits(d, 100, 20); if (cah != 0xFFFFF) s.cah = -(float)cah * 0.1f;
      uint32_t t = bits(d, 120, 7); if (t != 0x7F) s.temp = (float)t - 40.0f;
      return true;
    }
    case 0x0F:   // Orion XS (officiellt format från Victron, okt 2025)
      if (len < 14) return false;
      s.state = d[0]; s.err = d[1];
      s.v = s16f(d, 2, 0.01f); s.a = s16f(d, 4, 0.1f);
      s.vin = u16f(d, 6, 0.01f); s.ain = u16f(d, 8, 0.1f);
      return true;
  }
  return false;
}

static int findCfg(const uint8_t *mac) {
  for (int i = 0; i < cnt; i++) if (!memcmp(cfg[i].mac, mac, 6)) return i;
  return -1;
}

static void noteSeen(const uint8_t *mac, uint16_t pid, uint8_t rec, int8_t rssi) {
  uint32_t now = millis(); int k = -1, old = 0;
  for (int i = 0; i < seenN; i++) { if (!memcmp(seen[i].mac, mac, 6)) { k = i; break; } if (seen[i].t < seen[old].t) old = i; }
  if (k < 0) k = seenN < SEEN_N ? seenN++ : old;
  memcpy(seen[k].mac, mac, 6); seen[k].pid = pid; seen[k].rec = rec; seen[k].rssi = rssi; seen[k].t = now;
}

// Körs i Bluetooth-tråden för varje annons
class AdvCb : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *dev) override {
    advTotal++;
    if (!dev->haveManufacturerData()) return;
    std::string md = dev->getManufacturerData();
    const uint8_t *m = (const uint8_t *)md.data(); int len = md.size();
    if (len < 11 || m[0] != 0xE1 || m[1] != 0x02 || m[2] != 0x10) return;
    advVictron++;
    const uint8_t *nat = dev->getAddress().getNative();          // minst signifikant byte först
    uint8_t mac[6]; for (int i = 0; i < 6; i++) mac[i] = nat[5 - i];
    uint16_t pid = m[4] | m[5] << 8; uint8_t rec = m[6];
    int8_t rssi = (int8_t)dev->getRSSI();
    portENTER_CRITICAL(&mux);
    int i = findCfg(mac);
    if (i < 0) noteSeen(mac, pid, rec, rssi);
    portEXIT_CRITICAL(&mux);
    if (i < 0 || !cfg[i].en) return;
    if (m[9] != cfg[i].key[0]) { portENTER_CRITICAL(&mux); st[i].bad++; st[i].rec = rec; st[i].pid = pid; st[i].rssi = rssi; portEXIT_CRITICAL(&mux); return; }
    int elen = len - 10; if (elen > 22) elen = 22;
    uint8_t in[32] = {0}, out[32] = {0}, ctr[16] = {m[7], m[8]}, blk[16] = {0}; size_t off = 0;
    memcpy(in, m + 10, elen);
    mbedtls_aes_context c; mbedtls_aes_init(&c);
    bool ok = mbedtls_aes_setkey_enc(&c, cfg[i].key, 128) == 0 && mbedtls_aes_crypt_ctr(&c, elen, &off, ctr, blk, in, out) == 0;
    mbedtls_aes_free(&c);
    if (!ok) return;
    St tmp; bool dec = decode(rec, out, elen, tmp);
    portENTER_CRITICAL(&mux);
    St &s = st[i];
    s.rec = rec; s.pid = pid; s.rssi = rssi;
    if (dec) {
      s.v = tmp.v; s.a = tmp.a; s.soc = tmp.soc; s.temp = tmp.temp; s.pv = tmp.pv; s.vin = tmp.vin; s.ain = tmp.ain;
      s.yield = tmp.yield; s.cah = tmp.cah; s.ttg = tmp.ttg; s.state = tmp.state; s.err = tmp.err;
      s.t = millis(); s.n++;
    }
    portEXIT_CRITICAL(&mux);
  }
};

static void startScan() {
  NimBLEScan *s = NimBLEDevice::getScan();
  if (s->isScanning()) return;
  s->start(0, nullptr, false);   // 0 = utan slut
}

inline void begin() {
  load();
  if (!enabledCount()) return;
  NimBLEDevice::init("");
  NimBLEScan *s = NimBLEDevice::getScan();
  s->setAdvertisedDeviceCallbacks(new AdvCb(), true);   // true: varje annons, inte bara första per enhet
  s->setActiveScan(false);                                // bara lyssna, skickar inga frågor
  s->setInterval(100); s->setWindow(60);                  // lämnar radiotid åt WiFi (OTA)
  s->setMaxResults(0);                                    // spara inga resultat, allt hanteras i onResult
  s->setDuplicateFilter(false);
  startScan();
  started = true;
}

inline void loop() {
  static uint32_t t = 0;
  if (started && millis() - t > 5000) { t = millis(); startScan(); }   // starta om avlyssningen om den skulle ha stannat
}

// ---------- NMEA 2000 ----------
static tN2kChargeState chargeState(uint8_t s) {
  switch (s) {
    case 3: return N2kCS_Bulk;
    case 4: case 246: return N2kCS_Absorption;
    case 5: case 6: return N2kCS_Float;
    case 7: case 247: return N2kCS_Equalise;
    case 2: return N2kCS_Fault;
    case 0: case 1: return N2kCS_Not_Charging;
    case 0xFF: return N2kCS_Unavailable;
  }
  return N2kCS_Not_Charging;
}
static inline double nad(float v) { return isnan(v) ? N2kDoubleNA : (double)v; }

// Bygger PGN för en enhet och lämnar dem till send(). Anropas en gång per sekund när det finns färsk data.
template <typename F> void buildPgns(int i, const St &s, F send) {
  const Cfg &c = cfg[i]; tN2kMsg m; static uint8_t sid = 0; sid = (sid + 1) % 253;
  switch (s.rec) {
    case 0x02: case 0x0A:   // batteri: spänning/ström/temperatur + SOC och tid kvar
      SetN2kDCBatStatus(m, c.inst, nad(s.v), nad(s.a), isnan(s.temp) ? N2kDoubleNA : s.temp + 273.15, sid); send(m);
      SetN2kDCStatus(m, sid, c.inst, N2kDCt_Battery, isnan(s.soc) ? 0xFF : (uint8_t)lroundf(s.soc), 0xFF,
                     s.ttg < 0 ? N2kDoubleNA : s.ttg * 60.0); send(m);
      break;
    case 0x01: case 0x04: case 0x0F:   // laddare: status + utgångens spänning och ström
      SetN2kChargerStatus(m, c.inst, c.inst, chargeState(s.state)); send(m);
      SetN2kDCBatStatus(m, c.inst, nad(s.v), nad(s.a), N2kDoubleNA, sid); send(m);
      break;
  }
}

// ---------- JSON för appen ----------
static void hex(String &o, const uint8_t *b, int n) { char x[3]; for (int i = 0; i < n; i++) { snprintf(x, 3, "%02X", b[i]); o += x; } }
static void num(String &o, const char *k, float v, int dec) {
  if (isnan(v)) return; o += ",\""; o += k; o += "\":"; o += String(v, dec);
}
static void jstr(String &o, const char *s) {
  o += '"'; for (; *s; s++) { char c = *s; if (c == '"' || c == '\\') { o += '\\'; o += c; } else if ((uint8_t)c >= 32) o += c; } o += '"';
}

inline String statusJson(int addrSensor) {
  uint32_t now = millis();
  String o; o.reserve(2400);
  o = "{\"on\":"; o += started ? "true" : "false";
  o += ",\"adv\":"; o += advTotal; o += ",\"vadv\":"; o += advVictron;
  o += ",\"addr\":"; o += addrSensor;
  o += ",\"devs\":[";
  for (int i = 0; i < cnt; i++) {
    St s; portENTER_CRITICAL(&mux); s = st[i]; portEXIT_CRITICAL(&mux);
    if (i) o += ',';
    o += "{\"name\":"; jstr(o, cfg[i].name);
    o += ",\"mac\":\""; hex(o, cfg[i].mac, 6); o += "\",\"key\":\""; hex(o, cfg[i].key, 16); o += '"';
    o += ",\"inst\":"; o += cfg[i].inst; o += ",\"en\":"; o += cfg[i].en ? "true" : "false";
    o += ",\"n\":"; o += s.n; o += ",\"bad\":"; o += s.bad; o += ",\"sent\":"; o += s.sentN;
    if (s.rec != 0xFF) { o += ",\"rec\":"; o += s.rec; o += ",\"pid\":"; o += s.pid; o += ",\"rssi\":"; o += s.rssi; }
    if (s.t) { o += ",\"age\":"; o += now - s.t; }
    num(o, "v", s.v, 2); num(o, "a", s.a, 2); num(o, "soc", s.soc, 1); num(o, "t", s.temp, 1); num(o, "pv", s.pv, 0);
    num(o, "vin", s.vin, 2); num(o, "ain", s.ain, 1); num(o, "y", s.yield, 2); num(o, "cah", s.cah, 1);
    if (s.ttg >= 0) { o += ",\"ttg\":"; o += s.ttg; }
    if (s.state != 0xFF) { o += ",\"st\":"; o += s.state; }
    if (s.err != 0xFF) { o += ",\"err\":"; o += s.err; }
    o += '}';
  }
  o += "],\"seen\":[";
  Seen sc[SEEN_N]; int sn; portENTER_CRITICAL(&mux); sn = seenN; memcpy(sc, seen, sizeof(sc)); portEXIT_CRITICAL(&mux);
  bool f = true;
  for (int i = 0; i < sn; i++) {
    if (now - sc[i].t > 120000 || findCfg(sc[i].mac) >= 0) continue;
    if (!f) o += ','; f = false;
    o += "{\"mac\":\""; hex(o, sc[i].mac, 6); o += "\",\"pid\":"; o += sc[i].pid; o += ",\"rec\":"; o += sc[i].rec;
    o += ",\"rssi\":"; o += sc[i].rssi; o += ",\"age\":"; o += now - sc[i].t; o += '}';
  }
  o += "]}";
  return o;
}

static bool parseHex(const char *s, uint8_t *out, int n) {
  int k = 0; uint8_t hi = 0; bool half = false;
  for (; *s; s++) {
    char c = *s; int v;
    if (c >= '0' && c <= '9') v = c - '0'; else if (c >= 'a' && c <= 'f') v = c - 'a' + 10; else if (c >= 'A' && c <= 'F') v = c - 'A' + 10;
    else if (c == ':' || c == '-' || c == ' ') continue; else return false;
    if (!half) { hi = v; half = true; } else { if (k >= n) return false; out[k++] = hi << 4 | v; half = false; }
  }
  return k == n && !half;
}

}  // namespace vic
