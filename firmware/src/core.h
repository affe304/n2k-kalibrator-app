// core.h – kalibrering och analys. Ingen Arduino-kod här, så den kan testas på datorn.
// Enheter internt: grader, knop, meter, millisekunder.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ArduinoJson.h>

namespace core {

// ---------- Hjälpfunktioner ----------
inline double d2r(double d) { return d * M_PI / 180.0; }
inline double r2d(double r) { return r * 180.0 / M_PI; }
inline double wrap180(double d) { d = fmod(d + 180.0, 360.0); if (d < 0) d += 360.0; return d - 180.0; }
inline double wrap360(double d) { d = fmod(d, 360.0); if (d < 0) d += 360.0; return d; }
inline double sgn(double v) { return v < 0 ? -1.0 : 1.0; }
inline double clampd(double v, double lo, double hi) { return v < lo ? lo : (v > hi ? hi : v); }

// Cirkulärt medelvärde för vinklar
struct Circ {
  double s = 0, c = 0; uint32_t n = 0;
  void add(double deg) { s += sin(d2r(deg)); c += cos(d2r(deg)); n++; }
  double mean() const { return n ? wrap360(r2d(atan2(s, c))) : NAN; }
  double spread() const { return n ? r2d(sqrt(-2 * log(fmax(1e-9, sqrt(s * s + c * c) / n)))) : NAN; } // cirkulär std
  void reset() { s = c = 0; n = 0; }
};

// ---------- Kalibrering ----------
#define CAL_VERSION 13               // 13: masttvist, 12: val för avdriftens visning, stripchart och polar per bog, 11: avdrift och stadig vind före start, 10: källor för COG/SOG, variation och roder, 9: två GPS-källor och prestanda till plottern, 8: GPS-antennens plats, 7: vindtabeller per vindstyrka, 6: vattentemperatur. Äldre versioner flyttas över (loadCal)
static const float ANG7[7] = {30, 45, 60, 90, 120, 150, 180};
static const int HEEL_N = 13;        // -30..+30 grader i steg om 5
static const float HEEL_STEP = 5;
static const int NB = 3;             // vindstyrkor i det avancerade läget: lätt, medel, hård

struct Cal {
  uint8_t version = CAL_VERSION;
  bool  enWind = true, enStw = true, enHdg = true, enDepth = true;
  float awaOffset = 0;                              // grader, + = medurs
  float awaCorr[7] = {0, 0, 0, 0, 0, 0, 0};         // grader som läggs till |AWA| vid ANG7
  float aws[7] = {1, 1, 1, 1, 1, 1, 1};             // AWS-faktor vid ANG7
  float stwFactor = 1.0;
  bool  heelOn = false;                             // använd krängningstabellen
  float heel[HEEL_N] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}; // STW-faktor vid -30..+30 (− = babord nere)
  float hdgOffset = 0;
  float dev[8] = {0, 0, 0, 0, 0, 0, 0, 0};          // deviation vid 0,45..315
  bool  depthSetOffset = false;
  float depthOffset = 0;                            // m. + = vattenlinje, − = köl
  uint8_t varMode = 0;                              // 0 = från bussen, 1 = manuell
  float varManual = 0;                              // grader, + = ost
  float alarmDepth = 0;                             // m, 0 = av
  float alarmTws = 0;                               // kn, 0 = av
  uint8_t srcWind = 255, srcStw = 255, srcHdg = 255, srcDepth = 255, srcHeel = 255;
  bool  sendTrue = false;                           // skicka egen sann vind (130306, vattenreferens)
  // --- version 6 (läggs alltid sist, så att version 5 är en början av strukturen) ---
  bool  enTemp = true;
  float tempOffset = 0;                             // °C som läggs till vattentemperaturen
  uint8_t srcTemp = 255;
  // --- version 7: vindtabeller per vindstyrka (avancerat val) ---
  // Störningen från masttoppen ändras med vindstyrkan. Med twsBands har lätt, medel och hård vind egna
  // AWA- och AWS-tabeller. Mellan mittpunkterna vägs tabellerna ihop efter TWS, så att inget hoppar.
  bool  twsBands = false;
  float bandTws[NB] = {6, 11, 17};                  // mittpunkt för varje vindstyrka, kn
  float awaCorrB[NB][7] = {};                        // som awaCorr, per vindstyrka
  float awsB[NB][7] = {{1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1}, {1, 1, 1, 1, 1, 1, 1}};   // som aws, per vindstyrka
  // --- version 8: GPS-antennens plats i båten. Positionen räknas om till fören (0/0 = ingen omräkning) ---
  float gpsAft = 0;                                 // m från fören bakåt till antennen
  float gpsStb = 0;                                 // m från mittlinjen till antennen, + = styrbord, − = babord
  // --- version 9: två GPS-källor och prestanda mot följd båt till plottern ---
  uint8_t gpsSrc1 = 255;                            // källadress GPS 1 (255 = automatiskt). gpsAft/gpsStb gäller GPS 1
  uint8_t gpsSrc2 = 255;                            // källadress GPS 2 (255 = ingen andra GPS)
  float gpsAft2 = 0, gpsStb2 = 0;                   // GPS 2:s antenn, som gpsAft/gpsStb
  uint8_t gpsPick = 0;                              // 0 = bästa (HDOP), 1 = GPS 1 i första hand, 2 = GPS 2 i första hand
  float gpsAlarm = 0;                               // m, larm om GPS 1 och 2 skiljer mer (0 = av)
  bool  humOn = false;                              // skicka prestanda mot följd båt som luftfuktighet (130313)
  uint8_t humInst = 9;                              // instans för luftfuktigheten
  uint8_t humMode = 0;                              // 0 = procent (100 = lika snabb), 1 = 50 + skillnad (50 = lika)
  // --- version 10: fler källval (255 = automatiskt) ---
  uint8_t srcCog = 255;                             // COG/SOG (129026); automatiskt = samma GPS som positionen
  uint8_t srcVar = 255;                             // variation (127258)
  uint8_t srcRud = 255;                             // rodervinkel (127245)
  // --- version 11: avdrift och stadig vind före start ---
  bool  leeOn = false;                              // räkna med avdrift i sann vind (och skicka 128000)
  float leeK = 10;                                  // avdrift i grader = leeK · |krängning| / STW²
  bool  holdOn = true;                              // håll vinden ut till plottern i låg fart under startsekvensen
  float holdKn = 3.5;                               // under den här farten (kn) hålls vinden
  // --- version 12 ---
  uint8_t leeShow = 1;                              // avdriften till plottern utöver 128000: 0 = bara 128000, 1 = som daggpunkt, 2 = som skenbar vindköld, 3 = som lufttemperatur (°C = grader avdrift)
  bool  stripOn = true;                             // spara stripchart
  bool  polTackOn = true;                           // lär polaren per bog
  // --- version 13: masttvist ---
  bool  twistOn = false;                            // rätta |AWA| per bog med lasten i riggen
  float twistK[2] = {0, 0};                         // grader som läggs till |AWA| vid 20 kn AWS. 0 = vind från babord, 1 = från styrbord
};

inline double interp7(const float *t, double a) {
  a = fabs(a);
  if (a <= ANG7[0]) return t[0];
  for (int i = 1; i < 7; i++)
    if (a <= ANG7[i]) { double f = (a - ANG7[i - 1]) / (ANG7[i] - ANG7[i - 1]); return t[i - 1] + (t[i] - t[i - 1]) * f; }
  return t[6];
}
inline double heelAt(const Cal &c, double h) {
  double x = (clampd(h, -30, 30) + 30) / HEEL_STEP;
  int i = (int)floor(x); if (i >= HEEL_N - 1) return c.heel[HEEL_N - 1];
  double f = x - i; return c.heel[i] + (c.heel[i + 1] - c.heel[i]) * f;
}
inline double devAt(const Cal &c, double hdg) {
  double x = wrap360(hdg) / 45.0; int i = (int)floor(x) % 8; double f = x - floor(x);
  return c.dev[i] + (c.dev[(i + 1) % 8] - c.dev[i]) * f;
}
// Vikt för varje vindstyrka vid en viss TWS: linjärt mellan mittpunkterna, helt den yttersta utanför dem
inline void bandWeights(const Cal &c, double tws, double w[NB]) {
  for (int b = 0; b < NB; b++) w[b] = 0;
  if (isnan(tws)) { w[1] = 1; return; }
  if (tws <= c.bandTws[0]) { w[0] = 1; return; }
  if (tws >= c.bandTws[NB - 1]) { w[NB - 1] = 1; return; }
  int i = 0; while (i < NB - 2 && tws > c.bandTws[i + 1]) i++;
  double span = c.bandTws[i + 1] - c.bandTws[i], f = span > 0.1 ? (tws - c.bandTws[i]) / span : 0;
  w[i] = 1 - f; w[i + 1] = f;
}
// Den vindstyrka vars mittpunkt ligger närmast (för statistiken och förslagen)
inline int bandOf(const Cal &c, double tws) {
  int b = 0; for (int i = 1; i < NB; i++) if (fabs(tws - c.bandTws[i]) < fabs(tws - c.bandTws[b])) b = i;
  return b;
}
inline double awaCorrAt(const Cal &c, double awaAbs, double tws) {
  if (!c.twsBands) return interp7(c.awaCorr, awaAbs);
  double w[NB], v = 0; bandWeights(c, tws, w);
  for (int b = 0; b < NB; b++) if (w[b] > 0) v += w[b] * interp7(c.awaCorrB[b], awaAbs);
  return v;
}
inline double awsFactorAt(const Cal &c, double awaAbs, double tws) {
  if (!c.twsBands) return interp7(c.aws, awaAbs);
  double w[NB], v = 0; bandWeights(c, tws, w);
  for (int b = 0; b < NB; b++) if (w[b] > 0) v += w[b] * interp7(c.awsB[b], awaAbs);
  return v;
}
// Slå på vindtabeller per vindstyrka: börjar som kopior av de vanliga, så att inget ändras i stunden
inline void bandsFromSingle(Cal &c) {
  for (int b = 0; b < NB; b++) for (int i = 0; i < 7; i++) { c.awaCorrB[b][i] = c.awaCorr[i]; c.awsB[b][i] = c.aws[i]; }
}
inline bool bandsUntouched(const Cal &c) {
  for (int b = 0; b < NB; b++) for (int i = 0; i < 7; i++) if (c.awaCorrB[b][i] != 0 || c.awsB[b][i] != 1) return false;
  return true;
}
// Masttvist: lasten i riggen följer AWS² (1,0 vid 20 kn, slutar växa vid 25 kn där man revar). Full verkan på kryss,
// ingen för motor rakt mot vinden (segel nere) och avtagande till 0 vid 90°.
inline double twistLoad(double awaAbs, double aws) {
  if (isnan(awaAbs) || isnan(aws)) return 0;
  double a = fmin(aws, 25) / 20, w = clampd((awaAbs - 10) / 10, 0, 1) * clampd((90 - awaAbs) / 45, 0, 1);
  return a * a * w;
}
// awa 0..360 (eller ±180) in, kalibrerad AWA ±180 ut. tws väljer tabell i det avancerade läget
// (kalibratorns utjämnade TWS); okänd TWS → AWS används i stället (rimligt när båten ligger still).
inline void calWind(const Cal &c, double awa, double aws, double &cAwa, double &cAws, double tws = NAN) {
  double s = wrap180(awa + c.awaOffset), m = fabs(s);
  if (isnan(tws)) tws = aws;
  m = clampd(m + awaCorrAt(c, m, tws), 0, 180);
  cAws = aws * awsFactorAt(c, m, tws);
  if (c.twistOn) m = clampd(m + c.twistK[s >= 0 ? 1 : 0] * twistLoad(m, cAws), 0, 180);
  cAwa = sgn(s) * m;
}
inline double calStw(const Cal &c, double stw, double heel, bool heelOk) {
  return stw * c.stwFactor * ((c.heelOn && heelOk) ? heelAt(c, heel) : 1.0);
}
inline double calHdg(const Cal &c, double h) { return wrap360(h + c.hdgOffset + devAt(c, h)); }

// ---------- Levande värden ----------
struct Val {
  double raw = NAN, cal = NAN; uint8_t src = 255; uint32_t t = 0;
  void set(double r, double c, uint8_t s, uint32_t now) { raw = r; cal = c; src = s; t = now ? now : 1; }
  bool fresh(uint32_t now, uint32_t ms = 2500) const { return t && now - t < ms && !isnan(cal); }
};
struct Live {
  Val awa, aws, stw, hdg, depth, heel, pitch, sog, cog, temp;   // temp = vattentemperatur °C
  Val rTws, rTwa, rTwd;                             // annan enhets sanna vind (t.ex. RSW), cal = raw
  double varBus = NAN; uint32_t varT = 0;
  uint32_t tx = 0, pass = 0;
  double stwPre = NAN;                              // STW efter faktor, före krängningskorrigering
  double lat = NAN, lon = NAN; uint32_t posT = 0;   // position (129025/129029), från vald GPS-källa
  uint8_t posSrc = 255;                             // vald GPS-källa
  double rud = NAN; uint32_t rudT = 0;              // rodervinkel (127245), grader, + = styrbord
};

inline double variation(const Cal &c, const Live &L, uint32_t now) {
  if (c.varMode == 1) return c.varManual;
  if (L.varT && now - L.varT < 600000 && !isnan(L.varBus)) return L.varBus;
  return NAN;
}

// Fören: GPS-positionen flyttad från antennen till fören med båtens kurs (rättvisande).
// Kurs från kompassen + variation, annars COG när båten rör sig. Utan kurs: antennens position.
inline bool bowPosOf(const Cal &c, const Live &L, uint32_t now, double la, double lo, uint8_t src, double &lat, double &lon);
inline bool bowPos(const Cal &c, const Live &L, uint32_t now, double &lat, double &lon) {
  return bowPosOf(c, L, now, L.lat, L.lon, L.posSrc, lat, lon);
}
// Samma för en viss källa (antennens plats för GPS 2 om källan är GPS 2)
inline bool bowPosOf(const Cal &c, const Live &L, uint32_t now, double la, double lo, uint8_t src, double &lat, double &lon) {
  lat = la; lon = lo;
  bool two = c.gpsSrc2 != 255 && src == c.gpsSrc2;
  double aft = two ? c.gpsAft2 : c.gpsAft, stb = two ? c.gpsStb2 : c.gpsStb;
  if (isnan(lat) || (aft == 0 && stb == 0)) return false;
  double h = NAN, var = variation(c, L, now);
  if (L.hdg.fresh(now, 3000)) h = L.hdg.cal + (isnan(var) ? 0 : var);
  else if (L.cog.fresh(now, 3000) && L.sog.fresh(now, 3000) && L.sog.cal > 1) h = L.cog.cal;
  if (isnan(h)) return false;
  double hr = d2r(h);
  double e = aft * sin(hr) - stb * cos(hr);   // framåt aft, åt babord stb
  double n = aft * cos(hr) + stb * sin(hr);
  lat += n / 111320.0; lon += e / (111320.0 * cos(d2r(lat)));
  return true;
}

// Sann vind ur skenbar vind (signerad, grader) och fart genom vatten
inline void trueWind(double awa, double aws, double stw, double &tws, double &twa) {
  double x = aws * cos(d2r(awa)) - stw, y = aws * sin(d2r(awa));
  tws = sqrt(x * x + y * y); twa = r2d(atan2(y, x));
}

// Avdrift i grader, + = båten glider åt styrbord (som PGN 128000). Läbogen: vind från styrbord ger avdrift åt babord.
inline double leewayAt(const Cal &c, double awa, double stw, double heel) {
  if (!c.leeOn || isnan(heel) || isnan(stw) || stw < 1.5 || isnan(awa)) return 0;
  double l = fmin(10.0, c.leeK * fabs(heel) / (stw * stw));
  return awa >= 0 ? -l : l;
}
// Sann vind med avdrift: båten rör sig genom vattnet i kursen bog + avdrift. TWA blir relativt fören.
inline void trueWindLee(double awa, double aws, double stw, double lee, double &tws, double &twa) {
  trueWind(awa - lee, aws, stw, tws, twa); twa = wrap180(twa + lee);
}

// ---------- Polar ----------
static const int PT = 11, PA = 16;                   // TWS 4..24 (steg 2), TWA 30..180 (steg 10)
struct Polar {
  uint16_t v[PT][PA];                                // STW * 100
  void clear() { memset(v, 0, sizeof(v)); }
  static int ti(double tws) { return (int)lround(clampd((tws - 4) / 2, 0, PT - 1)); }
  static int ai(double twa) { return (int)lround(clampd((fabs(twa) - 30) / 10, 0, PA - 1)); }
  double at(double tws, double twa) const {           // bilinjär, hoppar över tomma celler
    double x = clampd((tws - 4) / 2, 0, PT - 1), y = clampd((fabs(twa) - 30) / 10, 0, PA - 1);
    int x0 = (int)floor(x), y0 = (int)floor(y), x1 = x0 + 1 < PT ? x0 + 1 : x0, y1 = y0 + 1 < PA ? y0 + 1 : y0;
    double fx = x - x0, fy = y - y0, sw = 0, s = 0;
    const int xs[4] = {x0, x1, x0, x1}, ys[4] = {y0, y0, y1, y1};
    const double w[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
    for (int k = 0; k < 4; k++) { uint16_t c = v[xs[k]][ys[k]]; if (c && w[k] > 1e-6) { s += w[k] * c / 100.0; sw += w[k]; } }
    return sw > 0.2 ? s / sw : NAN;
  }
};

// ---------- Analys ----------
struct Sample { uint32_t t = 0; double hdg = NAN, stw = NAN, tws = NAN, twa = NAN, twd = NAN, vmg = NAN; };
struct Maneuver { uint32_t t; bool gybe; float angle, stwBefore, stwMin, recover, lossM; };
struct Bin { double awa = 0, awsRaw = 0, stw = 0, twsRaw = 0, twsCal = 0; uint32_t n = 0; };

struct LogRec { uint32_t t; int16_t awa, aws, stw, hdg, heel, sog, cog, tws, twa, twd, depth; };
// Stripchart: kalibrerat mot rått. ×10 utom stw (×100). flags: 1 = vinden hålls, 2 = slag/gipp pågår
struct StripRec { uint32_t t; int16_t twd, twdR, tws, twsR, stw, heel, lee; uint8_t flags; };

// Statistik för vindkalibreringen: kryss/slör/läns och TWD per bog på kryss
struct WindStat {
  Bin bins[3];
  Circ twdTack[2]; double absAwa[2] = {0, 0}, absTwa[2] = {0, 0};   // 0 = babord, 1 = styrbord
  double leeX[2] = {0, 0}; uint32_t leeN[2] = {0, 0};                // |krängning| / STW² per bog på kryss (för avdriften)
  void resetBins() { for (auto &b : bins) b = Bin(); }
  void resetTack() { for (int i = 0; i < 2; i++) { twdTack[i].reset(); absAwa[i] = absTwa[i] = 0; leeX[i] = 0; leeN[i] = 0; } }
  void reset() { resetBins(); resetTack(); }
};

// Statistik för masttvisten. TWD lagras som avvikelse från en godtycklig bas, så att vindriktningen för motor kan
// mätas både före och efter kryssen. Index 0 = vind från babord, 1 = från styrbord.
struct TwistStat {
  static const uint32_t REF_S = 120, REF_MAX = 3600;   // s mätning för motor, s som en mätning gäller
  double base = NAN; uint32_t t0 = 0;                 // bas för TWD (°) och tid (ms)
  uint32_t n[2] = {0, 0};
  double a[2] = {0, 0}, b[2] = {0, 0}, bt[2] = {0, 0}, c[2] = {0, 0}, q[2] = {0, 0};   // Σq·g·avv, Σq·g, Σq·g·t, Σq², Σq
  double tMin = 0, tMax = 0, tSum = 0;
  int side = -1, settle = 0;                          // väntar 30 s efter slag
  // vindriktning för motor, rakt mot vinden (inga segel, ingen last): högst två mätningar
  bool refRun = false; Circ refAcc; uint32_t refStart = 0; int refN = 0; double refD[2] = {0, 0}, refT[2] = {0, 0};
  // vad förklarar hoppet? 30 s-medel mot tre modeller: 0 = tvist (AWS²), 1 = avdrift (krängning/STW²), 2 = lika i all vind
  int bn = 0, blocks = 0, heelBlocks = 0; double by = 0, bf[3] = {0, 0, 0}, bq = 0, qMin = 1e9, qMax = 0; bool bHeel = true;
  double sy = 0, syy = 0, sf[3] = {0, 0, 0}, sff[3] = {0, 0, 0}, sfy[3] = {0, 0, 0};
  double st = 0, stt = 0, sty = 0, sft = 0, bT = 0;   // tid i blocken, för att räkna bort en vridning
  void reset() { *this = TwistStat(); }
  // Ny rättning: börja om med kryssen men behåll vindriktningen för motor
  void resetLegs() {
    TwistStat o; o.base = base; o.t0 = t0; o.refN = refN; o.refRun = refRun; o.refAcc = refAcc; o.refStart = refStart;
    for (int i = 0; i < 2; i++) { o.refD[i] = refD[i]; o.refT[i] = refT[i]; }
    *this = o;
  }
  void setBase(double twd, uint32_t now) { if (isnan(base)) { base = twd; t0 = now; } }
  double sec(uint32_t now) const { return (now - t0) / 1000.0; }
};

struct Analysis {
  // Sann vind, 10 Hz
  bool twOk = false;
  double twsRaw = NAN, twaRaw = NAN, tws = NAN, twa = NAN, twd = NAN, vmg = NAN;
  double twdRaw = NAN, lee = 0;                       // TWD ur okalibrerade värden, avdrift (°, + = åt styrbord)
  // Stadig vind: följer långsamt (ca 10 s) när båten seglar jämnt. Hålls ut till plottern i låg fart före start.
  double rot = 0, hdgPrev = NAN; uint32_t hdgPrevT = 0;   // girhastighet °/s (utjämnad)
  double hSs = 0, hSc = 0, hTws = NAN; uint32_t hT = 0;  // hT = senast stadigt
  bool holdReq = false, held = false;                 // holdReq sätts av startklockan, held = vinden hålls nu
  double hTwd() const { return hT ? wrap360(r2d(atan2(hSs, hSc))) : NAN; }
  // Utjämnat (ca 2 s)
  bool smInit = false, twdInit = false;              // twdInit: TWD har funnits (kräver kurs), annars är twdS() okänd
  double twsS = NAN, stwS = NAN, vmgS = NAN; double twaSs = 0, twaSc = 0, twdSs = 0, twdSc = 0;
  double twaS() const { return r2d(atan2(twaSs, twaSc)); }
  double twdS() const { return twdInit ? wrap360(r2d(atan2(twdSs, twdSc))) : NAN; }

  // Vindkalibrering: alla vindstyrkor tillsammans, och per vindstyrka (för det avancerade läget)
  WindStat all, band[NB];
  // Extern sann vind (RSW): medel-TWS per läge, TWD per bog på kryss, skillnad mot kalibratorn
  double rTws[3] = {0, 0, 0}; uint32_t rN[3] = {0, 0, 0}; Circ rTwdTack[2];
  double dTws = 0, dTwa = 0; uint32_t dN = 0;
  TwistStat twist;                                    // masttvist
  // Krängning
  double hSog[HEEL_N], hStw[HEEL_N]; uint32_t hN[HEEL_N];
  // Kompassvarv
  bool swingOn = false; uint32_t swingUntil = 0; Circ swing[8];
  // Polar
  Polar polar; bool polarDirty = false; uint32_t polarCells = 0;
  Polar polT[2];                                      // samma sak per bog: 0 = babord, 1 = styrbord
  // Stripchart: var 2:a sekund i 30 min (se StripRec)
  StripRec *strip = nullptr; int stripCap = 0, stripN = 0, stripI = 0; uint32_t stripT = 0;
  // Ringbuffert 1 Hz, 60 s
  Sample ring[60]; int ri = 0;
  // Manövrar
  Maneuver man[12]; int manN = 0;
  bool pend = false; uint32_t pendT = 0; bool pendGybe = false; double pendHdg = 0, pendStw = 0, pendVmg = 0, pendMin = 99, pendLoss = 0, pendRec = -1;
  double lastSign = 0;
  // Vindskift
  float twdHist[90]; int twdN = 0, twdI = 0; Circ twdAcc; uint32_t twdLast = 0;
  double shift = NAN, lift = NAN;
  // Session
  uint32_t sessStart = 0, sailSec = 0; double distW = 0, distG = 0; float maxStw = 0, maxSog = 0, maxTws = 0; int tacks = 0, gybes = 0;
  // Logg
  LogRec *log = nullptr; int logCap = 0, logN = 0, logI = 0;

  void resetBins() { all.reset(); for (auto &w : band) w.reset(); twist.resetLegs(); resetRsw(); }
  void resetRsw() { for (int i = 0; i < 3; i++) { rTws[i] = 0; rN[i] = 0; } rTwdTack[0].reset(); rTwdTack[1].reset(); dTws = dTwa = 0; dN = 0; }
  void resetHeel() { memset(hSog, 0, sizeof(hSog)); memset(hStw, 0, sizeof(hStw)); memset(hN, 0, sizeof(hN)); }
  void resetSession(uint32_t now) { sessStart = now; sailSec = 0; distW = distG = 0; maxStw = maxSog = maxTws = 0; tacks = gybes = 0; manN = 0; }
  void init(uint32_t now, int logRecords) {
    resetBins(); resetHeel(); polar.clear(); polT[0].clear(); polT[1].clear(); resetSession(now);
    for (int k = 900; k >= 150 && !strip; k /= 2) { strip = (StripRec *)malloc(sizeof(StripRec) * k); if (strip) stripCap = k; }
    for (int k = logRecords; k >= 300 && !log; k /= 2) { log = (LogRec *)malloc(sizeof(LogRec) * k); if (log) logCap = k; }
  }
  const Sample &ago(int s) const { return ring[(ri - 1 - s + 600) % 60]; }  // s sekunder sedan
};

// ----- 10 Hz: sann vind och utjämning -----
inline void update10Hz(Analysis &A, const Cal &c, const Live &L, uint32_t now) {
  A.twOk = L.awa.fresh(now) && L.aws.fresh(now) && L.stw.fresh(now);
  if (!A.twOk) return;
  double awaRawSigned = wrap180(L.awa.raw);
  trueWind(awaRawSigned, L.aws.raw, L.stw.raw, A.twsRaw, A.twaRaw);
  A.lee = leewayAt(c, L.awa.cal, L.stw.cal, L.heel.fresh(now) ? L.heel.cal : NAN);
  trueWindLee(L.awa.cal, L.aws.cal, L.stw.cal, A.lee, A.tws, A.twa);
  double var = variation(c, L, now);
  double hdg = L.hdg.fresh(now) ? L.hdg.cal + (isnan(var) ? 0 : var) : NAN;
  A.twd = isnan(hdg) ? NAN : wrap360(hdg + A.twa);
  A.twdRaw = L.hdg.fresh(now) ? wrap360(L.hdg.raw + (isnan(var) ? 0 : var) + A.twaRaw) : NAN;
  // girhastighet och stadig vind
  if (!isnan(hdg)) {
    if (!isnan(A.hdgPrev) && now - A.hdgPrevT < 1000 && now > A.hdgPrevT) A.rot += 0.2 * (wrap180(hdg - A.hdgPrev) / ((now - A.hdgPrevT) / 1000.0) - A.rot);
    A.hdgPrev = hdg; A.hdgPrevT = now;
  }
  bool steady = !isnan(A.twd) && L.stw.cal >= c.holdKn && fabs(A.rot) < 3;
  if (steady) {
    double kk = A.hT && now - A.hT < 30000 ? 0.01 : 1;   // ca 10 s vid 10 Hz, börja om efter en lång paus
    A.hSs += kk * (sin(d2r(A.twd)) - A.hSs); A.hSc += kk * (cos(d2r(A.twd)) - A.hSc);
    A.hTws = isnan(A.hTws) || kk == 1 ? A.tws : A.hTws + kk * (A.tws - A.hTws); A.hT = now;
  }
  A.held = c.holdOn && A.holdReq && !steady && A.hT && now - A.hT < 600000;   // högst 10 min
  A.vmg = L.stw.cal * cos(d2r(A.twa));
  const double k = 0.05;                              // ca 2 s vid 10 Hz
  if (!A.smInit) {
    A.twsS = A.tws; A.stwS = L.stw.cal; A.vmgS = A.vmg;
    A.twaSs = sin(d2r(A.twa)); A.twaSc = cos(d2r(A.twa));
    A.smInit = true;
  } else {
    A.twsS += k * (A.tws - A.twsS); A.stwS += k * (L.stw.cal - A.stwS); A.vmgS += k * (A.vmg - A.vmgS);
    A.twaSs += k * (sin(d2r(A.twa)) - A.twaSs); A.twaSc += k * (cos(d2r(A.twa)) - A.twaSc);
  }
  if (!isnan(A.twd)) {   // TWD bara när kursen är känd. Första värdet direkt, inte utjämnat från 0°
    if (!A.twdInit) { A.twdSs = sin(d2r(A.twd)); A.twdSc = cos(d2r(A.twd)); A.twdInit = true; }
    else { A.twdSs += k * (sin(d2r(A.twd)) - A.twdSs); A.twdSc += k * (cos(d2r(A.twd)) - A.twdSc); }
  }
}

// ----- Masttvist: samla data (1 Hz) -----
inline void twistRefStart(Analysis &A, uint32_t now) { A.twist.refRun = true; A.twist.refAcc.reset(); A.twist.refStart = now; }
inline void twist1Hz(Analysis &A, const Cal &c, const Live &L, uint32_t now) {
  TwistStat &W = A.twist;
  if (!c.twistOn) { W.refRun = false; return; }
  if (!A.twOk || isnan(A.twd)) { W.settle = 0; return; }
  bool steady = fabs(A.rot) < 3;
  if (W.refRun) {
    if (now - W.refStart > 480000) W.refRun = false;    // ger upp efter 8 min
    // AWA med bara monteringsfelet rättat: tabellerna gäller kryss och skulle ge ett hopp runt 0°
    double a = wrap180(L.awa.raw + (c.enWind ? c.awaOffset : 0)), tws, twa; trueWind(a, L.aws.cal, L.stw.cal, tws, twa);
    if (W.refRun && fabs(a) < 15 && L.stw.cal > 1 && tws > 3 && steady) {
      W.refAcc.add(wrap360(A.twd - A.twa + twa));
      if (W.refAcc.n >= TwistStat::REF_S) {
        double d = W.refAcc.mean(); W.setBase(d, now);
        double t = W.sec(now); if (W.refN == 2) { W.refD[0] = W.refD[1]; W.refT[0] = W.refT[1]; W.refN = 1; }
        W.refD[W.refN] = wrap180(d - W.base); W.refT[W.refN] = t; W.refN++; W.refRun = false;
      }
    }
    return;                                             // räkna inte motorgången som kryss
  }
  double at = fabs(A.twa), aa = fabs(L.awa.cal);
  if (at >= 70 || aa < 18 || L.stw.cal < 2) { W.settle = 0; return; }
  int t = A.twa > 0 ? 1 : 0;
  if (t != W.side || !steady) { W.side = t; W.settle = 0; W.bn = 0; W.by = W.bq = W.bT = 0; for (double &v : W.bf) v = 0; W.bHeel = true; }
  if (++W.settle <= 30) return;
  double s1, t1, s2, t2; trueWind(aa + 1, L.aws.cal, L.stw.cal, s1, t1); trueWind(aa - 1, L.aws.cal, L.stw.cal, s2, t2);
  double G = (t1 - t2) / 2; if (G < 0.5) return;        // ° TWA per ° AWA
  W.setBase(A.twd, now);
  double q = twistLoad(aa, L.aws.cal), y = wrap180(A.twd - W.base), ts = W.sec(now), w = q / G;
  if (!(W.n[0] + W.n[1])) W.tMin = ts;
  W.tMax = ts; W.tSum += ts;
  W.n[t]++; W.a[t] += w * y; W.b[t] += w; W.bt[t] += w * ts; W.c[t] += q * q; W.q[t] += q;
  // 30 s-block för jämförelsen
  bool hOk = L.heel.fresh(now); if (!hOk) W.bHeel = false;
  double sg = t ? -1 : 1, f[3] = {sg * q * G, hOk ? sg * fabs(L.heel.cal) / (L.stw.cal * L.stw.cal) * (G - 1) : 0, sg * G};
  W.by += y; W.bq += q; W.bT += ts; for (int i = 0; i < 3; i++) W.bf[i] += f[i];
  if (++W.bn == 30) {
    double my = W.by / 30, mq = W.bq / 30; W.sy += my; W.syy += my * my; W.blocks++; if (W.bHeel) W.heelBlocks++;
    W.qMin = fmin(W.qMin, mq); W.qMax = fmax(W.qMax, mq);
    for (int i = 0; i < 3; i++) { double m = W.bf[i] / 30; W.sf[i] += m; W.sff[i] += m * m; W.sfy[i] += m * my; W.bf[i] = 0; if (!i) W.sft += m * W.bT / 30; }
    { double mt = W.bT / 30; W.st += mt; W.stt += mt * mt; W.sty += mt * my; }
    W.bn = 0; W.by = W.bq = W.bT = 0; W.bHeel = true;
  }
}

// ----- 1 Hz: statistik, polar, manövrar, skift, session, logg -----
inline void update1Hz(Analysis &A, const Cal &c, const Live &L, uint32_t now) {
  bool sail = A.twOk && L.stw.cal > 1.0;
  double twaS = A.twaS(), twdS = A.twdS();
  twist1Hz(A, c, L, now);

  // Ringbuffert
  Sample s; s.t = now;
  if (A.twOk) { s.hdg = L.hdg.fresh(now) ? L.hdg.cal : NAN; s.stw = L.stw.cal; s.tws = A.tws; s.twa = A.twa; s.twd = A.twd; s.vmg = A.vmg; }
  A.ring[A.ri] = s; A.ri = (A.ri + 1) % 60;

  if (sail) {
    // Kryss/slör/läns, både för alla vindstyrkor och för den vindstyrka som gäller nu
    double at = fabs(A.twa); int b = at < 70 ? 0 : (at > 120 ? 2 : 1);
    WindStat *ws[2] = {&A.all, &A.band[bandOf(c, A.twsS)]};
    for (WindStat *w : ws) {
      Bin &x = w->bins[b];
      x.awa += fabs(L.awa.cal); x.awsRaw += L.aws.raw; x.stw += L.stw.cal; x.twsRaw += A.twsRaw; x.twsCal += A.tws; x.n++;
      // TWD per bog på kryss
      if (at < 70 && !isnan(A.twd)) {
        int t = A.twa > 0 ? 1 : 0;
        w->twdTack[t].add(A.twd); w->absAwa[t] += fabs(L.awa.cal); w->absTwa[t] += at;
        if (L.heel.fresh(now) && L.stw.cal > 1.5) { w->leeX[t] += fabs(L.heel.cal) / (L.stw.cal * L.stw.cal); w->leeN[t]++; }
      }
    }
  }
  // Extern sann vind (RSW): samma indelning som kalibratorns, så att de kan jämföras
  if (sail && L.rTws.fresh(now) && L.rTwa.fresh(now)) {
    double ra = fabs(wrap180(L.rTwa.cal)); int b = ra < 70 ? 0 : (ra > 120 ? 2 : 1);
    A.rTws[b] += L.rTws.cal; A.rN[b]++;
    double var = variation(c, L, now);
    double rtwd = L.rTwd.fresh(now) ? L.rTwd.cal : (L.hdg.fresh(now) ? wrap360(L.hdg.cal + (isnan(var) ? 0 : var) + wrap180(L.rTwa.cal)) : NAN);
    if (ra < 70 && !isnan(rtwd)) A.rTwdTack[wrap180(L.rTwa.cal) > 0 ? 1 : 0].add(rtwd);
    A.dTws += L.rTws.cal - A.tws; A.dTwa += fabs(wrap180(L.rTwa.cal)) - fabs(A.twa); A.dN++;
  }
  // Krängning (rå logg × faktor mot SOG)
  if (L.heel.fresh(now) && L.sog.fresh(now) && L.stw.fresh(now) && !isnan(L.stwPre) && L.stwPre > 1.5) {
    int i = (int)lround(clampd((L.heel.cal + 30) / HEEL_STEP, 0, HEEL_N - 1));
    A.hSog[i] += L.sog.cal; A.hStw[i] += L.stwPre; A.hN[i]++;
  }
  // Kompassvarv
  if (A.swingOn) {
    if (now > A.swingUntil) A.swingOn = false;
    double var = variation(c, L, now);
    if (L.sog.fresh(now) && L.cog.fresh(now) && L.hdg.fresh(now) && L.sog.cal > 1.5) {
      int sec = (int)lround(wrap360(L.hdg.raw) / 45.0) % 8;
      A.swing[sec].add(wrap180(L.cog.cal - (isnan(var) ? 0 : var) - L.hdg.raw));
    }
  }
  // Polar: 10 s stadig kurs
  if (sail && A.tws > 3) {
    Circ h; double st = 0, tw = 0; Circ ta; int n = 0; bool same = true;
    for (int k = 0; k < 10; k++) {
      const Sample &q = A.ago(k);
      if (!q.t || now - q.t > 11000 || isnan(q.hdg) || isnan(q.stw)) { n = 0; break; }
      h.add(q.hdg); st += q.stw; tw += q.tws; ta.add(q.twa); n++;
      if (sgn(q.twa) != sgn(A.twa)) same = false;
    }
    if (n == 10 && same && h.spread() < 6) {
      double avgStw = st / 10, avgTws = tw / 10, avgTwa = fabs(wrap180(ta.mean()));
      if (avgTwa >= 25) {
        int ti = Polar::ti(avgTws), ai = Polar::ai(avgTwa);
        uint16_t v = (uint16_t)lround(avgStw * 100);
        if (v > A.polar.v[ti][ai]) { if (!A.polar.v[ti][ai]) A.polarCells++; A.polar.v[ti][ai] = v; A.polarDirty = true; }
        Polar &pt = A.polT[A.twa > 0 ? 1 : 0];
        if (c.polTackOn && v > pt.v[ti][ai]) { pt.v[ti][ai] = v; A.polarDirty = true; }
      }
    }
  }
  // Manövrar: TWA byter tecken
  if (A.twOk && A.smInit) {
    double sg = sgn(twaS);
    // Bogen räknas som bytt först när TWA är tydligt på andra sidan (>20°)
    if (fabs(twaS) > 20 && A.lastSign != 0 && sg != A.lastSign && !A.pend && !A.swingOn && A.stwS > 1.0) {
      Circ h; double st = 0, vm = 0, ta = 0; int n = 0;
      for (int k = 8; k < 20; k++) { const Sample &q = A.ago(k); if (!q.t || isnan(q.hdg)) continue; h.add(q.hdg); st += q.stw; vm += q.vmg; ta += fabs(q.twa); n++; }
      if (n >= 5 && h.spread() < 15) {   // stadig kurs före manövern
        A.pend = true; A.pendT = now; A.pendHdg = h.mean(); A.pendStw = st / n; A.pendGybe = ta / n > 90;
        A.pendVmg = fabs(vm / n); A.pendMin = 99; A.pendLoss = 0; A.pendRec = -1;
      }
    }
    if (fabs(twaS) > 20) A.lastSign = sg;
  }
  if (A.pend) {
    double el = (now - A.pendT) / 1000.0;
    if (A.twOk) {
      A.pendMin = fmin(A.pendMin, L.stw.cal);
      A.pendLoss += (A.pendVmg - fabs(A.vmg)) * 1.0;   // kn·s
      if (A.pendRec < 0 && el > 3 && L.stw.cal >= 0.9 * A.pendStw) A.pendRec = el;
    }
    if (el >= 30) {
      Circ h; for (int k = 0; k < 10; k++) { const Sample &q = A.ago(k); if (q.t && !isnan(q.hdg)) h.add(q.hdg); }
      Maneuver m; m.t = A.pendT; m.gybe = A.pendGybe; m.angle = (float)fabs(wrap180(h.mean() - A.pendHdg));
      m.stwBefore = A.pendStw; m.stwMin = A.pendMin; m.recover = A.pendRec < 0 ? 30 : A.pendRec; m.lossM = A.pendLoss * 0.514444;
      if (m.angle > 40 && m.angle < 150 && h.spread() < 15) {   // rimlig vinkel och stadig kurs efteråt
        memmove(&A.man[1], &A.man[0], sizeof(Maneuver) * 11); A.man[0] = m; if (A.manN < 12) A.manN++;
        if (m.gybe) A.gybes++; else A.tacks++;
      }
      A.pend = false;
    }
  }
  // Vindskift: medel var 10:e s, 15 min historik
  if (A.twOk && !isnan(A.twd)) A.twdAcc.add(A.twd);
  if (now - A.twdLast >= 10000) {
    A.twdLast = now;
    if (A.twdAcc.n >= 5) { A.twdHist[A.twdI] = (float)A.twdAcc.mean(); A.twdI = (A.twdI + 1) % 90; if (A.twdN < 90) A.twdN++; }
    A.twdAcc.reset();
  }
  if (A.twdN >= 6 && A.twOk) {
    Circ ref; for (int k = 0; k < A.twdN; k++) ref.add(A.twdHist[k]);
    A.shift = wrap180(twdS - ref.mean());
    A.lift = fabs(twaS) < 90 ? A.shift * sgn(twaS) : -A.shift * sgn(twaS);  // läns: tvärtom
  } else A.shift = A.lift = NAN;
  // Session
  if (L.stw.fresh(now)) { A.distW += L.stw.cal / 3600.0; A.maxStw = fmax(A.maxStw, (float)A.stwS); if (L.stw.cal > 1) A.sailSec++; }
  if (L.sog.fresh(now)) { A.distG += L.sog.cal / 3600.0; A.maxSog = fmax(A.maxSog, (float)L.sog.cal); }
  if (A.twOk) A.maxTws = fmax(A.maxTws, (float)A.twsS);
  // Stripchart, var 2:a sekund
  if (A.strip && c.stripOn && now - A.stripT >= 2000) {
    A.stripT = now;
    auto q = [](double v, double k) -> int16_t { return isnan(v) ? INT16_MIN : (int16_t)lround(clampd(v * k, -32000, 32000)); };
    StripRec r; r.t = now;
    r.twd = q(A.twOk ? A.twd : NAN, 10); r.twdR = q(A.twOk ? A.twdRaw : NAN, 10);
    r.tws = q(A.twOk ? A.tws : NAN, 10); r.twsR = q(A.twOk ? A.twsRaw : NAN, 10);
    r.stw = q(L.stw.fresh(now) ? L.stw.cal : NAN, 100); r.heel = q(L.heel.fresh(now) ? L.heel.cal : NAN, 10);
    r.lee = q(A.twOk ? A.lee : NAN, 10); r.flags = (A.held ? 1 : 0) | (A.pend ? 2 : 0);
    A.strip[A.stripI] = r; A.stripI = (A.stripI + 1) % A.stripCap; if (A.stripN < A.stripCap) A.stripN++;
  }
  // Logg
  if (A.log) {
    auto q = [](double v, double k) -> int16_t { return isnan(v) ? INT16_MIN : (int16_t)lround(clampd(v * k, -32000, 32000)); };
    LogRec r; r.t = now;
    r.awa = q(L.awa.fresh(now) ? L.awa.cal : NAN, 10); r.aws = q(L.aws.fresh(now) ? L.aws.cal : NAN, 10);
    r.stw = q(L.stw.fresh(now) ? L.stw.cal : NAN, 100); r.hdg = q(L.hdg.fresh(now) ? L.hdg.cal : NAN, 10);
    r.heel = q(L.heel.fresh(now) ? L.heel.cal : NAN, 10); r.sog = q(L.sog.fresh(now) ? L.sog.cal : NAN, 100);
    r.cog = q(L.cog.fresh(now) ? L.cog.cal : NAN, 10); r.tws = q(A.twOk ? A.tws : NAN, 10); r.twa = q(A.twOk ? A.twa : NAN, 10);
    r.twd = q(A.twOk ? A.twd : NAN, 10); r.depth = q(L.depth.fresh(now, 5000) ? L.depth.cal : NAN, 10);
    A.log[A.logI] = r; A.logI = (A.logI + 1) % A.logCap; if (A.logN < A.logCap) A.logN++;
  }
}

// ---------- Förslag ----------
// AWS-faktor på kryss som ger samma TWS som på läns
inline double suggestAws(const WindStat &W, double &atAwa) {
  const Bin &u = W.bins[0], &d = W.bins[2];
  if (u.n < 60 || d.n < 60) return NAN;
  double target = d.twsCal / d.n, awa = u.awa / u.n, aws = u.awsRaw / u.n, stw = u.stw / u.n;
  atAwa = awa;
  double lo = 0.6, hi = 1.4;
  for (int i = 0; i < 40; i++) { double mid = (lo + hi) / 2, tws, twa; trueWind(awa, aws * mid, stw, tws, twa); if (tws < target) lo = mid; else hi = mid; }
  return (lo + hi) / 2;
}
// TWA-fel på kryss: + = TWA visar för smalt. Ger förslag på ändring av |AWA| i grader.
inline double suggestTwa(const WindStat &W, double &twaErr, double &jump) {
  if (W.twdTack[0].n < 60 || W.twdTack[1].n < 60) return NAN;
  jump = wrap180(W.twdTack[0].mean() - W.twdTack[1].mean());   // babord − styrbord
  twaErr = jump / 2;
  double awa = (W.absAwa[0] / W.twdTack[0].n + W.absAwa[1] / W.twdTack[1].n) / 2;
  double twa = (W.absTwa[0] / W.twdTack[0].n + W.absTwa[1] / W.twdTack[1].n) / 2;
  return twaErr * awa / fmax(twa, 1);
}
// Förslag på masttvist per bog (nya totala värden, ° vid 20 kn AWS). refUse: 0 = ingen användbar vindriktning för motor,
// då rättas bogarna lika, 1 = en mätning, 2 = två mätningar där vindens vridning emellan räknas bort linjärt.
// 3 = mätning finns, men skillnaden mellan bogarna är inte större än vindens egen pendling: då rättas bogarna lika.
// Hela kryssen måste ligga inom en timme från mätningen, annars används den inte.
// Hur mycket vinden pendlar (°, spridning mellan 30 s-block när tvisten och en jämn vridning räknats bort). NAN = för lite data
inline double twistNoise(const TwistStat &W, double sl) {
  if (W.blocks < 8) return NAN;
  double N = W.blocks, y = W.sy - sl * W.st, yy = W.syy - 2 * sl * W.sty + sl * sl * W.stt - y * y / N;
  double xx = W.sff[0] - W.sf[0] * W.sf[0] / N, xy = W.sfy[0] - sl * W.sft - W.sf[0] * y / N;
  if (xx > 1e-9) yy -= xy * xy / xx;
  return fmax(0.5, sqrt(fmax(0, yy) / (N - 2)));
}
inline bool suggestTwist(const Cal &c, const Analysis &A, double k[2], int &refUse, double &ref) {
  const TwistStat &W = A.twist; refUse = 0; ref = NAN;
  if (W.n[0] < 60 || W.n[1] < 60 || W.c[0] <= 0 || W.c[1] <= 0) return false;
  double r = 0, sl = 0, tm = W.tSum / (W.n[0] + W.n[1]), lim = TwistStat::REF_MAX;
  auto ok = [&](int i) { return fabs(W.refT[i] - W.tMin) <= lim && fabs(W.refT[i] - W.tMax) <= lim; };
  if (W.refN == 2 && ok(0) && ok(1) && W.refT[0] < tm && W.refT[1] > tm && W.refT[1] - W.refT[0] > 300) {
    sl = wrap180(W.refD[1] - W.refD[0]) / (W.refT[1] - W.refT[0]); r = W.refD[0] - sl * W.refT[0]; refUse = 2;
  } else if (W.refN) {
    int i = W.refN == 2 && fabs(W.refT[1] - tm) < fabs(W.refT[0] - tm) ? 1 : 0;
    if (!ok(i) && W.refN == 2) i = 1 - i;
    if (ok(i)) { r = W.refD[i]; refUse = 1; }
  }
  // Vindriktningen som ger samma tvist på båda bogarna. Skiljer facit mindre från den än pendlingen är skillnaden inte säker.
  double rs = (W.a[0] / W.c[0] + W.a[1] / W.c[1] - sl * (W.bt[0] / W.c[0] + W.bt[1] / W.c[1])) / (W.b[0] / W.c[0] + W.b[1] / W.c[1]);
  if (refUse) { double sd = twistNoise(W, sl); if (isnan(sd) || fabs(r - rs) < sd * (refUse == 2 ? 1.2 : 1.7)) { refUse = 3; r = rs; } }
  else r = rs;
  ref = wrap360(W.base + r + sl * tm);
  k[0] = c.twistK[0] + (W.a[0] - r * W.b[0] - sl * W.bt[0]) / W.c[0];
  k[1] = c.twistK[1] - (W.a[1] - r * W.b[1] - sl * W.bt[1]) / W.c[1];
  return true;
}
// Vad hoppet vid slag följer: 0 = AWS² (tvist), 1 = krängning/STW² (avdrift), 2 = lika i all vind (AWA-tabellen),
// −1 = går inte att skilja, −2 = för lite data eller för lika vind, −3 = inget hopp att förklara
inline int twistCause(const Analysis &A) {
  const TwistStat &W = A.twist; double N = W.blocks;
  if (W.n[0] < 120 || W.n[1] < 120 || W.blocks < 12 || W.qMax < 1.5 * W.qMin) return -2;
  double yy = W.syy - W.sy * W.sy / N, sse[3], ex[3];
  for (int i = 0; i < 3; i++) {
    double xx = W.sff[i] - W.sf[i] * W.sf[i] / N, xy = W.sfy[i] - W.sf[i] * W.sy / N;
    ex[i] = xx > 1e-9 ? xy * xy / xx : 0; sse[i] = yy - ex[i];
    if (i == 1 && (W.heelBlocks < W.blocks || xx <= 1e-9)) sse[i] = 1e9;
  }
  int b = 0; for (int i = 1; i < 3; i++) if (sse[i] < sse[b]) b = i;
  if (sqrt(fmax(0, ex[b]) / N) < 0.5) return -3;         // hopp under ca 1°
  for (int i = 0; i < 3; i++) if (i != b && sse[b] > 0.6 * sse[i]) return -1;
  return b;
}
// Avdrift som förklaring till hoppet vid slag. Ger förslag på leeK (och medelavdriften på kryss i x · leeK).
// Avdrift gör |TWA| större med λ·(dTWA/dAWA − 1), så hoppet säger hur mycket avdrift som saknas.
inline double suggestLee(const Cal &c, const WindStat &W, double &x) {
  double err, jump; if (isnan(suggestTwa(W, err, jump))) return NAN;
  if (W.leeN[0] < 60 || W.leeN[1] < 60) return NAN;
  x = (W.leeX[0] / W.leeN[0] + W.leeX[1] / W.leeN[1]) / 2;
  if (x < 0.05) return NAN;                            // för lite krängning för att skilja avdrift från annat
  const Bin &u = W.bins[0]; if (u.n < 60) return NAN;
  double awa = u.awa / u.n, aws = u.awsRaw / u.n, stw = u.stw / u.n, s1, t1, s2, t2;
  trueWind(awa + 1, aws, stw, s1, t1); trueWind(awa - 1, aws, stw, s2, t2);
  double gain = (t1 - t2) / 2 - 1; if (gain < 0.1) return NAN;
  return clampd((c.leeOn ? c.leeK : 0) + err / (gain * x), 0, 25);
}
inline double suggestAws(const Analysis &A, double &atAwa) { return suggestAws(A.all, atAwa); }
inline double suggestTwa(const Analysis &A, double &twaErr, double &jump) { return suggestTwa(A.all, twaErr, jump); }
// Krängningstabell relativt rak båt. Fyller f[] och returnerar antal bins med data.
inline int suggestHeel(const Analysis &A, double f[HEEL_N], bool has[HEEL_N]) {
  double cs = 0, cw = 0; int nb = 0;
  for (int i = 5; i <= 7; i++) if (A.hN[i] >= 30) { cs += A.hSog[i]; cw += A.hStw[i]; }
  for (int i = 0; i < HEEL_N; i++) { has[i] = A.hN[i] >= 30; f[i] = has[i] ? A.hSog[i] / A.hStw[i] : NAN; if (has[i]) nb++; }
  if (cw <= 0 || nb < 2) return 0;
  double ref = cs / cw;
  for (int i = 0; i < HEEL_N; i++) if (has[i]) f[i] /= ref;
  // fyll luckor: linjärt mellan kända, annars närmaste
  for (int i = 0; i < HEEL_N; i++) if (!has[i]) {
    int a = i - 1, b = i + 1; while (a >= 0 && !has[a]) a--; while (b < HEEL_N && !has[b]) b++;
    if (a >= 0 && b < HEEL_N) f[i] = f[a] + (f[b] - f[a]) * (i - a) / (double)(b - a);
    else f[i] = a >= 0 ? f[a] : (b < HEEL_N ? f[b] : 1.0);
  }
  return nb;
}

// ---------- Mål ur polaren ----------
inline bool targets(const Analysis &A, double tws, double &upTwa, double &upStw, double &dnTwa, double &dnStw) {
  double bu = -1, bd = -1; upTwa = upStw = dnTwa = dnStw = NAN;
  for (int a = 30; a <= 90; a += 2) { double v = A.polar.at(tws, a); if (!isnan(v) && v * cos(d2r(a)) > bu) { bu = v * cos(d2r(a)); upTwa = a; upStw = v; } }
  for (int a = 100; a <= 180; a += 2) { double v = A.polar.at(tws, a); if (!isnan(v) && -v * cos(d2r(a)) > bd) { bd = -v * cos(d2r(a)); dnTwa = a; dnStw = v; } }
  return bu > 0 || bd > 0;
}

// ---------- JSON ----------
inline void putVal(JsonObject o, const char *k, const Val &v, uint32_t now, int dec = 1) {
  JsonObject j = o[k].to<JsonObject>();
  double p = pow(10, dec);
  if (!isnan(v.raw)) j["r"] = round(v.raw * p) / p;
  if (!isnan(v.cal)) j["c"] = round(v.cal * p) / p;
  j["s"] = v.src; j["a"] = v.t ? (long)(now - v.t) : -1L;
}
inline double rnd(double v, int d) { double p = pow(10, d); return round(v * p) / p; }

inline void buildLive(JsonObject o, const Cal &c, const Live &L, const Analysis &A, uint32_t now) {
  putVal(o, "awa", L.awa, now, 1); putVal(o, "aws", L.aws, now, 1); putVal(o, "stw", L.stw, now, 2);
  putVal(o, "hdg", L.hdg, now, 1); putVal(o, "dep", L.depth, now, 1); putVal(o, "tmp", L.temp, now, 1); putVal(o, "heel", L.heel, now, 1);
  putVal(o, "sog", L.sog, now, 2); putVal(o, "cog", L.cog, now, 1);
  double var = variation(c, L, now); if (!isnan(var)) o["var"] = rnd(var, 1);
  if (A.twOk) {
    JsonObject t = o["tw"].to<JsonObject>();
    t["sr"] = rnd(A.twsRaw, 1); t["ar"] = rnd(A.twaRaw, 0); t["s"] = rnd(A.tws, 1); t["a"] = rnd(A.twa, 0);
    if (!isnan(A.twd)) t["d"] = rnd(A.twd, 0);
    if (!isnan(A.twdRaw)) t["dr"] = rnd(A.twdRaw, 0);
    if (c.leeOn) t["lee"] = rnd(A.lee, 1);
    if (A.held) { t["held"] = true; t["hD"] = rnd(A.hTwd(), 0); t["hS"] = rnd(A.hTws, 1); }
    t["vmg"] = rnd(A.vmg, 2); t["sS"] = rnd(A.twsS, 1); t["aS"] = rnd(A.twaS(), 0); if (A.twdInit) t["dS"] = rnd(A.twdS(), 0); t["stwS"] = rnd(A.stwS, 2); t["vmgS"] = rnd(A.vmgS, 2);
    double tgt = A.polar.at(A.twsS, A.twaS());
    if (!isnan(tgt) && tgt > 0.3) { t["pol"] = rnd(tgt, 2); t["perf"] = rnd(100 * A.stwS / tgt, 0); }
    double ua, us, da, ds;
    if (targets(A, A.twsS, ua, us, da, ds)) {
      if (!isnan(ua)) { t["upA"] = ua; t["upS"] = rnd(us, 2); }
      if (!isnan(da)) { t["dnA"] = da; t["dnS"] = rnd(ds, 2); }
    }
    if (!isnan(A.shift)) { t["shift"] = rnd(A.shift, 0); t["lift"] = rnd(A.lift, 0); }
  }
  if (L.rTws.fresh(now)) {
    JsonObject r = o["rsw"].to<JsonObject>();
    r["s"] = rnd(L.rTws.cal, 1); r["src"] = L.rTws.src;
    if (L.rTwa.fresh(now)) r["a"] = rnd(wrap180(L.rTwa.cal), 0);
    if (L.rTwd.fresh(now)) r["d"] = rnd(L.rTwd.cal, 0);
  }
  o["sendTrue"] = c.sendTrue; o["enWind"] = c.enWind;
  { JsonObject fe = o["feat"].to<JsonObject>(); fe["lee"] = c.leeOn; fe["hold"] = c.holdOn; fe["strip"] = c.stripOn; fe["polT"] = c.polTackOn; fe["leeShow"] = c.leeShow; }
  o["awsF"] = rnd(awsFactorAt(c, fabs(L.awa.cal), A.twOk ? A.twsS : NAN), 3);
  if (c.twsBands) { o["bands"] = true; if (A.twOk) o["band"] = bandOf(c, A.twsS); }
  if (L.heel.fresh(now)) o["heelF"] = rnd(c.heelOn ? heelAt(c, L.heel.cal) : 1.0, 3);
  JsonObject al = o["alarm"].to<JsonObject>();
  if (c.alarmDepth > 0) { al["dep"] = c.alarmDepth; if (L.depth.fresh(now, 5000) && L.depth.cal < c.alarmDepth) al["depOn"] = true; }
  if (c.alarmTws > 0) { al["tws"] = c.alarmTws; if (A.twOk && A.twsS > c.alarmTws) al["twsOn"] = true; }
  if (A.pend) o["man"] = (now - A.pendT) / 1000;
  o["swing"] = A.swingOn;
  o["tx"] = L.tx; o["pass"] = L.pass;
  if (L.posT && now - L.posT < 5000 && !isnan(L.lat)) {
    double la, lo; bool bow = bowPos(c, L, now, la, lo);
    JsonArray p = o["pos"].to<JsonArray>(); p.add(round(la * 1e6) / 1e6); p.add(round(lo * 1e6) / 1e6);
    if (bow) { JsonArray a = o["posAnt"].to<JsonArray>(); a.add(round(L.lat * 1e6) / 1e6); a.add(round(L.lon * 1e6) / 1e6); }
    o["posRef"] = bow ? "bow" : "ant";
  }
}

// Kryss/slör/läns, förslag på AWS-faktor och TWA-korrektion för en uppsättning statistik
inline void windStatJson(JsonObject o, const Cal &c, const WindStat &W) {
  JsonArray bs = o["bins"].to<JsonArray>();
  for (auto &b : W.bins) { JsonObject j = bs.add<JsonObject>(); j["n"] = b.n; if (b.n) { j["r"] = rnd(b.twsRaw / b.n, 1); j["c"] = rnd(b.twsCal / b.n, 1); j["awa"] = rnd(b.awa / b.n, 0); } }
  double at = NAN, f = suggestAws(W, at); if (!isnan(f)) { o["awsSug"] = rnd(f, 3); o["awsAt"] = rnd(at, 0); }
  JsonObject tw = o["twa"].to<JsonObject>();
  tw["nP"] = W.twdTack[0].n; tw["nS"] = W.twdTack[1].n;
  if (W.twdTack[0].n) tw["dP"] = rnd(W.twdTack[0].mean(), 0);
  if (W.twdTack[1].n) tw["dS"] = rnd(W.twdTack[1].mean(), 0);
  double err, jump, dA = suggestTwa(W, err, jump);
  if (!isnan(dA)) { tw["jump"] = rnd(jump, 1); tw["err"] = rnd(err, 1); tw["sug"] = rnd(dA, 1); }
  double lx; double lk = suggestLee(c, W, lx); if (!isnan(lk)) { tw["leeK"] = rnd(lk, 1); tw["leeDeg"] = rnd(lk * lx, 1); }
  tw["leeOn"] = c.leeOn; tw["leeCur"] = rnd(c.leeK, 1);
}

inline void buildStats(JsonObject o, const Cal &c, const Analysis &A, uint32_t now) {
  windStatJson(o, c, A.all);
  if (c.twistOn) {
    const TwistStat &W = A.twist; JsonObject w = o["twist"].to<JsonObject>();
    w["kP"] = rnd(c.twistK[0], 1); w["kS"] = rnd(c.twistK[1], 1); w["nP"] = W.n[0]; w["nS"] = W.n[1];
    double k[2], ref; int use;
    if (suggestTwist(c, A, k, use, ref)) {
      w["sP"] = rnd(k[0], 1); w["sS"] = rnd(k[1], 1); w["use"] = use; w["twd"] = rnd(ref, 0);
      double sd = twistNoise(W, 0); if (!isnan(sd)) w["osc"] = rnd(sd, 1);
    }
    if (W.refRun) { w["left"] = (int)TwistStat::REF_S - (int)W.refAcc.n; }
    w["refN"] = W.refN;
    if (W.refN) { int i = W.refN - 1; w["ref"] = rnd(wrap360(W.base + W.refD[i]), 0); w["refAge"] = (int)((W.sec(now) - W.refT[i]) / 60); }
    if (W.refN == 2) w["drift"] = rnd(wrap180(W.refD[1] - W.refD[0]), 1);
    w["cause"] = twistCause(A);
  }
  // Avancerat läge: samma sak per vindstyrka
  if (c.twsBands) {
    JsonArray ba = o["bands"].to<JsonArray>();
    for (int b = 0; b < NB; b++) { JsonObject j = ba.add<JsonObject>(); j["tws"] = c.bandTws[b]; windStatJson(j, c, A.band[b]); }
  }
  // Krängning
  JsonArray hb = o["heel"].to<JsonArray>();
  double hf[HEEL_N]; bool has[HEEL_N]; int nb = suggestHeel(A, hf, has);
  for (int i = 0; i < HEEL_N; i++) {
    JsonObject j = hb.add<JsonObject>(); j["h"] = -30 + i * 5; j["n"] = A.hN[i];
    if (A.hN[i]) j["q"] = rnd(A.hSog[i] / A.hStw[i], 3);
    if (nb) j["sug"] = rnd(hf[i], 3);
    j["cur"] = rnd(c.heel[i], 3);
  }
  o["heelOn"] = c.heelOn;
  // Kompassvarv
  JsonArray sw = o["swing"].to<JsonArray>();
  for (int i = 0; i < 8; i++) { JsonObject j = sw.add<JsonObject>(); j["n"] = A.swing[i].n; if (A.swing[i].n) j["d"] = rnd(wrap180(A.swing[i].mean()), 1); j["cur"] = rnd(c.dev[i], 1); }
  o["swingOn"] = A.swingOn; if (A.swingOn) o["swingLeft"] = (A.swingUntil - now) / 1000;
  // Manövrar
  JsonArray mv = o["man"].to<JsonArray>();
  for (int i = 0; i < A.manN; i++) {
    const Maneuver &m = A.man[i]; JsonObject j = mv.add<JsonObject>();
    j["ago"] = (now - m.t) / 1000; j["g"] = m.gybe; j["ang"] = rnd(m.angle, 0); j["b"] = rnd(m.stwBefore, 1);
    j["min"] = rnd(m.stwMin, 1); j["rec"] = rnd(m.recover, 0); j["loss"] = rnd(m.lossM, 0);
  }
  // Skift
  JsonArray th = o["twdHist"].to<JsonArray>();
  for (int k = A.twdN - 1; k >= 0; k--) th.add(rnd(A.twdHist[(A.twdI - 1 - k + 900) % 90], 0));
  // Session
  JsonObject se = o["sess"].to<JsonObject>();
  se["min"] = (now - A.sessStart) / 60000; se["sail"] = A.sailSec / 60; se["dW"] = rnd(A.distW, 2); se["dG"] = rnd(A.distG, 2);
  se["maxStw"] = rnd(A.maxStw, 1); se["maxSog"] = rnd(A.maxSog, 1); se["maxTws"] = rnd(A.maxTws, 1); se["tacks"] = A.tacks; se["gybes"] = A.gybes;
  // RSW-test
  JsonObject rw = o["rsw"].to<JsonObject>();
  JsonArray rb = rw["bins"].to<JsonArray>();
  for (int i = 0; i < 3; i++) { JsonObject j = rb.add<JsonObject>(); j["n"] = A.rN[i]; if (A.rN[i]) j["s"] = rnd(A.rTws[i] / A.rN[i], 1); }
  if (A.rN[0] >= 60 && A.rN[2] >= 60) rw["tdPct"] = rnd(100 * ((A.rTws[0] / A.rN[0]) / (A.rTws[2] / A.rN[2]) - 1), 1);
  if (A.rTwdTack[0].n >= 60 && A.rTwdTack[1].n >= 60) rw["jump"] = rnd(wrap180(A.rTwdTack[0].mean() - A.rTwdTack[1].mean()), 1);
  rw["nP"] = A.rTwdTack[0].n; rw["nS"] = A.rTwdTack[1].n;
  if (A.dN >= 30) { rw["dTws"] = rnd(A.dTws / A.dN, 2); rw["dTwa"] = rnd(A.dTwa / A.dN, 1); rw["dN"] = A.dN; }
  const Bin *ab = A.all.bins;
  if (ab[0].n >= 60 && ab[2].n >= 60) o["calPct"] = rnd(100 * ((ab[0].twsCal / ab[0].n) / (ab[2].twsCal / ab[2].n) - 1), 1);
  o["polarCells"] = A.polarCells; o["logN"] = A.logN; o["logCap"] = A.logCap;
}

inline void buildPolar(JsonObject o, const Analysis &A) {
  JsonArray t = o["tws"].to<JsonArray>(); for (int i = 0; i < PT; i++) t.add(4 + 2 * i);
  JsonArray a = o["twa"].to<JsonArray>(); for (int j = 0; j < PA; j++) a.add(30 + 10 * j);
  JsonArray v = o["v"].to<JsonArray>();
  for (int i = 0; i < PT; i++) { JsonArray r = v.add<JsonArray>(); for (int j = 0; j < PA; j++) r.add(A.polar.v[i][j] / 100.0); }
  const char *K[2] = {"vb", "vs"};
  for (int t = 0; t < 2; t++) { JsonArray w = o[K[t]].to<JsonArray>(); for (int i = 0; i < PT; i++) { JsonArray r = w.add<JsonArray>(); for (int j = 0; j < PA; j++) r.add(A.polT[t].v[i][j] / 100.0); } }
  // Bogarna mot varandra: celler där båda har fart. Kryss = TWA ≤ 60, läns = TWA ≥ 140. + = styrbord snabbare.
  JsonObject d = o["tack"].to<JsonObject>();
  const char *N[2] = {"up", "dn"};
  for (int g = 0; g < 2; g++) {
    double s = 0; int n = 0;
    for (int i = 0; i < PT; i++) for (int j = 0; j < PA; j++) {
      int twa = 30 + 10 * j; if (g == 0 ? twa > 60 : twa < 140) continue;
      uint16_t b = A.polT[0].v[i][j], st = A.polT[1].v[i][j]; if (b && st) { s += (st - b) / 100.0; n++; }
    }
    JsonObject x = d[N[g]].to<JsonObject>(); x["n"] = n; if (n) x["d"] = rnd(s / n, 2);
  }
}

// ---------- Tillämpa förslag ----------
// band = -1: de vanliga tabellerna. 0..2: en vindstyrka i det avancerade läget.
// Efteråt nollställs statistiken som mättes med de gamla värdena.
inline bool applyAws(Cal &c, Analysis &A, int band = -1) {
  bool B = band >= 0 && band < NB;
  double at, f = suggestAws(B ? A.band[band] : A.all, at); if (isnan(f)) return false;
  float *t = B ? c.awsB[band] : c.aws;
  // Förslaget är den totala faktorn vid kryssvinkeln. Sätt 30/45 och en mellanväg vid 60.
  t[0] = t[1] = (float)clampd(f, 0.6, 1.4);
  t[2] = (float)clampd((f + t[3]) / 2, 0.6, 1.4);
  A.all.resetBins();
  if (B) A.band[band].resetBins(); else for (auto &w : A.band) w.resetBins();
  A.twist.resetLegs();
  return true;
}
inline bool applyTwa(Cal &c, Analysis &A, int band = -1) {
  bool B = band >= 0 && band < NB;
  double err, jump, d = suggestTwa(B ? A.band[band] : A.all, err, jump); if (isnan(d)) return false;
  float *t = B ? c.awaCorrB[band] : c.awaCorr;
  t[0] = (float)clampd(t[0] + d, -15, 15);
  t[1] = (float)clampd(t[1] + d, -15, 15);
  t[2] = (float)clampd(t[2] + d / 2, -15, 15);
  A.all.resetTack();
  if (B) A.band[band].resetTack(); else for (auto &w : A.band) w.resetTack();
  A.twist.resetLegs();
  return true;
}
inline bool applyTwist(Cal &c, Analysis &A) {
  double k[2], ref; int use; if (!c.twistOn || !suggestTwist(c, A, k, use, ref)) return false;
  for (int i = 0; i < 2; i++) c.twistK[i] = (float)clampd(k[i], -10, 10);
  A.all.resetTack(); for (auto &w : A.band) w.resetTack();
  A.twist.resetLegs();
  return true;
}
inline bool applyLee(Cal &c, Analysis &A, int band = -1) {
  bool B = band >= 0 && band < NB; double x;
  double k = suggestLee(c, B ? A.band[band] : A.all, x); if (isnan(k)) return false;
  c.leeK = (float)k; c.leeOn = true;
  A.all.resetTack(); for (auto &w : A.band) w.resetTack();
  A.twist.resetLegs();
  return true;
}
inline bool applyHeel(Cal &c, Analysis &A) {
  double f[HEEL_N]; bool has[HEEL_N]; if (!suggestHeel(A, f, has)) return false;
  for (int i = 0; i < HEEL_N; i++) c.heel[i] = (float)clampd(f[i], 0.7, 1.3);
  c.heelOn = true; A.resetHeel();
  return true;
}
inline int applySwing(Cal &c, Analysis &A) {
  int n = 0;
  for (int i = 0; i < 8; i++) if (A.swing[i].n >= 10) { c.dev[i] = (float)clampd(wrap180(A.swing[i].mean() - c.hdgOffset), -45, 45); n++; }
  if (n) { for (auto &s : A.swing) s.reset(); A.swingOn = false; }
  return n;
}


// ---------- Start: linjen, avstånd och tid till linjen, bias ----------
// Linjen går mellan båtänden (kommittébåten, oftast styrbord) och pinnen. Banans sida är den som vetter mot vinden.
struct StartLine { double bLa = NAN, bLo = NAN, pLa = NAN, pLo = NAN; bool ok() const { return !isnan(bLa) && !isnan(pLa); } };
struct StartRes {
  bool ok = false, over = false, outside = false;  // over: på fel sida (över linjen), outside: utanför linjens ändar
  double len = NAN;      // linjens längd, m
  double dtl = NAN;      // avstånd till linjen, m (vinkelrätt; utanför ändarna till närmaste ände). Negativt = över linjen
  double bias = NAN;     // linjens snedhet mot vinden, grader (0 = rak)
  double biasM = NAN;    // hur många meter längre upp i vind den gynnade änden ligger
  int fav = 0;           // gynnad ände: +1 pin, -1 båten, 0 rak (under 2 m)
  double ttl = NAN;      // tid till linjen, s (med startpolarens fart och accelerationen)
  double v = NAN;        // farten som tiden räknas med, kn
  bool closeHauled = false;  // tiden räknad på kryss mot linjen (båten styr inte mot linjen nu)
};
inline void localXY(double la0, double lo0, double la, double lo, double &x, double &y) {
  y = (la - la0) * 111320.0; x = (lo - lo0) * 111320.0 * cos(d2r(la0));
}
// twd: sann vindriktning (varifrån), hdg: kurs (rättvisande, NAN om okänd), stw: fart nu (kn),
// vAt(twa): startpolarens fart vid en TWA, upTwa: bästa kryssvinkel, accel: acceleration (kn/s)
template <class F>
inline StartRes startCalc(const StartLine &L, double la, double lo, double twd, double hdg, double stw, F vAt, double upTwa, double accel) {
  StartRes r;
  if (!L.ok() || isnan(la) || isnan(twd)) return r;
  double px, py, qx, qy; localXY(L.bLa, L.bLo, L.pLa, L.pLo, px, py); localXY(L.bLa, L.bLo, la, lo, qx, qy);
  double len = sqrt(px * px + py * py); if (len < 5) return r;
  r.ok = true; r.len = len;
  double ux = px / len, uy = py / len;
  double wx = sin(d2r(twd)), wy = cos(d2r(twd));          // mot vinden
  double nx = -uy, ny = ux; if (nx * wx + ny * wy < 0) { nx = -nx; ny = -ny; }   // normalen pekar mot banans sida
  double s = qx * nx + qy * ny;                            // + = över linjen
  double t = (qx * ux + qy * uy) / len;
  r.over = s > 0;
  r.outside = t < 0 || t > 1;
  double d = r.outside ? (t < 0 ? sqrt(qx * qx + qy * qy) : sqrt((qx - px) * (qx - px) + (qy - py) * (qy - py))) : fabs(s);
  r.dtl = r.over ? -d : d;
  double up = px * wx + py * wy;                           // pinnens läge mot vinden jämfört med båtänden
  r.biasM = fabs(up); r.bias = r2d(asin(clampd(fabs(up) / len, 0, 1)));
  r.fav = r.biasM < 2 ? 0 : (up > 0 ? 1 : -1);
  if (r.over) { r.ttl = 0; return r; }
  // Kurs mot linjen: nuvarande kurs om den pekar mot linjen, annars kryss på den bog som kommer närmast rakt mot linjen
  double nBrg = r2d(atan2(nx, ny)), a, twa;
  if (!isnan(hdg) && cos(d2r(hdg - nBrg)) > 0.25) { a = wrap180(hdg - nBrg); twa = wrap180(hdg - twd); }
  else {
    double a1 = wrap180(twd + upTwa - nBrg), a2 = wrap180(twd - upTwa - nBrg);
    a = fabs(a1) < fabs(a2) ? a1 : a2; twa = upTwa; r.closeHauled = true;
  }
  double ca = cos(d2r(a)); if (ca < 0.2) ca = 0.2;
  double v = vAt(fabs(twa)); if (isnan(v) || v < 0.5) v = 0.5;
  r.v = v;
  double along = d / ca, t0 = along / (v * 0.514444);
  double s0 = isnan(stw) ? 0 : clampd(stw, 0, v);
  if (accel > 0.01 && s0 < v) { double ta = (v - s0) / accel; t0 += ta * (v - s0) / (2 * v); }   // tid som går förlorad medan båten accelererar
  if (r.closeHauled && !isnan(hdg)) t0 += 6;   // båten måste vända upp mot linjen först
  r.ttl = t0;
  return r;
}

} // namespace core
