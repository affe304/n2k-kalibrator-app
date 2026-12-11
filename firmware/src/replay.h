#pragma once
// Uppspelning av en YDVR-04-logg från SD-kortet in i kalibratorn, som om den kom från givarbussen.
// Används för att testköra hemma (med eller utan plotter på bussen) och för att spela upp ett pass i appen.
// Under uppspelning används inte riktiga givardata till beräkningarna. Med "out" av skickas inget ut på bussen.
#include <SD.h>
#include <NMEA2000.h>
#include "kv_pgns.h"

namespace Replay {
typedef void (*Handler)(const tN2kMsg &m);

static bool on = false, paused = false, out = false;
static float speed = 1;
static File f;
static char name[24] = "";
static uint32_t size = 0, msgs = 0;
static double logMs = 0;          // logg-tid sedan början (ms)
static double playMs = 0;         // uppspelad tid (ms)
static uint32_t lastTick = 0;
static int prevMm = -1;
static bool havePending = false;
static tN2kMsg pending;
static double pendingAt = 0;
static Handler handler = nullptr;
static char err[48] = "";
static int calSrc = -1;           // kalibratorns egen källa i loggen (dess utdata spelas inte upp igen)

static void stop() { if (f) f.close(); on = false; paused = false; havePending = false; }

static bool start(const char *n, float spd, bool sendOut) {
  stop(); err[0] = 0;
  if (!n || !n[0] || strchr(n, '/') || strstr(n, "..")) { strcpy(err, "ogiltigt filnamn"); return false; }
  f = SD.open(String("/logs/") + n, FILE_READ);
  if (!f) { strcpy(err, "hittar inte filen"); return false; }
  strncpy(name, n, sizeof(name) - 1); name[sizeof(name) - 1] = 0;
  size = f.size(); msgs = 0; calSrc = -1; logMs = playMs = 0; prevMm = -1; havePending = false;
  speed = spd < 0.25f ? 0.25f : (spd > 50 ? 50 : spd); out = sendOut;
  on = true; paused = false; lastTick = millis();
  return true;
}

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
    return true;
  }
}

// Anropas ofta från loop(). Skickar alla poster vars tid har kommit, högst ett antal per varv.
static void tick() {
  if (!on) return;
  uint32_t now = millis();
  uint32_t dt = now - lastTick; lastTick = now;
  if (paused) return;
  if (dt > 500) dt = 500;
  playMs += dt * speed;
  for (int budget = 200; budget > 0; budget--) {
    if (!havePending && !next()) { stop(); strcpy(err, "slut på loggen"); return; }
    if (pendingAt > playMs) { if (pendingAt - playMs > 60000) playMs = pendingAt; return; }   // hoppa över långa uppehåll
    havePending = false;
    if (pending.PGN == 126996UL && pending.DataLen > 30) {   // produktinfo: känn igen kalibratorn
      char mdl[33]; int n = 0; for (int i = 4; i < 36 && i < pending.DataLen; i++) mdl[n++] = (char)pending.Data[i]; mdl[n] = 0;
      if (strstr(mdl, "Spruce Hill") || strstr(mdl, "Kalibrator")) calSrc = pending.Source;
    }
    if (pending.Source == calSrc) continue;
    msgs++;
    if (handler) handler(pending);
  }
}

static uint32_t pos() { return f ? (uint32_t)f.position() : 0; }
}  // namespace Replay
