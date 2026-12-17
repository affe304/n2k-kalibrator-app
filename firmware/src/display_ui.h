// display_ui.h – skärmsidorna för skärmkortet (Freenove FNK0104S, 480x320 liggande).
// Ritar i en sprite ur ett ögonblicksfoto (Data). Ingen kalibratorkod här, så sidorna kan ritas på datorn
// och granskas som bilder (firmware/tools/skarm_preview).
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace DUI {
using Spr = lgfx::LGFX_Sprite;
static const int W = 480, H = 320, TOP = 30, NPAGE = 5;
enum { P_WIND, P_PERF, P_RACE, P_MAP, P_STATUS };

struct AisDot { float la, lo, cog, sog; char name[13]; uint8_t kind; };   // kind 0 annan, 1 följd, 2 spöke
struct Data {
  uint32_t now = 0;
  float awa = NAN, aws = NAN, twa = NAN, tws = NAN, twd = NAN, stw = NAN, sog = NAN, cog = NAN, hdg = NAN;
  float depth = NAN, heel = NAN, vmg = NAN, temp = NAN;
  float tgt = NAN, upA = NAN, upS = NAN, dnA = NAN, dnS = NAN; uint8_t tgtSrc = 0;   // 1 målpolar, 2 egen polar
  float shift = NAN, lift = NAN, twdHist[90]; int twdN = 0;
  bool ghostOn = false, ghostScan = false; float ghostD = NAN; int ghostAhead = 0; char ghostName[24] = "";
  float folPct = NAN; char folName[21] = "";
  bool busOk = false; uint32_t rx = 0, tx = 0; float rxRate = 0; uint8_t addr = 0; bool listen = false, oneBus = false, split = false;
  bool simOn = false; uint8_t simMode = 0; float simK = 1; int simLeft = -1; bool replayOn = false;
  bool sta = false; char ssid[33] = "", ip[16] = "", apIp[16] = ""; int apN = 0, rssi = 0;
  bool sd = false, sdRec = false; char fw[12] = "", hw[10] = ""; uint32_t up = 0, heap = 0, psram = 0;
  float maxStw = 0; int tacks = 0, gybes = 0; float distNm = 0; uint32_t sailSec = 0;
  int trkN = 0; float trkLa[240], trkLo[240];
  float lat = NAN, lon = NAN;
  int aisN = 0; AisDot ais[16];
  uint8_t bright = 200;
};

// ---------- Färger ----------
static bool night = false;   // nattläge: allt i rött och mörkare
static uint16_t rgb(uint32_t c) {
  uint8_t r = c >> 16, g = c >> 8, b = c;
  if (night) { int l = (r * 3 + g * 6 + b) / 10; r = (uint8_t)(l < 60 ? l * 2 / 3 : l); g = 0; b = 0; }   // mörkt rött, bevarar mörkerseendet
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
static const uint32_t BG = 0x07101B, PANEL = 0x10202F, PANEL2 = 0x18304A, LINE = 0x2A4560, TXT = 0xFFFFFF, DIM = 0x86A0BC,
                      ACC = 0x35C8EE, PORT = 0xF0464E, STB = 0x2FD36F, WARN = 0xFFC233, GHOST = 0xB98BFF, ORANGE = 0xFF8A3D;
static inline float d2r(float d) { return d * (float)M_PI / 180.0f; }
static inline float w180(float d) { d = fmodf(d + 180.0f, 360.0f); if (d < 0) d += 360.0f; return d - 180.0f; }
static inline float w360(float d) { d = fmodf(d, 360.0f); if (d < 0) d += 360.0f; return d; }
// punkt på cirkel: vinkel 0 = upp (fören), medurs
static inline void polar(int cx, int cy, float r, float a, int &x, int &y) { x = cx + (int)lroundf(r * sinf(d2r(a))); y = cy - (int)lroundf(r * cosf(d2r(a))); }
static void fmt(char *b, size_t n, float v, int dec) { if (isnan(v)) snprintf(b, n, "--"); else snprintf(b, n, "%.*f", dec, v); }

// ---------- Text med å, ä, ö och ° (fonterna har bara ASCII: prickar och ringar ritas själva) ----------
enum { AL = 0, AC = 1, AR = 2 };
static int sweW(Spr &g, const char *s) {
  int w = 0; char b[2] = {0, 0};
  for (const uint8_t *p = (const uint8_t *)s; *p; p++) {
    char c = *p;
    if (*p == 0xC3 && p[1]) { p++; uint8_t x = *p; c = (x == 0xA5 || x == 0xA4) ? 'a' : x == 0xB6 ? 'o' : (x == 0x85 || x == 0x84) ? 'A' : x == 0x96 ? 'O' : x == 0xA9 ? 'e' : '?'; }
    else if (*p == 0xC2 && p[1] == 0xB0) { p++; w += (int)(g.fontHeight() * 0.34f); continue; }
    else if (*p == 0xC2 && p[1] == 0xB7) { p++; w += g.textWidth(" ") * 2; continue; }
    else if (*p == 0xE2 && p[1] == 0x80 && p[2]) { p += 2; c = (*p == 0x93 || *p == 0x94) ? '-' : *p == 0xA6 ? '.' : ' '; if (*p == 0xA6) { w += 3 * g.textWidth("."); continue; } }
    else if (*p >= 0x80) continue;
    b[0] = c; w += g.textWidth(b);
  }
  return w;
}
static void swe(Spr &g, const char *s, int x, int y, uint8_t al, uint32_t col) {
  uint16_t c16 = rgb(col);
  g.setTextColor(c16); g.setTextDatum(lgfx::baseline_left);
  if (al != AL) { int w = sweW(g, s); x -= al == AC ? w / 2 : w; }
  float fh = g.fontHeight(); int cap = (int)(fh * 0.60f), xh = (int)(fh * 0.45f);
  int dr = fh > 40 ? 3 : fh > 24 ? 2 : 1;
  char b[2] = {0, 0};
  for (const uint8_t *p = (const uint8_t *)s; *p; p++) {
    uint8_t acc = 0; char c = *p;   // acc: 1 ring, 2 prickar, 3 accent
    bool up = false;
    if (*p == 0xC3 && p[1]) {
      p++; uint8_t q = *p;
      if (q == 0xA5) { c = 'a'; acc = 1; } else if (q == 0xA4) { c = 'a'; acc = 2; } else if (q == 0xB6) { c = 'o'; acc = 2; }
      else if (q == 0x85) { c = 'A'; acc = 1; up = true; } else if (q == 0x84) { c = 'A'; acc = 2; up = true; } else if (q == 0x96) { c = 'O'; acc = 2; up = true; }
      else if (q == 0xA9) { c = 'e'; acc = 3; } else c = '?';
    } else if (*p == 0xC2 && p[1] == 0xB0) {   // gradtecken
      p++; int r = dr + 1 + (fh > 30 ? 1 : 0), cx = x + r + 1, cy = y - cap + r;
      g.drawCircle(cx, cy, r, c16); if (r > 3) g.drawCircle(cx, cy, r - 1, c16);
      x += (int)(fh * 0.34f); continue;
    } else if (*p == 0xC2 && p[1] == 0xB7) {   // mittpunkt
      p++; int sp = g.textWidth(" "); g.fillCircle(x + sp, y - xh / 2, dr, c16); x += sp * 2; continue;
    } else if (*p == 0xE2 && p[1] == 0x80 && p[2]) {
      p += 2; if (*p == 0xA6) { b[0] = '.'; for (int i = 0; i < 3; i++) { g.drawString(b, x, y); x += g.textWidth(b); } continue; }
      c = (*p == 0x93 || *p == 0x94) ? '-' : ' ';
    } else if (*p >= 0x80) continue;
    b[0] = c; g.drawString(b, x, y);
    int w = g.textWidth(b), cx = x + w / 2, top = y - (up ? cap : xh);
    if (acc == 1) { int r = dr + 1; int cy = top - r - (up ? 2 : 2); g.drawCircle(cx, cy, r, c16); if (r > 2) g.drawCircle(cx, cy, r - 1, c16); }
    else if (acc == 2) { int cy = top - dr - 2, dx = (int)(w * 0.2f) + 1; g.fillCircle(cx - dx, cy, dr, c16); g.fillCircle(cx + dx, cy, dr, c16); }
    else if (acc == 3) { g.drawLine(cx - 1, top - 2, cx + 2, top - 5, c16); }
    x += w;
  }
}
static void font(Spr &g, int sz) {   // 9, 12, 18, 24 = FreeSansBold, -9 = FreeSans 9
  switch (sz) {
    case -9: g.setFont(&fonts::FreeSans9pt7b); break;
    case 9: g.setFont(&fonts::FreeSansBold9pt7b); break;
    case 12: g.setFont(&fonts::FreeSansBold12pt7b); break;
    case 18: g.setFont(&fonts::FreeSansBold18pt7b); break;
    default: g.setFont(&fonts::FreeSansBold24pt7b); break;
  }
}
// stora siffror: Font7 (sjusegment, 48 px) eller Font8 (75 px)
static void num(Spr &g, const char *s, int x, int y, uint8_t datum, uint32_t col, bool huge = false) {
  g.setFont(huge ? &fonts::Font8 : &fonts::Font7); g.setTextColor(rgb(col)); g.setTextDatum(datum); g.drawString(s, x, y);
}

// ---------- Firanden ----------
struct Conf { float x, y, vx, vy; uint16_t c; uint8_t s; };
static Conf conf[70]; static int confN = 0; static uint32_t celebUntil = 0, toastUntil = 0;
static char celebT[24] = "", celebS[32] = "", toastT[32] = "";
static uint32_t rnd32 = 2463534242u;
static uint32_t xr() { rnd32 ^= rnd32 << 13; rnd32 ^= rnd32 >> 17; rnd32 ^= rnd32 << 5; return rnd32; }
static void celebrate(uint32_t now, const char *t, const char *s) {
  strncpy(celebT, t, sizeof(celebT) - 1); strncpy(celebS, s, sizeof(celebS) - 1); celebUntil = now + 4500;
  static const uint32_t cols[] = {0xFFC233, 0x35C8EE, 0xF0464E, 0x2FD36F, 0xB98BFF, 0xFFFFFF, 0xFF8A3D};
  confN = 70;
  for (int i = 0; i < confN; i++) {
    float a = (xr() % 360) * (float)M_PI / 180, v = 3 + (xr() % 70) / 10.0f;
    conf[i] = {W / 2.0f, H / 2.0f - 10, cosf(a) * v * 1.4f, sinf(a) * v - 4, rgb(cols[i % 7]), (uint8_t)(3 + xr() % 4)};
  }
}
static void toast(uint32_t now, const char *t) { strncpy(toastT, t, sizeof(toastT) - 1); toastUntil = now + 2500; }
static void drawOverlays(Spr &g, uint32_t now) {
  if (toastUntil && (int32_t)(toastUntil - now) > 0) {
    font(g, 12); int w = sweW(g, toastT) + 30;
    g.fillSmoothRoundRect(W / 2 - w / 2, TOP + 6, w, 36, 18, rgb(ACC)); swe(g, toastT, W / 2, TOP + 32, AC, BG);
  }
  if (!celebUntil || (int32_t)(celebUntil - now) <= 0) { confN = 0; return; }
  for (int i = 0; i < confN; i++) {
    Conf &c = conf[i]; c.x += c.vx; c.y += c.vy; c.vy += 0.35f; c.vx *= 0.985f;
    if (c.y < H + 10) g.fillRect((int)c.x, (int)c.y, c.s, c.s + 2, c.c);
  }
  font(g, 24); int w = sweW(g, celebT) + 40; if (w < 300) w = 300;
  g.fillSmoothRoundRect(W / 2 - w / 2, 112, w, 96, 16, rgb(0x000000)); g.drawRoundRect(W / 2 - w / 2, 112, w, 96, 16, rgb(WARN));
  swe(g, celebT, W / 2, 156, AC, WARN); font(g, 12); swe(g, celebS, W / 2, 192, AC, TXT);
}

// ---------- Gemensamt ----------
static void tile(Spr &g, int x, int y, int w, int h) { g.fillSmoothRoundRect(x, y, w, h, 8, rgb(PANEL)); }
static void topBar(Spr &g, const Data &d, int page) {
  static const char *T[NPAGE] = {"VIND", "PRESTANDA", "RACE", "SPÅR", "STATUS"};
  g.fillRect(0, 0, W, TOP, rgb(PANEL));
  font(g, 12); swe(g, T[page], 10, 23, AL, TXT);
  int dx0 = 10 + sweW(g, T[page]) + 16;
  for (int i = 0; i < NPAGE; i++) { int x = dx0 + i * 12; if (i == page) g.fillCircle(x, 15, 4, rgb(ACC)); else g.drawCircle(x, 15, 3, rgb(DIM)); }
  int x = W - 8; font(g, 9);
  // bussen
  g.fillCircle(x - 6, 15, 6, rgb(d.busOk ? STB : PORT)); x -= 16; swe(g, "N2K", x, 21, AR, d.busOk ? TXT : PORT); x -= sweW(g, "N2K") + 10;
  // WiFi: staplar efter signal på båtens nät, annars antal anslutna till eget nät
  if (d.sta) {
    int bars = d.rssi > -55 ? 4 : d.rssi > -65 ? 3 : d.rssi > -75 ? 2 : 1;
    for (int i = 0; i < 4; i++) { int h = 4 + i * 4; g.fillRect(x - 22 + i * 6, 22 - h, 4, h, rgb(i < bars ? TXT : LINE)); }
    x -= 30;
  } else { char b[12]; snprintf(b, sizeof(b), "AP %d", d.apN); swe(g, b, x, 21, AR, DIM); x -= sweW(g, b) + 10; }
  if (d.sdRec) { g.fillCircle(x - 5, 15, 5, rgb(PORT)); x -= 14; swe(g, "REC", x, 21, AR, PORT); x -= sweW(g, "REC") + 10; }
  if (d.simOn || d.replayOn) {
    char b[16]; if (d.simOn) snprintf(b, sizeof(b), d.simK > 1.5f ? "SIM %.0fx" : "SIM", d.simK); else snprintf(b, sizeof(b), "UPPSPELNING");
    int w = sweW(g, b) + 14; g.fillSmoothRoundRect(x - w, 5, w, 21, 10, rgb(ORANGE)); swe(g, b, x - w / 2, 21, AC, BG);
  }
}
static void label(Spr &g, const char *s, int x, int y, uint32_t col = DIM) { font(g, -9); swe(g, s, x, y, AL, col); }
static void bigVal(Spr &g, int x, int y, int w, int h, const char *lab, const char *val, const char *unit, uint32_t col = TXT) {
  tile(g, x, y, w, h); label(g, lab, x + 10, y + 17);
  font(g, 18); swe(g, val, x + 10, y + h - 9, AL, col);
  int vw = sweW(g, val); font(g, -9); swe(g, unit, x + 16 + vw, y + h - 9, AL, DIM);
}

// ---------- Startbild: båt som gungar på vågor ----------
static void splash(Spr &g, uint32_t t, const char *fw) {
  float s = t / 1000.0f;
  for (int y = 0; y < H; y += 4) { float f = (float)y / H; uint32_t c = ((uint32_t)(7 + 20 * f) << 16) | ((uint32_t)(16 + 40 * f) << 8) | (uint32_t)(27 + 60 * f); g.fillRect(0, y, W, 4, rgb(c)); }
  g.fillCircle(400, 70, 26, rgb(0xFFE7A0)); g.fillCircle(412, 62, 24, rgb(0x0C1A2A));   // måne
  for (int i = 0; i < 30; i++) { uint32_t h = (uint32_t)(i * 2654435761u); g.drawPixel(h % W, (h >> 12) % 150, rgb((i + (int)(s * 4)) % 5 ? 0x8FA8C8 : 0xFFFFFF)); }
  int sea = 232;
  // båten: skrov och segel, gungar med vågen under
  float bx = 140 + 60 * sinf(s * 0.7f), by = sea - 6 + 6 * sinf(s * 2.1f + bx / 40), tilt = 6 * cosf(s * 2.1f + bx / 40);
  auto P = [&](float px, float py, int &ox, int &oy) { float a = d2r(tilt); ox = (int)(bx + px * cosf(a) - py * sinf(a)); oy = (int)(by + px * sinf(a) + py * cosf(a)); };
  int x0, y0, x1, y1, x2, y2, x3, y3;
  P(-52, -8, x0, y0); P(56, -8, x1, y1); P(40, 10, x2, y2); P(-40, 10, x3, y3);
  g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(0xE8EEF5)); g.fillTriangle(x0, y0, x2, y2, x3, y3, rgb(0xE8EEF5));
  P(0, -8, x0, y0); P(0, -118, x1, y1); g.drawWideLine(x0, y0, x1, y1, 1.5f, rgb(0xC0C8D0));
  P(4, -112, x0, y0); P(4, -14, x1, y1); P(50, -14, x2, y2); g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(0xFFFFFF));   // genua
  P(-4, -108, x0, y0); P(-4, -16, x1, y1); P(-44, -16, x2, y2); g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(0xD8E4F0));  // stor
  for (int L = 0; L < 3; L++) {
    uint32_t c = L == 0 ? 0x1C5D8C : L == 1 ? 0x164A73 : 0x0F3757; int base = sea + L * 26;
    for (int x = 0; x < W; x += 4) { int y = base + (int)(6 * sinf(x / 38.0f + s * (2.1f - L * 0.4f)) + 3 * sinf(x / 17.0f - s * 1.3f)); g.fillRect(x, y, 4, H - y, rgb(c)); }
  }
  font(g, 24); swe(g, "Spruce Hill", 470, 140, AR, TXT);
  font(g, 18); swe(g, "Calibrator", 470, 178, AR, ACC);
  font(g, -9); char b[40]; snprintf(b, sizeof(b), "VAGA · version %s", fw); swe(g, b, 470, 204, AR, DIM);
  int dots = (t / 300) % 4; char st[16] = "Startar"; for (int i = 0; i < dots; i++) strcat(st, ".");
  swe(g, st, 470, 312, AR, TXT);
}

// ---------- Sida 1: vindinstrument ----------
static float sAwa = NAN, sTwa = NAN;   // utjämnade visare
static void pageWind(Spr &g, const Data &d) {
  const int cx = 158, cy = 177, R = 138;
  g.fillSmoothCircle(cx, cy, R, rgb(PANEL));
  g.fillArc(cx, cy, R - 3, R - 17, -60 - 90, -20 - 90, rgb(PORT)); g.fillArc(cx, cy, R - 3, R - 17, 20 - 90, 60 - 90, rgb(STB));
  g.fillArc(cx, cy, R - 3, R - 9, 140 - 90, 220 - 90, rgb(LINE));
  for (int a = 0; a < 360; a += 10) {
    int x0, y0, x1, y1, len = a % 30 == 0 ? 16 : 8; polar(cx, cy, R - 2, a, x0, y0); polar(cx, cy, R - 2 - len, a, x1, y1);
    g.drawWideLine(x0, y0, x1, y1, a % 30 == 0 ? 1.4f : 0.7f, rgb(a % 30 == 0 ? TXT : DIM));
  }
  font(g, 9);
  for (int a = 30; a <= 150; a += 30) { int x, y; char b[4]; snprintf(b, sizeof(b), "%d", a); polar(cx, cy, R - 32, a, x, y); swe(g, b, x, y + 6, AC, DIM); polar(cx, cy, R - 32, -a, x, y); swe(g, b, x, y + 6, AC, DIM); }
  // båten (kontur)
  {
    const float pts[][2] = {{0, -64}, {14, -42}, {22, -10}, {20, 30}, {14, 52}, {-14, 52}, {-20, 30}, {-22, -10}, {-14, -42}};
    for (int i = 0; i < 9; i++) { const float *a = pts[i], *b = pts[(i + 1) % 9]; g.drawWideLine(cx + (int)a[0], cy + (int)a[1], cx + (int)b[0], cy + (int)b[1], 1.6f, rgb(LINE)); }
  }
  // utjämning så att visarna glider
  if (!isnan(d.awa)) sAwa = isnan(sAwa) ? d.awa : sAwa + w180(d.awa - sAwa) * 0.35f; else sAwa = NAN;
  if (!isnan(d.twa)) sTwa = isnan(sTwa) ? d.twa : sTwa + w180(d.twa - sTwa) * 0.25f; else sTwa = NAN;
  if (!isnan(sTwa)) {   // sann vind: triangel på ringen
    int x0, y0, x1, y1, x2, y2; polar(cx, cy, R - 30, sTwa, x0, y0); polar(cx, cy, R - 4, sTwa - 4.5f, x1, y1); polar(cx, cy, R - 4, sTwa + 4.5f, x2, y2);
    g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(ACC)); font(g, 9); int lx, ly; polar(cx, cy, R + 0, sTwa + 9, lx, ly);
  }
  if (!isnan(sAwa)) {   // skenbar vind: kraftig visare
    int x0, y0, x1, y1, x2, y2, x3, y3; float a = sAwa;
    polar(cx, cy, R - 6, a, x0, y0); polar(cx, cy, 70, a - 7, x1, y1); polar(cx, cy, 70, a + 7, x2, y2); polar(cx, cy, 60, a, x3, y3);
    uint32_t col = a < 0 ? PORT : STB;
    g.fillTriangle(x0, y0, x1, y1, x3, y3, rgb(WARN)); g.fillTriangle(x0, y0, x2, y2, x3, y3, rgb(WARN));
    g.drawWideLine(x3, y3, x0, y0, 1.0f, rgb(col));
  }
  // mitten: AWA i siffror, färg efter bog
  font(g, 9); swe(g, "AWA", cx, cy - 26, AC, DIM);
  char b[16];
  if (!isnan(d.awa)) { snprintf(b, sizeof(b), "%.0f", fabsf(d.awa)); num(g, b, cx, cy + 6, lgfx::middle_center, d.awa < 0 ? PORT : STB); }
  else num(g, "--", cx, cy + 6, lgfx::middle_center, DIM);
  font(g, 9); swe(g, isnan(d.awa) ? "" : d.awa < 0 ? "BABORD" : "STYRBORD", cx, cy + 46, AC, isnan(d.awa) ? DIM : d.awa < 0 ? PORT : STB);
  // höger: värden
  const int x = 312, w = 162, h = 54; int y = TOP + 6; char v[12];
  fmt(v, sizeof(v), d.stw, 2); bigVal(g, x, y, w, h, "FART", v, "kn"); y += h + 3;
  fmt(v, sizeof(v), d.aws, 1); bigVal(g, x, y, w, h, "SKENBAR VIND", v, "kn", WARN); y += h + 3;
  fmt(v, sizeof(v), d.tws, 1); bigVal(g, x, y, w, h, "SANN VIND", v, "kn", ACC); y += h + 3;
  if (isnan(d.twd)) strcpy(v, "--"); else snprintf(v, sizeof(v), "%03.0f\xC2\xB0", w360(d.twd)); bigVal(g, x, y, w, h, "VINDRIKTNING", v, ""); y += h + 3;
  fmt(v, sizeof(v), d.depth, 1); bigVal(g, x, y, w, h, "DJUP", v, "m");
}

// ---------- Sida 2: prestanda med humörgubbe ----------
static float sPct = NAN;
static void face(Spr &g, int x, int y, int r, float pct) {
  uint32_t col = pct >= 97 ? STB : pct >= 88 ? WARN : PORT;
  g.fillSmoothCircle(x, y, r, rgb(col)); uint16_t k = rgb(0x111111);
  if (pct >= 103) {   // solglasögon
    g.fillSmoothRoundRect(x - r * 0.72f, y - r * 0.38f, r * 0.62f, r * 0.36f, 6, k); g.fillSmoothRoundRect(x + r * 0.10f, y - r * 0.38f, r * 0.62f, r * 0.36f, 6, k);
    g.drawWideLine(x - r * 0.12f, y - r * 0.28f, x + r * 0.12f, y - r * 0.28f, 2, k);
  } else { g.fillCircle(x - r * 0.34f, y - r * 0.22f, r * 0.11f, k); g.fillCircle(x + r * 0.34f, y - r * 0.22f, r * 0.11f, k); }
  if (pct >= 97) g.fillArc(x, y + r * 0.02f, r * 0.62f, r * 0.50f, 20, 160, k);
  else if (pct >= 88) g.fillRect(x - r * 0.36f, y + r * 0.34f, r * 0.72f, r * 0.11f + 1, k);
  else g.fillArc(x, y + r * 0.78f, r * 0.50f, r * 0.38f, 205, 335, k);
}
static void pageperf(Spr &g, const Data &d) {
  const int cx = 163, cy = 214, R1 = 134, R0 = 110;
  float pct = (!isnan(d.tgt) && d.tgt > 0.3f && !isnan(d.stw)) ? 100 * d.stw / d.tgt : NAN;
  if (!isnan(pct)) sPct = isnan(sPct) ? pct : sPct + (pct - sPct) * 0.25f; else sPct = NAN;
  auto ang = [](float p) { if (p < 70) p = 70; if (p > 115) p = 115; return 180 + (p - 70) / 45.0f * 180; };
  tile(g, 4, TOP + 6, 318, H - TOP - 10);
  g.fillArc(cx, cy, R1, R0, ang(70), ang(88), rgb(0x4A1A20)); g.fillArc(cx, cy, R1, R0, ang(88), ang(97), rgb(0x4A3D12)); g.fillArc(cx, cy, R1, R0, ang(97), ang(115), rgb(0x123D24));
  if (!isnan(sPct)) {
    float e = ang(sPct);
    if (e > ang(70)) g.fillArc(cx, cy, R1, R0, ang(70), fminf(e, ang(88)), rgb(PORT));
    if (e > ang(88)) g.fillArc(cx, cy, R1, R0, ang(88), fminf(e, ang(97)), rgb(WARN));
    if (e > ang(97)) g.fillArc(cx, cy, R1, R0, ang(97), e, rgb(STB));
    int x0 = cx + (int)((R0 - 10) * cosf(d2r(e))), y0 = cy + (int)((R0 - 10) * sinf(d2r(e))), x1 = cx + (int)((R1 + 6) * cosf(d2r(e))), y1 = cy + (int)((R1 + 6) * sinf(d2r(e)));
    g.drawWideLine(x0, y0, x1, y1, 2.5f, rgb(TXT));
  }
  font(g, 9);
  for (int p = 70; p <= 110; p += 10) {
    float a = d2r(ang(p)); char b[5]; snprintf(b, sizeof(b), "%d", p);
    swe(g, b, cx + (int)((R1 + 14) * cosf(a)), cy + (int)((R1 + 14) * sinf(a)) + 5, AC, DIM);
  }
  char b[24];
  if (isnan(sPct)) {
    font(g, 12); swe(g, isnan(d.tws) ? "Väntar på vind" : "Ingen målfart", cx, cy - 34, AC, TXT);
    font(g, -9); swe(g, isnan(d.tws) ? "Behöver vind och fart" : "Lägg in målpolar i appen", cx, cy - 10, AC, DIM);
  } else {
    snprintf(b, sizeof(b), "%.0f", sPct); num(g, b, cx - 10, cy - 44, lgfx::middle_center, sPct >= 97 ? STB : sPct >= 88 ? WARN : PORT, true);
    int nw = g.textWidth(b); font(g, 18); swe(g, "%", cx - 10 + nw / 2 + 4, cy - 12, AL, DIM);
    font(g, -9); swe(g, d.tgtSrc == 1 ? "av målpolarens fart" : "av egen polars fart", cx, cy + 8, AC, DIM);
  }
  // fart och mål
  char v1[12], v2[12]; fmt(v1, sizeof(v1), d.stw, 2); fmt(v2, sizeof(v2), d.tgt, 2);
  label(g, "FART", 22, 252); label(g, "MÅL", 180, 252);
  font(g, 18); swe(g, v1, 22, 284, AL, TXT); swe(g, v2, 180, 284, AL, ACC);
  float tv = NAN; if (!isnan(d.twa)) tv = fabsf(d.twa) < 90 ? (isnan(d.upS) ? NAN : d.upS * cosf(d2r(d.upA))) : (isnan(d.dnS) ? NAN : -d.dnS * cosf(d2r(d.dnA)));
  fmt(v1, sizeof(v1), isnan(d.vmg) ? NAN : fabsf(d.vmg), 2); fmt(v2, sizeof(v2), tv, 2);
  snprintf(b, sizeof(b), "VMG %s  /  mål %s kn", v1, v2); font(g, -9); swe(g, b, 22, 308, AL, DIM);
  // höger: gubben, krängning, följd båt
  tile(g, 326, TOP + 6, 150, H - TOP - 10);
  if (!isnan(sPct)) {
    face(g, 401, 100, 50, sPct);
    const char *m = sPct >= 103 ? "RAKETEN!" : sPct >= 97 ? "Bra fart" : sPct >= 88 ? "Nästan där" : "Trimma!";
    font(g, 12); swe(g, m, 401, 180, AC, sPct >= 97 ? STB : sPct >= 88 ? WARN : PORT);
  } else { g.drawCircle(401, 100, 50, rgb(LINE)); font(g, 12); swe(g, "?", 401, 108, AC, DIM); }
  // krängning: liten båt i genomskärning som lutar
  {
    int hx = 401, hy = 262; float hl = isnan(d.heel) ? 0 : d.heel; float a = d2r(hl);
    g.fillArc(hx, hy, 46, 44, 180, 360, rgb(LINE));
    auto R = [&](float px, float py, int &ox, int &oy) { ox = hx + (int)(px * cosf(a) - py * sinf(a)); oy = hy + (int)(px * sinf(a) + py * cosf(a)); };
    int x0, y0, x1, y1, x2, y2, x3, y3;
    R(-20, -4, x0, y0); R(20, -4, x1, y1); R(12, 8, x2, y2); R(-12, 8, x3, y3);
    g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(TXT)); g.fillTriangle(x0, y0, x2, y2, x3, y3, rgb(TXT));
    R(0, 8, x0, y0); R(0, 20, x1, y1); g.drawWideLine(x0, y0, x1, y1, 2.5f, rgb(TXT));   // köl
    R(0, -4, x0, y0); R(0, -42, x1, y1); g.drawWideLine(x0, y0, x1, y1, 1.5f, rgb(TXT));  // mast
    R(2, -40, x0, y0); R(2, -8, x1, y1); R(18, -8, x2, y2); g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(DIM));
    fmt(v1, sizeof(v1), isnan(d.heel) ? NAN : fabsf(d.heel), 0); snprintf(b, sizeof(b), "KRÄNG %s\xC2\xB0", v1);
    font(g, -9); swe(g, b, hx, hy + 44, AC, DIM);
  }
  if (!isnan(d.folPct)) {
    snprintf(b, sizeof(b), "%s %.0f %%", d.folName[0] ? d.folName : "Följd båt", d.folPct); font(g, 9);
    swe(g, b, 401, 206, AC, d.folPct >= 100 ? STB : d.folPct >= 95 ? WARN : PORT);
  }
}

// ---------- Sida 3: race – spöket, följd båt och vindskift ----------
static void boatIcon(Spr &g, int x, int y, float hdg, float s, uint32_t col) {
  int x0, y0, x1, y1, x2, y2; polar(x, y, 12 * s, hdg, x0, y0); polar(x, y, 9 * s, hdg + 145, x1, y1); polar(x, y, 9 * s, hdg - 145, x2, y2);
  g.fillTriangle(x0, y0, x1, y1, x2, y2, rgb(col));
}
static void pageRace(Spr &g, const Data &d) {
  char b[40], v[16];
  // spöket
  tile(g, 4, TOP + 6, 236, 164); label(g, "SPÖKBÅTEN", 16, TOP + 26, GHOST);
  if (d.ghostOn && d.ghostScan) { font(g, 12); swe(g, "Letar i loggen…", 122, TOP + 100, AC, DIM); }
  else if (d.ghostOn && !isnan(d.ghostD)) {
    bool ahead = d.ghostAhead > 0;   // spöket före oss
    if (d.ghostD < 1000) snprintf(v, sizeof(v), "%.0f", d.ghostD); else snprintf(v, sizeof(v), "%.2f", d.ghostD / 1852);
    font(g, 24); swe(g, v, 24, TOP + 92, AL, ahead ? PORT : STB); int vw = sweW(g, v);
    font(g, 12); swe(g, d.ghostD < 1000 ? "m" : "nm", 30 + vw, TOP + 92, AL, DIM);
    font(g, 12); swe(g, ahead ? "spöket leder" : "du leder!", 24, TOP + 124, AL, ahead ? PORT : STB);
    // två små båtar: spöket och vi, den som leder högst upp
    int gx = 196, top = TOP + 54, bot = TOP + 134;
    g.drawWideLine(gx, top - 6, gx, bot + 6, 1, rgb(LINE));
    boatIcon(g, gx, ahead ? top : bot, 0, 1.4f, GHOST); boatIcon(g, gx, ahead ? bot : top, 0, 1.4f, TXT);
    font(g, -9); swe(g, d.ghostName, 24, TOP + 150, AL, DIM);
  } else { font(g, 12); swe(g, "Av", 24, TOP + 80, AL, DIM); font(g, -9); swe(g, "Starta spöket i appen under Race", 24, TOP + 106, AL, DIM); }
  // följd båt
  tile(g, 4, TOP + 176, 236, H - TOP - 180); label(g, "FÖLJD BÅT", 16, TOP + 196);
  if (!isnan(d.folPct)) {
    uint32_t c = d.folPct >= 100 ? STB : d.folPct >= 95 ? WARN : PORT;
    snprintf(v, sizeof(v), "%.0f", d.folPct); font(g, 24); swe(g, v, 16, H - 18, AL, c); int vw = sweW(g, v);
    font(g, 12); swe(g, "%", 20 + vw, H - 18, AL, DIM);
    font(g, 9); swe(g, d.folName, 228, TOP + 196, AR, TXT); font(g, -9); swe(g, "vår VMG mot", 228, TOP + 222, AR, DIM); swe(g, "deras", 228, TOP + 240, AR, DIM);
  } else { font(g, -9); swe(g, "Välj en båt på kartan i appen", 16, H - 30, AL, DIM); }
  // vindskift
  tile(g, 244, TOP + 6, 232, 208); label(g, "VINDSKIFT", 256, TOP + 26);
  float lf = d.lift;
  if (!isnan(lf) && fabsf(lf) >= 2) { snprintf(b, sizeof(b), "%s %.0f\xC2\xB0", lf > 0 ? "LYFT" : "RAS", fabsf(lf)); font(g, 12); swe(g, b, 464, TOP + 28, AR, lf > 0 ? STB : PORT); }
  else { font(g, 12); swe(g, isnan(lf) ? "--" : "Stabil", 464, TOP + 28, AR, DIM); }
  {
    const int gx = 256, gy = TOP + 44, gw = 208, gh = 160, mid = gy + gh / 2;
    g.drawFastHLine(gx, mid, gw, rgb(LINE)); g.drawRect(gx, gy, gw, gh, rgb(LINE));
    font(g, -9); swe(g, "+15\xC2\xB0", gx + 4, gy + 16, AL, DIM); swe(g, "-15\xC2\xB0", gx + 4, gy + gh - 5, AL, DIM); swe(g, "15 min", gx + gw - 4, gy + gh - 5, AR, DIM);
    if (d.twdN >= 2) {
      float sx = 0, cx2 = 0; for (int i = 0; i < d.twdN; i++) { sx += sinf(d2r(d.twdHist[i])); cx2 += cosf(d2r(d.twdHist[i])); }
      float mean = atan2f(sx, cx2) * 180 / (float)M_PI; int px = -1, py = 0;
      for (int i = 0; i < d.twdN; i++) {
        float dv = w180(d.twdHist[i] - mean); if (dv > 15) dv = 15; if (dv < -15) dv = -15;
        int x = gx + 2 + (gw - 4) * (90 - d.twdN + i) / 89, y = mid - (int)(dv * (gh / 2 - 4) / 15);
        if (px >= 0) g.drawWideLine(px, py, x, y, 1.2f, rgb(ACC));
        px = x; py = y;
      }
      g.fillCircle(px, py, 4, rgb(WARN));
    } else { font(g, -9); swe(g, "Samlar vindriktning…", gx + gw / 2, mid - 8, AC, DIM); }
  }
  // passet
  tile(g, 244, TOP + 220, 232, H - TOP - 224);
  uint32_t m = d.sailSec / 60;
  snprintf(b, sizeof(b), "Topp %.1f kn", d.maxStw); font(g, 12); swe(g, b, 256, TOP + 246, AL, WARN);
  snprintf(b, sizeof(b), "%lu:%02lu", (unsigned long)(m / 60), (unsigned long)(m % 60)); font(g, 9); swe(g, b, 464, TOP + 246, AR, TXT);
  snprintf(b, sizeof(b), "%d slag · %d gipp", d.tacks, d.gybes); font(g, -9); swe(g, b, 256, TOP + 272, AL, DIM);
  snprintf(b, sizeof(b), "%.1f nm", d.distNm); swe(g, b, 464, TOP + 272, AR, DIM);
}

// ---------- Sida 4: spåret med AIS-båtar ----------
static void pageMap(Spr &g, const Data &d) {
  const int mx = 4, my = TOP + 4, mw = W - 8, mh = H - TOP - 8;
  g.fillSmoothRoundRect(mx, my, mw, mh, 8, rgb(0x0A2238));
  if (isnan(d.lat)) { font(g, 12); swe(g, "Ingen position", W / 2, H / 2, AC, DIM); font(g, -9); swe(g, "Väntar på GPS", W / 2, H / 2 + 24, AC, DIM); return; }
  float la0 = d.lat, lo0 = d.lon, kx = cosf(d2r(la0)) * 111320.0f, ky = 111320.0f;
  float x0 = 0, x1 = 0, y0 = 0, y1 = 0;
  auto inc = [&](float la, float lo) { float x = (lo - lo0) * kx, y = (la - la0) * ky; if (fabsf(x) > 9000 || fabsf(y) > 9000) return; x0 = fminf(x0, x); x1 = fmaxf(x1, x); y0 = fminf(y0, y); y1 = fmaxf(y1, y); };
  for (int i = 0; i < d.trkN; i++) inc(d.trkLa[i], d.trkLo[i]);
  for (int i = 0; i < d.aisN; i++) inc(d.ais[i].la, d.ais[i].lo);
  float span = fmaxf(fmaxf(x1 - x0, (y1 - y0) * mw / mh), 400) * 1.15f, sc = (mw - 30) / span;
  float ccx = (x0 + x1) / 2, ccy = (y0 + y1) / 2;
  auto P = [&](float la, float lo, int &px, int &py) { px = mx + mw / 2 + (int)(((lo - lo0) * kx - ccx) * sc); py = my + mh / 2 - (int)(((la - la0) * ky - ccy) * sc); };
  // rutnät var 'grid' meter
  static const float steps[] = {50, 100, 200, 500, 1000, 1852, 3704, 9260};
  float grid = 50; for (float s : steps) if (s * sc < 110) grid = s;
  for (float gx = floorf((ccx - span) / grid) * grid; gx < ccx + span; gx += grid) { int px = mx + mw / 2 + (int)((gx - ccx) * sc); if (px > mx && px < mx + mw) g.drawFastVLine(px, my + 2, mh - 4, rgb(0x123049)); }
  for (float gy = floorf((ccy - span) / grid) * grid; gy < ccy + span; gy += grid) { int py = my + mh / 2 - (int)((gy - ccy) * sc); if (py > my && py < my + mh) g.drawFastHLine(mx + 2, py, mw - 4, rgb(0x123049)); }
  // spåret, äldst svagast
  int px = 0, py = 0;
  for (int i = 0; i < d.trkN; i++) {
    int x, y; P(d.trkLa[i], d.trkLo[i], x, y);
    if (i) { float f = (float)i / d.trkN; uint8_t c = 60 + (uint8_t)(f * 180); g.drawWideLine(px, py, x, y, 1.3f, rgb(((uint32_t)(c / 4) << 16) | ((uint32_t)c << 8) | (uint32_t)(c + 20 > 255 ? 255 : c + 20))); }
    px = x; py = y;
  }
  font(g, -9);
  for (int i = 0; i < d.aisN; i++) {
    const AisDot &a = d.ais[i]; int x, y; P(a.la, a.lo, x, y);
    if (x < mx + 6 || x > mx + mw - 6 || y < my + 6 || y > my + mh - 6) continue;
    uint32_t c = a.kind == 2 ? GHOST : a.kind == 1 ? WARN : DIM;
    boatIcon(g, x, y, isnan(a.cog) ? 0 : a.cog, 0.9f, c); swe(g, a.name, x + 10, y + 4, AL, c);
  }
  int x, y; P(d.lat, d.lon, x, y);
  float h = !isnan(d.hdg) ? d.hdg : !isnan(d.cog) ? d.cog : 0;
  g.fillCircle(x, y, 13, rgb(0x0A2238)); boatIcon(g, x, y, h, 1.3f, TXT);
  // vindpil uppe till vänster: pekar dit vinden blåser
  if (!isnan(d.twd)) {
    int wx = mx + 34, wy = my + 34, ax0, ay0, ax1, ay1; g.fillSmoothCircle(wx, wy, 26, rgb(PANEL));
    polar(wx, wy, 18, d.twd, ax0, ay0); polar(wx, wy, 18, d.twd + 180, ax1, ay1); g.drawWideLine(ax0, ay0, ax1, ay1, 2, rgb(ACC));
    int t1x, t1y, t2x, t2y; polar(ax1, ay1, 9, d.twd + 180 + 150, t1x, t1y); polar(ax1, ay1, 9, d.twd + 180 - 150, t2x, t2y); g.fillTriangle(ax1, ay1, t1x, t1y, t2x, t2y, rgb(ACC));
    char b[12]; if (isnan(d.tws)) strcpy(b, "--"); else snprintf(b, sizeof(b), "%.0f kn", d.tws); font(g, 9); swe(g, b, wx, wy + 44, AC, ACC);
  }
  font(g, 12); swe(g, "N", mx + mw - 20, my + 26, AC, TXT); g.fillTriangle(mx + mw - 20, my + 30, mx + mw - 26, my + 44, mx + mw - 14, my + 44, rgb(TXT));
  // skalstock
  { int L = (int)(grid * sc); int sx = mx + 14, sy = my + mh - 14; g.drawFastHLine(sx, sy, L, rgb(TXT)); g.drawFastVLine(sx, sy - 5, 6, rgb(TXT)); g.drawFastVLine(sx + L, sy - 5, 6, rgb(TXT));
    char b[16]; if (grid >= 1852) snprintf(b, sizeof(b), "%.0f nm", grid / 1852); else snprintf(b, sizeof(b), "%.0f m", grid); font(g, -9); swe(g, b, sx + L + 8, sy + 4, AL, TXT); }
}

// ---------- Sida 5: status och knappar ----------
struct Btn { int x, y, w, h; };
static const Btn BTN[4] = {{4, 262, 116, 52}, {124, 262, 116, 52}, {244, 262, 112, 52}, {360, 262, 116, 52}};
static void button(Spr &g, const Btn &b, const char *t, uint32_t bg, uint32_t fg) { g.fillSmoothRoundRect(b.x, b.y, b.w, b.h, 10, rgb(bg)); font(g, 9); swe(g, t, b.x + b.w / 2, b.y + b.h / 2 + 6, AC, fg); }
static void pageStatus(Spr &g, const Data &d) {
  char b[64]; tile(g, 4, TOP + 6, W - 8, 220); int y = TOP + 30, dy = 26, xl = 16, xv = 150;
  auto row = [&](const char *l, const char *v, uint32_t c) { font(g, -9); swe(g, l, xl, y, AL, DIM); font(g, 9); swe(g, v, xv, y, AL, c); y += dy; };
  snprintf(b, sizeof(b), "v%s · %s", d.fw, d.hw); row("Firmware", b, TXT);
  uint32_t m = d.up / 60; snprintf(b, sizeof(b), "%lu h %02lu min", (unsigned long)(m / 60), (unsigned long)(m % 60)); row("Upptid", b, TXT);
  snprintf(b, sizeof(b), "adress %u · %.0f medd/s · ut %lu", d.addr, d.rxRate, (unsigned long)d.tx); row("NMEA 2000", b, d.busOk ? STB : PORT);
  row("Läge", d.listen ? "Bara lyssna" : d.oneBus ? "En buss (läser och skickar)" : d.split ? "Delad buss via ESP RX" : "Läser och skickar", TXT);
  if (d.sta) { snprintf(b, sizeof(b), "%s · %s · %d dBm", d.ssid, d.ip, d.rssi); row("Båtens WiFi", b, TXT); }
  else row("Båtens WiFi", d.ssid[0] ? "inte ansluten" : "inte inlagt", DIM);
  snprintf(b, sizeof(b), "N2K-Kalibrator · %s · %d st", d.apIp, d.apN); row("Eget WiFi", b, TXT);
  row("SD-kort", d.sd ? (d.sdRec ? "loggar" : "isatt") : "saknas", d.sd ? STB : DIM);
  snprintf(b, sizeof(b), "%lu kB · PSRAM %.1f MB", (unsigned long)(d.heap / 1024), d.psram / 1048576.0f); row("Ledigt minne", b, TXT);
  button(g, BTN[0], d.simOn ? "STOPPA SIM" : "SIMULATOR", d.simOn ? ORANGE : PANEL2, d.simOn ? BG : TXT);
  button(g, BTN[1], night ? "DAGLÄGE" : "NATTLÄGE", PANEL2, TXT);
  button(g, BTN[2], "LJUS -", PANEL2, TXT);
  button(g, BTN[3], "LJUS +", PANEL2, TXT);
  int bw = (int)(d.bright * (W - 8) / 255); g.fillRect(4, 257, bw, 3, rgb(ACC));
}

static void drawPage(Spr &g, const Data &d, int page) {
  g.fillScreen(rgb(BG));
  switch (page) {
    case P_WIND: pageWind(g, d); break;
    case P_PERF: pageperf(g, d); break;
    case P_RACE: pageRace(g, d); break;
    case P_MAP: pageMap(g, d); break;
    default: pageStatus(g, d); break;
  }
  topBar(g, d, page);
  drawOverlays(g, d.now);
}
// Tryck på statussidan: 0..3 = knapp, -1 = ingen
static int hitButton(int x, int y) { for (int i = 0; i < 4; i++) if (x >= BTN[i].x && x < BTN[i].x + BTN[i].w && y >= BTN[i].y && y < BTN[i].y + BTN[i].h) return i; return -1; }
}  // namespace DUI
