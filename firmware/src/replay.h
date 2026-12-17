#pragma once
// Uppspelning av en YDVR-04-logg från SD-kortet in i kalibratorn, som om den kom från givarbussen.
// Hela loggen, eller bara höjdpunkterna (toppfart, hårdaste byn, mest krängning, längsta surf), gärna i repris.
// Används i hamn för att visa passet på plotterns skärmar, och för att testköra hemma.
// Under uppspelning används inte riktiga givardata. Med "out" går värdena ut på bussen till skärmarna.
#include "sdfs.h"
#include <NMEA2000.h>
#include "kv_pgns.h"

namespace Replay {
typedef void (*Handler)(const tN2kMsg &m);

enum Kind : uint8_t { K_SPEED = 0, K_GUST, K_HEEL, K_SURF, K_N };
static const char *KNAME[K_N] = {"Toppfart", "Hårdaste byn", "Mest krängning", "Längsta surf"};
static const char *KUNIT[K_N] = {"kn", "kn", "°", "s"};

struct Clip { uint32_t off; double t; uint8_t kind; float val; };
static const int MAXCLIP = 8;
static const double CLIP = 60000;   // klippets längd: från ungefär 40 s före toppen

static bool on = false, paused = false, out = true, repeat = false, hl = false, scanning = false;
static float speed = 1;
static File f;
static char name[24] = "";
static uint32_t size = 0, msgs = 0, loops = 0;
static double logMs = 0, playMs = 0;
static uint32_t lastTick = 0;
static int prevMm = -1;
static bool havePending = false;
static tN2kMsg pending;
static double pendingAt = 0;
static Handler handler = nullptr;
static char err[64] = "";
static int calSrc = -1;           // kalibratorns egen källa i loggen (dess utdata spelas inte upp igen)
static Clip clips[MAXCLIP]; static int nClips = 0, cur = -1;

static void stop() { if (f) f.close(); on = false; paused = false; havePending = false; scanning = false; }

static bool readN(uint8_t *b, int n) { return f.read(b, n) == n; }

// Läser nästa post. Returnerar false vid filslut eller trasig fil.
static bool next() {
  for (;;) {
    uint8_t h[6];
    if (!readN(h, 6)) return false;
    uint16_t mm = h[0] | (h[1] << 8);
    uint32_t pid = h[2] | (h[3] << 8) | ((uint32_t)h[4] << 16) | ((uint32_t)h[5] << 24);
    if (pid == 0xFFFFFFFFUL) { uint8_t t[8]; if (!readN(t, 8)) return false; continue; }   // "YDVR v04" / tjänstepost
    if (mm < 60000) { if (prevMm >= 0) logMs += (mm - prevMm + 60000) % 60000; prevMm = mm; }
    uint8_t prio = (pid >> 26) & 7, dp = (pid >> 24) & 1, pf = (pid >> 16) & 0xFF, ps = (pid >> 8) & 0xFF, src = pid & 0xFF;
    uint32_t pgn = ((uint32_t)dp << 16) | ((uint32_t)pf << 8) | (pf < 240 ? 0 : ps);
    uint8_t dst = pf < 240 ? ps : 0xFF;
    uint8_t d[223]; int len;
    if (pgn == 59904UL) len = 3;
    else if (kvFast(pgn)) {
      uint8_t sl[2]; if (!readN(sl, 2)) return false;
      len = sl[1]; if (len > 223) return false;
    } else len = 8;
    if (!readN(d, len)) return false;
    pending.Clear(); pending.Init(prio, pgn, src, dst);
    for (int i = 0; i < len; i++) pending.AddByte(d[i]);
    pendingAt = logMs; havePending = true;
    if (pgn == 126996UL && len > 30) {   // produktinfo: känn igen kalibratorn
      char mdl[33]; int n = 0; for (int i = 4; i < 36 && i < len; i++) mdl[n++] = (char)d[i]; mdl[n] = 0;
      if (strstr(mdl, "Spruce Hill") || strstr(mdl, "Kalibrator")) calSrc = src;
    }
    return true;
  }
}

static void seekTo(uint32_t off, double t) { f.seek(off); logMs = t; playMs = t; prevMm = -1; havePending = false; }

// ---------- Höjdpunkter: läs igenom loggen i bitar och spara de bästa topparna ----------
// Varje 10-sekundersfönster får ett värde per slag. De två bästa per slag sparas, minst 3 min isär.
static const double WIN = 10000;
static uint32_t winOff[6]; static double winT[6]; static int winN = 0;   // början på de senaste fönstren (för klippets start)
static double wStart = -1;
static float wMax[K_N]; static double surfStart = -1; static float surfBest = 0;
static struct Cand { bool ok; uint32_t off; double t, at; float val; } cand[K_N][2];

static void candAdd(int k, float v, double at) {
  if (!(v > 0)) return;
  int back = winN >= 5 ? 4 : winN - 1; if (back < 0) back = 0;   // klippet börjar ungefär 40 s före toppens fönster
  int idx = (winN - 1 - back) % 6; if (idx < 0) idx = 0;
  uint32_t off = winOff[idx]; double t = winT[idx];
  for (auto &c : cand[k]) if (c.ok && fabs(c.at - at) < 180000) { if (v > c.val) { c.val = v; c.off = off; c.t = t; c.at = at; } return; }
  int w = !cand[k][0].ok ? 0 : !cand[k][1].ok ? 1 : (cand[k][0].val < cand[k][1].val ? 0 : 1);
  if (cand[k][w].ok && cand[k][w].val >= v) return;
  cand[k][w] = {true, off, t, at, v};
}

static void winClose() { for (int k = 0; k < K_N; k++) { if (k != K_SURF) candAdd(k, wMax[k], wStart); wMax[k] = 0; } }

static void scanMsg(const tN2kMsg &m, uint32_t off) {
  if (wStart < 0 || logMs - wStart >= WIN) {
    if (wStart >= 0) winClose();
    wStart = logMs; winOff[winN % 6] = off; winT[winN % 6] = logMs; winN++;
  }
  int i = 0;
  switch (m.PGN) {
    case 129026UL: {   // SOG: toppfart och surf (längsta tid i följd över 8 kn)
      i = 2; m.Get2ByteUDouble(0.0001, i); double sog = m.Get2ByteUDouble(0.01, i);
      if (!N2kIsNA(sog)) {
        float kn = sog * 1.943844f; if (kn < 40 && kn > wMax[K_SPEED]) wMax[K_SPEED] = kn;
        if (kn > 8) { if (surfStart < 0) surfStart = logMs; float s = (logMs - surfStart) / 1000.0f; if (s > surfBest) surfBest = s; }
        else { if (surfStart >= 0 && surfBest >= 5) candAdd(K_SURF, surfBest, surfStart); surfStart = -1; surfBest = 0; }
      }
      break; }
    case 130306UL: {   // vind, skenbar eller sann
      i = 1; double ws = m.Get2ByteUDouble(0.01, i); m.Get2ByteUDouble(0.0001, i); uint8_t ref = m.GetByte(i) & 7;
      if (!N2kIsNA(ws) && ref <= 4) { float kn = ws * 1.943844f; if (kn < 80 && kn > wMax[K_GUST]) wMax[K_GUST] = kn; }
      break; }
    case 127257UL: {   // krängning
      i = 1; m.Get2ByteDouble(0.0001, i); m.Get2ByteDouble(0.0001, i); double roll = m.Get2ByteDouble(0.0001, i);
      if (!N2kIsNA(roll)) { float d = fabs(roll) * 57.29578f; if (d < 60 && d > wMax[K_HEEL]) wMax[K_HEEL] = d; }
      break; }
  }
}

static void scanFinish() {
  if (wStart >= 0) winClose();
  if (surfStart >= 0 && surfBest >= 5) candAdd(K_SURF, surfBest, surfStart);
  nClips = 0;
  for (int k = 0; k < K_N; k++) for (auto &c : cand[k]) if (c.ok && nClips < MAXCLIP) clips[nClips++] = {c.off, c.t, (uint8_t)k, c.val};
  for (int a = 0; a < nClips; a++) for (int b = a + 1; b < nClips; b++) if (clips[b].t < clips[a].t) { Clip x = clips[a]; clips[a] = clips[b]; clips[b] = x; }
  int w = 0;   // klipp som överlappar föregående visas redan där
  for (int a = 0; a < nClips; a++) { if (w && clips[a].t < clips[w - 1].t + CLIP) continue; clips[w++] = clips[a]; }
  nClips = w; scanning = false;
  if (!nClips) { stop(); strcpy(err, "inga höjdpunkter (loggen saknar fart, vind eller krängning)"); return; }
  cur = 0; seekTo(clips[0].off, clips[0].t); lastTick = millis();
}

static bool start(const char *n, float spd, bool sendOut, bool highlights, bool rep) {
  stop(); err[0] = 0;
  if (!n || !n[0] || strchr(n, '/') || strstr(n, "..")) { strcpy(err, "ogiltigt filnamn"); return false; }
  f = SDX.open(String("/logs/") + n, FILE_READ);
  if (!f) { strcpy(err, "hittar inte filen"); return false; }
  strncpy(name, n, sizeof(name) - 1); name[sizeof(name) - 1] = 0;
  size = f.size(); msgs = 0; loops = 0; calSrc = -1; logMs = playMs = 0; prevMm = -1; havePending = false;
  speed = spd < 0.25f ? 0.25f : (spd > 50 ? 50 : spd); out = sendOut; repeat = rep; hl = highlights; nClips = 0; cur = -1;
  on = true; paused = false; lastTick = millis();
  if (hl) {
    scanning = true; wStart = -1; winN = 0; surfStart = -1; surfBest = 0;
    for (int k = 0; k < K_N; k++) { wMax[k] = 0; cand[k][0].ok = cand[k][1].ok = false; }
  }
  return true;
}

static void restart() {   // repris
  loops++;
  if (hl && nClips) { cur = 0; seekTo(clips[0].off, clips[0].t); } else seekTo(0, 0);
}

// Anropas ofta från loop().
static void tick() {
  if (!on) return;
  if (scanning) {   // läs igenom loggen i bitar så att resten av kalibratorn hinner med
    uint32_t t0 = millis();
    while (millis() - t0 < 25) {
      uint32_t off = f.position();
      if (!next()) { scanFinish(); return; }
      havePending = false;
      if ((int)pending.Source != calSrc) scanMsg(pending, off);
    }
    lastTick = millis();
    return;
  }
  uint32_t now = millis();
  uint32_t dt = now - lastTick; lastTick = now;
  if (paused) return;
  if (dt > 500) dt = 500;
  playMs += dt * speed;
  for (int budget = 200; budget > 0; budget--) {
    if (hl && cur >= 0 && playMs > clips[cur].t + CLIP) {   // klippet slut: nästa
      if (++cur >= nClips) { if (repeat) restart(); else { stop(); strcpy(err, "höjdpunkterna visade"); } return; }
      seekTo(clips[cur].off, clips[cur].t); return;
    }
    if (!havePending && !next()) {
      if (repeat) { restart(); return; }
      stop(); strcpy(err, "slut på loggen"); return;
    }
    if (pendingAt > playMs) { if (pendingAt - playMs > 60000) playMs = pendingAt; return; }   // hoppa över långa uppehåll
    havePending = false;
    if ((int)pending.Source == calSrc) continue;
    msgs++;
    if (handler) handler(pending);
  }
}

static uint32_t pos() { return f ? (uint32_t)f.position() : 0; }
static float progress() { return scanning && size ? 100.0f * f.position() / size : (hl && nClips && cur >= 0 ? 100.0f * (cur + fmin(1.0, (playMs - clips[cur].t) / CLIP)) / nClips : (size ? 100.0f * pos() / size : 0)); }
}  // namespace Replay
