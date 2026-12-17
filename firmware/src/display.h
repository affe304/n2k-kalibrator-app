// display.h – skärmen på Freenove FNK0104S (ESP32-S3, 4" ST7796 480x320, touch FT6336U).
// Ritningen sker i en egen uppgift på kärna 0. Huvudloopen tar ett ögonblicksfoto av data var 150:e ms
// (loopTick), så att skärmen aldrig läser kalibratorns variabler medan de ändras.
// Svep åt sidan eller tryck vid kanten för att byta sida. Knappar på statussidan.
#pragma once
#include <LovyanGFX.hpp>
#include <Preferences.h>
#include "display_ui.h"

namespace Disp {

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7796 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Touch_FT5x06 _touch;
  lgfx::Light_PWM _light;
public:
  LGFX() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0; c.freq_write = 40000000; c.freq_read = 16000000; c.spi_3wire = false;
      c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO; c.pin_sclk = 12; c.pin_mosi = 11; c.pin_miso = 13; c.pin_dc = 46;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = 10; c.pin_rst = -1; c.pin_busy = -1; c.panel_width = 320; c.panel_height = 480;
      c.offset_x = 0; c.offset_y = 0; c.offset_rotation = 0; c.readable = true; c.invert = true; c.rgb_order = false;
      c.dlen_16bit = false; c.bus_shared = false;
      _panel.config(c); }
    { auto c = _light.config();
      c.pin_bl = 45; c.invert = false; c.freq = 12000; c.pwm_channel = 7;
      _light.config(c); _panel.setLight(&_light); }
    { auto c = _touch.config();
      c.x_min = 0; c.x_max = 319; c.y_min = 0; c.y_max = 479; c.pin_int = 17; c.pin_rst = 18; c.bus_shared = false;
      c.offset_rotation = 0; c.i2c_port = 0; c.i2c_addr = 0x38; c.pin_sda = 16; c.pin_scl = 15; c.freq = 400000;
      _touch.config(c); _panel.setTouch(&_touch); }
    setPanel(&_panel);
  }
};

static LGFX lcd;
static DUI::Spr spr(&lcd);
static DUI::Data snap, work;                 // snap: delas med skärmuppgiften, work: fylls i huvudloopen
static SemaphoreHandle_t mtx = nullptr;
static volatile bool haveData = false;
static volatile uint8_t cmd = 0;            // från skärmen till huvudloopen: 1 = simulatorn på/av
static uint8_t bright = 200;
static int page = 0;

static void savePrefs() { Preferences p; p.begin("disp", false); p.putUChar("br", bright); p.putBool("night", DUI::night); p.putUChar("pg", page); p.end(); }

// ---------- I huvudloopen: kommandon och ögonblicksfoto ----------
static double tgtAt(double tws, double twa, uint8_t &src) {
  double v = Ghost::tpAt(tws, twa); src = 1;
  if (isnan(v) || v < 0.3) { v = A.polar.at(tws, twa); src = 2; }
  return (isnan(v) || v < 0.3) ? NAN : v;
}

static void loopTick() {
  uint32_t now = millis();
  uint8_t c = cmd;
  if (c) {
    cmd = 0;
    if (c == 1) {
      if (Sim::on) Sim::stop();
      else { if (Replay::on) Replay::stop(); Sim::start(Sim::mode, Sim::twsBase, Sim::twdBase, true, Sim::errs); }
    }
  }
  static uint32_t tSnap = 0, rxPrev = 0, tRate = 0;
  if (now - tSnap < 150) return;
  tSnap = now;
  DUI::Data &d = work;
  d.now = now;
  auto fv = [&](const Val &v) -> float { return v.fresh(now) ? (float)v.cal : NAN; };
  d.awa = live.awa.fresh(now) ? (float)wrap180(live.awa.cal) : NAN;
  d.aws = fv(live.aws); d.stw = fv(live.stw); d.sog = fv(live.sog); d.cog = fv(live.cog); d.depth = fv(live.depth);
  d.heel = fv(live.heel); d.temp = fv(live.temp);
  double var = variation(cal, live, now);
  d.hdg = live.hdg.fresh(now) ? (float)wrap360(live.hdg.cal + (isnan(var) ? 0 : var)) : NAN;
  if (A.twOk) {
    d.tws = A.twsS; d.twa = A.twaS(); d.twd = A.twdS(); d.vmg = A.vmgS;
    d.tgt = tgtAt(A.twsS, A.twaS(), d.tgtSrc);
    // bästa vinkel och fart mot och med vinden ur samma polar
    double bu = -1, bd = -1; uint8_t s;
    d.upA = d.upS = d.dnA = d.dnS = NAN;
    for (int a = 30; a <= 90; a += 2) { double v = tgtAt(A.twsS, a, s); if (!isnan(v) && v * cos(d2r(a)) > bu) { bu = v * cos(d2r(a)); d.upA = a; d.upS = v; } }
    for (int a = 100; a <= 180; a += 2) { double v = tgtAt(A.twsS, a, s); if (!isnan(v) && -v * cos(d2r(a)) > bd) { bd = -v * cos(d2r(a)); d.dnA = a; d.dnS = v; } }
  } else { d.tws = d.twa = d.twd = d.vmg = d.tgt = NAN; d.upA = d.upS = d.dnA = d.dnS = NAN; }
  d.shift = A.shift; d.lift = A.lift; d.twdN = A.twdN;
  for (int i = 0; i < A.twdN; i++) d.twdHist[i] = A.twdHist[(A.twdI - A.twdN + i + 90) % 90];
  // position (fören) och spöket
  double la = NAN, lo = NAN;
  if (live.posT && now - live.posT < 5000 && !isnan(live.lat)) bowPos(cal, live, now, la, lo);
  d.lat = la; d.lon = lo;
  d.ghostOn = Ghost::on; d.ghostScan = Ghost::scanning; d.ghostD = NAN; d.ghostAhead = 0;
  strncpy(d.ghostName, Ghost::NAME[Ghost::mode], sizeof(d.ghostName) - 1);
  if (Ghost::on && !Ghost::scanning && !isnan(la) && !isnan(Ghost::lat)) {
    d.ghostD = Ghost::distTo(la, lo, Ghost::lat, Ghost::lon);
    double course = !isnan(d.cog) ? d.cog : d.hdg;
    if (!isnan(course)) d.ghostAhead = cos(d2r(Ghost::brgTo(la, lo, Ghost::lat, Ghost::lon) - course)) > 0 ? 1 : -1;
  }
  // följd båt
  uint32_t fm = followMmsi ? followMmsi : (Sim::on ? Sim::GODIVA : 0);
  d.folPct = (!isnan(perfPct) && now - perfT < 10000) ? (float)perfPct : NAN; d.folName[0] = 0;
  if (fm) { AisT *t = aisSlot(fm, false); if (t) strncpy(d.folName, t->name, sizeof(d.folName) - 1); }
  // bussen: summa mottaget från alla enheter
  uint32_t rx = 0, lastDev = 0;
  for (auto &v : devs) if (v.bus != 0xFF) { rx += v.n; if (v.last > lastDev) lastDev = v.last; }
  d.rx = rx; d.tx = live.tx; d.busOk = (lastDev && now - lastDev < 3000) || fakeIn();
  if (now - tRate >= 1000) { d.rxRate = tRate ? (rx - rxPrev) * 1000.0f / (now - tRate) : 0; rxPrev = rx; tRate = now; }
  d.addr = MainBus.GetN2kSource(); d.listen = listenOnly; d.oneBus = oneBus; d.split = splitActive();
  d.simOn = Sim::on; d.simMode = Sim::mode; d.simK = Sim::k; d.replayOn = Replay::on;
  d.simLeft = (Sim::on && Sim::mode == 4) ? (int)(Ghost::distTo(Sim::lat, Sim::lon, Sim::SHL_LA[Sim::SHL_N - 1], Sim::SHL_LO[Sim::SHL_N - 1]) / 1852) : -1;
  // WiFi
  d.sta = WiFi.status() == WL_CONNECTED;
  strncpy(d.ssid, staSsid.c_str(), sizeof(d.ssid) - 1);
  strncpy(d.ip, d.sta ? WiFi.localIP().toString().c_str() : "", sizeof(d.ip) - 1);
  strncpy(d.apIp, WiFi.softAPIP().toString().c_str(), sizeof(d.apIp) - 1);
  d.apN = WiFi.softAPgetStationNum(); d.rssi = d.sta ? WiFi.RSSI() : 0;
  d.sd = SdLog::ok; d.sdRec = SdLog::ok && SdLog::on && (bool)SdLog::f;
  strncpy(d.fw, FW_VER, sizeof(d.fw) - 1); strncpy(d.hw, HW_ID, sizeof(d.hw) - 1);
  d.up = now / 1000; d.heap = ESP.getFreeHeap(); d.psram = ESP.getFreePsram();
  d.maxStw = A.maxStw; d.tacks = A.tacks; d.gybes = A.gybes; d.distNm = A.distW > 0 ? A.distW : A.distG; d.sailSec = A.sailSec;
  // spåret: upp till 240 punkter jämnt fördelade över de senaste 4 h, plus där vi är nu
  d.trkN = 0;
  if (trk && trkCount) {
    int step = (trkCount + 238) / 239; if (step < 1) step = 1;
    for (int i = 0; i < trkCount && d.trkN < 239; i += step) { const TrkPt &p = trk[(trkHead - trkCount + i + TRK_N) % TRK_N]; d.trkLa[d.trkN] = p.la; d.trkLo[d.trkN] = p.lo; d.trkN++; }
  }
  if (!isnan(la) && d.trkN < 240) { d.trkLa[d.trkN] = la; d.trkLo[d.trkN] = lo; d.trkN++; }
  // AIS-båtar inom 5 nm de senaste 3 minuterna, spöket och den följda båten markeras
  d.aisN = 0;
  if (!isnan(la)) {
    for (auto &a : ais) {
      if (d.aisN >= 15) break;
      if (!a.mmsi || isnan(a.lat) || now - a.t > 180000) continue;
      if (Ghost::distTo(la, lo, a.lat, a.lon) > 9260) continue;
      bool gh = a.mmsi == Ghost::MMSI[0] || a.mmsi == Ghost::MMSI[1] || a.mmsi == Ghost::MMSI[2];
      if (gh) continue;   // spöket läggs till nedan med sin egen position
      DUI::AisDot &o = d.ais[d.aisN++];
      o.la = a.lat; o.lo = a.lon; o.cog = a.cog; o.sog = a.sog; o.kind = a.mmsi == fm ? 1 : 0;
      strncpy(o.name, a.name[0] ? a.name : "?", sizeof(o.name) - 1); o.name[sizeof(o.name) - 1] = 0;
    }
    if (Ghost::on && !Ghost::scanning && !isnan(Ghost::lat)) {
      DUI::AisDot &o = d.ais[d.aisN++];
      o.la = Ghost::lat; o.lo = Ghost::lon; o.cog = Ghost::cog; o.sog = Ghost::sog; o.kind = 2; strcpy(o.name, "SPOKET");
    }
  }
  d.bright = bright;
  if (xSemaphoreTake(mtx, 0) == pdTRUE) { memcpy(&snap, &work, sizeof(snap)); xSemaphoreGive(mtx); haveData = true; }
}

// ---------- Skärmuppgiften ----------
static void tap(int x, int y) {
  if (page == DUI::P_STATUS) {
    int b = DUI::hitButton(x, y);
    if (b == 0) { cmd = 1; return; }
    if (b == 1) { DUI::night = !DUI::night; savePrefs(); return; }
    if (b == 2 || b == 3) { int v = bright + (b == 3 ? 40 : -40); bright = v < 15 ? 15 : v > 255 ? 255 : v; lcd.setBrightness(bright); savePrefs(); return; }
  }
  if (x < 110) page = (page + DUI::NPAGE - 1) % DUI::NPAGE;
  else if (x > DUI::W - 110) page = (page + 1) % DUI::NPAGE;
}

static void events(const DUI::Data &d) {
  static bool init = false; static float maxS = 0; static int tacks = 0, gybes = 0, ahead = 0;
  if (!init) { init = true; maxS = d.maxStw; tacks = d.tacks; gybes = d.gybes; ahead = d.ghostAhead; return; }
  char b[32];
  if (d.maxStw < maxS - 0.01f) maxS = d.maxStw;   // passet nollställdes
  if (d.maxStw > maxS + 0.05f && d.maxStw > 4 && d.sailSec > 120) { snprintf(b, sizeof(b), "%.1f kn", d.maxStw); DUI::celebrate(d.now, "NY TOPPFART!", b); maxS = d.maxStw; }
  else if (d.maxStw > maxS) maxS = d.maxStw;
  if (d.tacks > tacks) { snprintf(b, sizeof(b), "Slag nr %d", d.tacks); DUI::toast(d.now, b); }
  if (d.gybes > gybes) { snprintf(b, sizeof(b), "Gipp nr %d", d.gybes); DUI::toast(d.now, b); }
  tacks = d.tacks; gybes = d.gybes;
  if (d.ghostOn && ahead > 0 && d.ghostAhead < 0 && d.ghostD > 15) DUI::celebrate(d.now, "DU LEDER!", "förbi spöket");
  if (d.ghostAhead) ahead = d.ghostAhead;
}

static void task(void *) {
  lcd.init(); lcd.setRotation(1); lcd.setBrightness(bright);
  spr.setColorDepth(16); spr.setPsram(true);
  if (!spr.createSprite(DUI::W, DUI::H)) { Serial.println("Skärm: fick inget minne till bilden"); vTaskDelete(nullptr); return; }
  static DUI::Data d;   // stor, ligger inte på uppgiftens stack
  uint32_t t0 = millis();
  bool down = false; int32_t sx = 0, sy = 0, lx = 0, ly = 0; uint32_t st = 0;
  for (;;) {
    uint32_t now = millis(), tf = now;
    if (now - t0 < 2800 || !haveData) {   // startbilden tills data finns (minst 2,8 s)
      DUI::splash(spr, now - t0, FW_VER); spr.pushSprite(0, 0); vTaskDelay(pdMS_TO_TICKS(35)); continue;
    }
    if (xSemaphoreTake(mtx, pdMS_TO_TICKS(20)) == pdTRUE) { memcpy(&d, &snap, sizeof(d)); xSemaphoreGive(mtx); }
    d.now = now;
    // touch: svep byter sida, tryck på knappar eller vid kanterna
    int32_t x, y;
    if (lcd.getTouch(&x, &y)) { if (!down) { down = true; sx = x; sy = y; st = now; } lx = x; ly = y; }
    else if (down) {
      down = false; int dx = lx - sx, dy = ly - sy;
      if (abs(dx) > 60 && abs(dx) > abs(dy)) { page = (page + (dx < 0 ? 1 : DUI::NPAGE - 1)) % DUI::NPAGE; savePrefs(); }
      else if (now - st < 900 && abs(dx) < 25 && abs(dy) < 25) { int p0 = page; tap(lx, ly); if (page != p0) savePrefs(); }
    }
    events(d);
    DUI::drawPage(spr, d, page);
    spr.pushSprite(0, 0);
    uint32_t used = millis() - tf;
    vTaskDelay(pdMS_TO_TICKS(used < 110 ? 120 - used : 10));   // ca 8 bilder/s
  }
}

static void begin() {
  Preferences p; p.begin("disp", true); bright = p.getUChar("br", 200); DUI::night = p.getBool("night", false); page = p.getUChar("pg", 0) % DUI::NPAGE; p.end();
  mtx = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(task, "skarm", 8192, nullptr, 1, nullptr, 0);
}
}  // namespace Disp
