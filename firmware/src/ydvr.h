#pragma once
// Läser en YDVR-04-logg post för post (samma format som SdLog skriver). Används av spökbåten.
#include "sdfs.h"
#include <NMEA2000.h>
#include "kv_pgns.h"

struct YdvrReader {
  File f;
  double logMs = 0;      // tid sedan loggens början, ms
  int prevMm = -1;
  bool open(const char *name) {
    close();
    if (!name || !name[0] || strchr(name, '/') || strstr(name, "..")) return false;
    f = SDX.open(String("/logs/") + name, FILE_READ);
    logMs = 0; prevMm = -1;
    return (bool)f;
  }
  void close() { if (f) f.close(); }
  void rewind() { if (f) f.seek(0); logMs = 0; prevMm = -1; }
  bool readN(uint8_t *b, int n) { return f.read(b, n) == n; }
  // Nästa post i m. false vid filslut.
  bool next(tN2kMsg &m) {
    for (;;) {
      uint8_t h[6];
      if (!f || !readN(h, 6)) return false;
      uint16_t mm = h[0] | (h[1] << 8);
      uint32_t pid = h[2] | (h[3] << 8) | ((uint32_t)h[4] << 16) | ((uint32_t)h[5] << 24);
      if (pid == 0xFFFFFFFFUL) { uint8_t t[8]; if (!readN(t, 8)) return false; continue; }
      if (mm < 60000) { if (prevMm >= 0) logMs += (mm - prevMm + 60000) % 60000; prevMm = mm; }
      uint8_t prio = (pid >> 26) & 7, dp = (pid >> 24) & 1, pf = (pid >> 16) & 0xFF, ps = (pid >> 8) & 0xFF, src = pid & 0xFF;
      uint32_t pgn = ((uint32_t)dp << 16) | ((uint32_t)pf << 8) | (pf < 240 ? 0 : ps);
      uint8_t d[223]; int len;
      if (pgn == 59904UL) len = 3;
      else if (kvFast(pgn)) { uint8_t sl[2]; if (!readN(sl, 2)) return false; len = sl[1]; if (len > 223) return false; }
      else len = 8;
      if (!readN(d, len)) return false;
      m.Clear(); m.Init(prio, pgn, src, pf < 240 ? ps : 0xFF);
      for (int i = 0; i < len; i++) m.AddByte(d[i]);
      return true;
    }
  }
};
