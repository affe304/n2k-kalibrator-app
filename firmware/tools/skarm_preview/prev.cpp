#include <LovyanGFX.hpp>
#include <stdio.h>
#include "display_ui.h"
using namespace DUI;
static void save(Spr &s, const char *fn) {
  FILE *f = fopen(fn, "wb"); uint8_t *p = (uint8_t *)s.getBuffer();
  fwrite(p, 1, W * H * 2, f); fclose(f);
}
int main(int argc, char **argv) {
  Spr g; g.setColorDepth(16); g.createSprite(W, H);
  Data d; d.now = 100000;
  d.awa = -34; d.aws = 15.8; d.twa = -46; d.tws = 11.4; d.twd = 218; d.stw = 6.62; d.sog = 6.9; d.cog = 168; d.hdg = 172; d.depth = 14.3; d.heel = -17;
  d.vmg = 4.6; d.tgt = 6.55; d.tgtSrc = 1; d.upA = 42; d.upS = 6.4; d.dnA = 150; d.dnS = 7.1;
  d.shift = 6; d.lift = 6; d.twdN = 90; for (int i = 0; i < 90; i++) d.twdHist[i] = 215 + 6 * sinf(i / 12.0f) + i * 0.06f;
  d.ghostOn = true; d.ghostD = 84; d.ghostAhead = -1; strcpy(d.ghostName, "SPOKE MALPOLAR");
  d.folPct = 102; strcpy(d.folName, "GODIVA");
  d.busOk = true; d.rx = 123456; d.tx = 4567; d.rxRate = 412; d.addr = 36; d.oneBus = true;
  d.simOn = true; d.simK = 60; d.sta = true; strcpy(d.ssid, "TN-UW7171"); strcpy(d.ip, "192.168.1.185"); strcpy(d.apIp, "192.168.4.1"); d.apN = 1; d.rssi = -61;
  d.sd = true; d.sdRec = true; strcpy(d.fw, "52"); strcpy(d.hw, "s3disp"); d.up = 3 * 3600 + 720; d.heap = 182000; d.psram = 6300000;
  d.maxStw = 8.42; d.tacks = 4; d.gybes = 1; d.distNm = 12.3; d.sailSec = 6120;
  d.lat = 57.65; d.lon = 11.70; d.trkN = 240;
  for (int i = 0; i < 240; i++) { float t = i / 239.0f; d.trkLa[i] = 57.65 - (1 - t) * 0.03 + 0.004 * sinf(t * 18); d.trkLo[i] = 11.70 - (1 - t) * 0.02 + (((int)(t * 8)) % 2 ? 0.006f : -0.006f) * fmodf(t * 8, 1); }
  d.trkLa[239] = d.lat; d.trkLo[239] = d.lon;
  d.aisN = 3;
  d.ais[0] = {57.656f, 11.712f, 175, 6.8f, "GODIVA", 1};
  d.ais[1] = {57.642f, 11.69f, 170, 6.2f, "SNABBA LISA", 0};
  d.ais[2] = {57.653f, 11.703f, 172, 6.5f, "SPOKE", 2};
  int page = atoi(argv[1]);
  if (argc > 2) night = atoi(argv[2]);
  if (page == 9) { splash(g, 1300, "52"); save(g, "p9.raw"); return 0; }
  if (page == 8) { d.stw = 6.95; celebrate(d.now - 600, "NY TOPPFART!", "8.4 kn"); for (int i = 0; i < 12; i++) drawPage(g, d, 0); save(g, "p8.raw"); return 0; }
  if (page == 7) { d.stw = 5.2; drawPage(g, d, 1); save(g, "p7.raw"); return 0; }
  if (page == 6) { d.stw = 7.0; d.tgt = 6.5; drawPage(g, d, 1); drawPage(g, d, 1); drawPage(g, d, 1); save(g, "p6.raw"); return 0; }
  for (int i = 0; i < 20; i++) drawPage(g, d, page);
  char fn[16]; snprintf(fn, sizeof(fn), "p%d.raw", page); save(g, fn);
}
