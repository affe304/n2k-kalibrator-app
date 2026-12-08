// ESP RX – givarbussen. Skickar alla meddelanden den hör över serieporten till ESP TX/RX, som kalibrerar och
// skickar ut på plotterbussen.
// Syns i plotterns enhetslista på givarbussen som "N2K Kalibrator givarsida" (adressanspråk, produktinfo och
// livstecken), men skickar ingen data – den kan alltså inte väljas som källa och påverkar inga värden.
// Kan kortet inte sända (t.ex. CTX inte kopplad) går det över till att bara lyssna i hårdvaran, så att datan
// fortsätter att komma fram. Då syns det inte i enhetslistan (se /api/info).
// Ansluter som klient till ESP TX/RX:s WiFi "N2K-Kalibrator" för uppdatering över WiFi (kalibrator-givare).
//
// Kopplingar (ESP RX):  CAN-kort CTX -> GPIO17, CRX -> GPIO16
//                      GPIO25 (TX) -> ESP TX/RX GPIO26 (RX)
//                      GPIO26 (RX) <- ESP TX/RX GPIO25 (TX)   (används inte ännu, men dra den)
//                      CTX måste vara kopplad för att kortet ska synas i plotterns enhetslista.
//                      GND <-> GND
//
// Victron: när minst en Victron-enhet är inlagd i appen (Victron) lyssnar ESP RX även på Bluetooth och
// skickar enheternas värden som NMEA 2000 (se victron.h). Då syns en andra enhet, "Victron BLE-gateway",
// i plotterns enhetslista på givarbussen, och ESP TX/RX visar samma enhet på plotterbussen.
#include <Arduino.h>
#define ESP32_CAN_TX_PIN ((gpio_num_t)CAN_TX)
#define ESP32_CAN_RX_PIN ((gpio_num_t)CAN_RX)
#include <NMEA2000_esp32.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <WebServer.h>
#include <Preferences.h>
static Preferences prefs;
#include <Update.h>
#include <ArduinoJson.h>
#include "victron.h"
#ifndef FW_VER
#define FW_VER "dev"
#endif

static const char *AP_SSID = "N2K-Kalibrator";
static const char *AP_PASS_DEFAULT = "segla1234";
static String apPass;          // sparat lösenord (skickas hit från ESP TX/RX när det byts)
static bool tryDefault = false; // växlar mellan sparat och fabrikslösenord om anslutningen inte lyckas

tNMEA2000_esp32 Bus(ESP32_CAN_TX_PIN, ESP32_CAN_RX_PIN);
// Sätt CAN-styrenheten i hårdvarans lyssningsläge (SJA1000 LOM): den skickar varken data,
// kvittenser (ACK) eller felramar – helt osynlig på bussen.
static void canHwListenOnly(bool on) {
  MODULE_CAN->MOD.B.RM = 1;
  MODULE_CAN->MOD.B.LOM = on ? 1 : 0;
  MODULE_CAN->MOD.B.RM = 0;
}

// Namn i plotterns enhetslista. Plottrar visar olika fält ur produktinfon (126996), så namnet står i alla tre.
#define GIV_VER "1.1"
static bool node = true;
static bool vicOn = false;            // minst en Victron-enhet inlagd: Bluetooth på och en andra N2K-enhet
static const unsigned long VicTxPGNs[] PROGMEM = {127506L, 127507L, 127508L, 0};              // syns på givarbussen som enhet (men skickar ingen data)
static const char *hiddenWhy = "";    // varför kortet gick över till att bara lyssna
// Reserv: kortet kan inte sända. Utan detta skulle styrenheten fastna i bus-off och sluta ta emot,
// och då försvinner all givardata till ESP TX/RX.
static void goListenOnly(const char *why) {
  node = false; hiddenWhy = why;
  Bus.SetMode(tNMEA2000::N2km_ListenOnly);   // biblioteket skickar inget mer
  canHwListenOnly(true);                     // lämnar också bus-off, så att mottagningen fortsätter
  Serial.printf("Givarbussen: bara lyssna – %s\n", why);
}
static void checkNode() {
  static uint32_t errT = 0;
  // tNMEA2000_esp32 har en egen privat variabel som heter IsOpen, därför anropas bibliotekets funktion så här
  if (!node || !Bus.tNMEA2000::IsOpen() || millis() < 3000) return;
  if (MODULE_CAN->MOD.B.RM || MODULE_CAN->SR.B.BS) { goListenOnly("kan inte sända (bus-off), är CTX kopplad?"); return; }
  if (MODULE_CAN->TXERR.B.TXERR >= 128) {          // felpassiv: det kortet skickar kommer inte fram
    if (!errT) errT = millis(); else if (millis() - errT > 5000) { goListenOnly("sändfel, är CTX kopplad?"); return; }
  } else errT = 0;
  if (Bus.ReadResetAddressChanged()) {
    prefs.begin("n2k", false); prefs.putUChar("addr", Bus.GetN2kSource());
    if (vicOn) prefs.putUChar("addrV", Bus.GetN2kSource(1));
    prefs.end();
  }
}

static uint32_t sent = 0, dropped = 0;
WebServer web(80);
static String otaErr;
static void otaUpload() {
  HTTPUpload &u = web.upload();
  if (u.status == UPLOAD_FILE_START) { otaErr = ""; if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) otaErr = Update.errorString(); }
  else if (u.status == UPLOAD_FILE_WRITE) { if (!otaErr.length() && Update.write(u.buf, u.currentSize) != u.currentSize) otaErr = Update.errorString(); }
  else if (u.status == UPLOAD_FILE_END) { if (!otaErr.length() && !Update.end(true)) otaErr = Update.errorString(); }
  else if (u.status == UPLOAD_FILE_ABORTED) { Update.abort(); otaErr = "avbruten"; }
}
static void otaDone() {
  if (otaErr.length() || Update.hasError()) { web.send(500, "text/plain", otaErr.length() ? otaErr : String(Update.errorString())); return; }
  web.send(200, "text/plain", "OK"); delay(800); ESP.restart();
}

static bool isManagement(unsigned long p) {
  switch (p) { case 59392L: case 59904L: case 60160L: case 60416L: case 60928L: case 65240L:
    case 126208L: case 126464L: case 126993L: case 126996L: case 126998L: return true; }
  return false;
}

// flag (byte 5 i huvudet): 0 = hört på givarbussen, 1 = Victron-data som ESP TX/RX ska skicka från sin Victron-enhet
static void sendFrame(uint32_t pgn, uint8_t src, uint8_t prio, const uint8_t *data, int len, uint8_t flag = 0) {
  // Huvud: PGN (3 byte LE), källa, prio, flagga, längd (2 byte LE) – samma som linkPoll() i main.cpp
  uint8_t h[8] = {(uint8_t)pgn, (uint8_t)(pgn >> 8), (uint8_t)(pgn >> 16), src, prio, flag, (uint8_t)len, (uint8_t)(len >> 8)};
  if (Serial2.availableForWrite() < len + 11) { dropped++; return; }
  uint8_t ck = 0;
  for (int i = 0; i < 8; i++) ck ^= h[i];
  for (int i = 0; i < len; i++) ck ^= data[i];
  const uint8_t sync[2] = {0xA5, 0x5A};
  Serial2.write(sync, 2); Serial2.write(h, 8);
  if (len) Serial2.write(data, len);
  Serial2.write(ck);
  sent++;
}

void onMsg(const tN2kMsg &m) {
  if (m.Destination != 0xFF || isManagement(m.PGN) || m.DataLen > 223) return;
  sendFrame(m.PGN, m.Source, m.Priority, m.Data, m.DataLen);
}

void setup() {
  Serial.begin(115200);
  Serial2.setTxBufferSize(4096);
  Serial2.begin(921600, SERIAL_8N1, LINK_RX, LINK_TX);

  // Enhet på givarbussen: svarar på plotterns frågor om namn och produktinfo och skickar livstecken,
  // men inga datameddelanden (inga PGN läggs till i sändlistan).
  uint8_t mac[6]; WiFi.macAddress(mac);
  uint32_t unique = ((uint32_t)mac[3] << 16 | mac[4] << 8 | mac[5]) & 0x1FFFFF;
  prefs.begin("n2k", true); int addr = prefs.getUChar("addr", 37), addrV = prefs.getUChar("addrV", 38); prefs.end();
  vic::load(); vicOn = vic::enabledCount() > 0;
  if (vicOn) Bus.SetDeviceCount(2);                  // måste sättas före all annan enhetsinformation
  Bus.SetN2kCANReceiveFrameBufSize(250);
  Bus.SetProductInformation("VAGA-CAL-B", 100, "N2K Kalibrator givarsida", "Givarsida " GIV_VER, "Kalibrator givarsida");
  Bus.SetDeviceInformation(unique, 130, 25, 2046);
  if (vicOn) {   // egen enhet för Victron-datan: klass 35 elproduktion, funktion 170 batteri
    Bus.SetProductInformation("VAGA-VIC-B", 102, "Victron BLE-gateway", "Victron " GIV_VER, "Victron BLE-gateway", 0xff, 0xffff, 0xff, 1);
    Bus.SetDeviceInformation((unique + 1) & 0x1FFFFF, 170, 35, 2046, 4, 1);
    Bus.ExtendTransmitMessages(VicTxPGNs, 1);
  }
  Bus.SetMode(tNMEA2000::N2km_ListenAndNode, addr);
  if (vicOn) Bus.SetN2kSource(addrV, 1);
  Bus.EnableForward(false);
  Bus.SetMsgHandler(onMsg);
  Bus.Open();

  WiFi.mode(WIFI_STA);
  WiFi.setHostname("kalibrator-givare");
  prefs.begin("wifi", true); apPass = prefs.getString("apPass", AP_PASS_DEFAULT); prefs.end();
  WiFi.begin(AP_SSID, apPass.c_str());
  ArduinoOTA.setHostname("kalibrator-givare");
  ArduinoOTA.setPassword(apPass.c_str());
  ArduinoOTA.begin();
  web.on("/api/info", HTTP_GET, []() {
    char b[224];
    snprintf(b, sizeof(b), "{\"fw\":\"%s\",\"sent\":%lu,\"dropped\":%lu,\"node\":%s,\"addr\":%d,\"txerr\":%u,\"why\":\"%s\"}",
             FW_VER, (unsigned long)sent, (unsigned long)dropped, node ? "true" : "false", node ? (int)Bus.GetN2kSource() : -1,
             (unsigned)MODULE_CAN->TXERR.B.TXERR, hiddenWhy);
    web.send(200, "application/json", b);
  });
  web.on("/api/appass", HTTP_POST, []() {
    String b = web.arg("plain"); int i = b.indexOf("\"pass\""); int q1 = i < 0 ? -1 : b.indexOf('"', b.indexOf(':', i) + 1);
    int q2 = q1 < 0 ? -1 : b.indexOf('"', q1 + 1);
    String np = (q1 >= 0 && q2 > q1) ? b.substring(q1 + 1, q2) : "";
    if (np.length() < 8 || np.length() > 63) { web.send(400, "text/plain", "fel"); return; }
    prefs.begin("wifi", false); prefs.putString("apPass", np); prefs.end();
    apPass = np; web.send(200, "application/json", "{\"ok\":true}");
  });
  // Victron-enheter: läses och sparas här, appen når det via ESP TX/RX (/api/victron)
  web.on("/api/victron", HTTP_GET, []() {
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json", vic::statusJson(vicOn && node ? (int)Bus.GetN2kSource(1) : -1));
  });
  web.on("/api/victron", HTTP_POST, []() {
    JsonDocument d;
    if (deserializeJson(d, web.arg("plain"))) { web.send(400, "text/plain", "Felaktig JSON"); return; }
    JsonArray a = d["devs"].as<JsonArray>();
    if (a.isNull() || a.size() > vic::MAX) { web.send(400, "text/plain", "Högst 8 Victron-enheter"); return; }
    vic::Cfg n[vic::MAX]; int k = 0;
    for (JsonObject o : a) {
      vic::Cfg &c = n[k];
      if (!vic::parseHex(o["mac"] | "", c.mac, 6)) { web.send(400, "text/plain", "MAC-adressen ska vara 12 tecken (0–9, A–F)"); return; }
      if (!vic::parseHex(o["key"] | "", c.key, 16)) { web.send(400, "text/plain", "Nyckeln ska vara 32 tecken (0–9, A–F)"); return; }
      for (int j = 0; j < k; j++) if (!memcmp(n[j].mac, c.mac, 6)) { web.send(400, "text/plain", "Samma MAC-adress finns två gånger"); return; }
      strlcpy(c.name, o["name"] | "", sizeof(c.name));
      int inst = o["inst"] | 0; c.inst = inst < 0 ? 0 : (inst > 252 ? 252 : inst);
      c.en = o["en"] | true;
      k++;
    }
    memcpy(vic::cfg, n, sizeof(n)); vic::cnt = k; vic::save();
    char b[64]; snprintf(b, sizeof(b), "{\"ok\":true,\"enabled\":%d}", vic::enabledCount());
    web.send(200, "application/json", b);
    delay(600); ESP.restart();   // Bluetooth och N2K-enheten startas om med de nya inställningarna
  });
  web.on("/ota", HTTP_POST, otaDone, otaUpload);
  web.begin();
  vic::begin();
}

// En gång per sekund: varje Victron-enhet med färsk data (under 5 s gammal) skickas som NMEA 2000 – på
// givarbussen från Victron-enheten (om kortet får sända) och till ESP TX/RX som skickar ut på plotterbussen.
static void vicTick() {
  if (!vicOn) return;
  vic::loop();
  static uint32_t t = 0; uint32_t now = millis();
  if (now - t < 1000) return;
  t = now;
  for (int i = 0; i < vic::cnt; i++) {
    if (!vic::cfg[i].en) continue;
    vic::St s; portENTER_CRITICAL(&vic::mux); s = vic::st[i]; portEXIT_CRITICAL(&vic::mux);
    if (!s.t || now - s.t > 5000) continue;
    int nsent = 0;
    vic::buildPgns(i, s, [&](tN2kMsg &m) {
      if (node) Bus.SendMsg(m, 1);
      sendFrame(m.PGN, Bus.GetN2kSource(1), m.Priority, m.Data, m.DataLen, 1);
      nsent++;
    });
    portENTER_CRITICAL(&vic::mux); vic::st[i].sentN += nsent; vic::st[i].sentT = now; portEXIT_CRITICAL(&vic::mux);
  }
}

void loop() {
  Bus.ParseMessages();
  static uint32_t hb = 0;
  if (node) checkNode();
  else if (!MODULE_CAN->MOD.B.LOM) canHwListenOnly(true);   // reservläget: om biblioteket startat om styrenheten
  if (millis() - hb > 1000) {          // livstecken så att ESP TX/RX vet att länken finns
    hb = millis();
    uint8_t hbp[20] = {0}; int hl = 4;
    if (WiFi.status() == WL_CONNECTED) { IPAddress ip = WiFi.localIP(); for (int i = 0; i < 4; i++) hbp[i] = ip[i]; }
    for (const char *v = FW_VER; *v && hl < 20; v++) hbp[hl++] = *v;
    sendFrame(0, 0, 0, hbp, hl);
    Serial.printf("skickat %u, tappat %u, WiFi %s, %s\n", sent, dropped, WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString().c_str() : "nej",
                  node ? "syns i enhetslistan" : "bara lyssna");
  }
  static uint32_t wt = 0;
  if (WiFi.status() != WL_CONNECTED && millis() - wt > 15000) {
    wt = millis(); tryDefault = !tryDefault;
    WiFi.disconnect(); WiFi.begin(AP_SSID, tryDefault ? AP_PASS_DEFAULT : apPass.c_str());
  }
  ArduinoOTA.handle();
  web.handleClient();
  vicTick();
}
