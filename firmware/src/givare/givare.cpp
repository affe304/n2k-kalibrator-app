// ESP RX – givarbussen. Skickar alla meddelanden den hör över serieporten till ESP TX/RX, som kalibrerar och
// skickar ut på plotterbussen.
// Syns i plotterns enhetslista på givarbussen som "N2K Kalibrator givarsida" (adressanspråk, produktinfo och
// livstecken), men skickar ingen data – den kan alltså inte väljas som källa och påverkar inga värden.
// Kan kortet inte sända (t.ex. CTX inte kopplad) går det över till att bara lyssna i hårdvaran, så att datan
// fortsätter att komma fram. Då syns det inte i enhetslistan (se /api/info).
// Ansluter som klient till ESP TX/RX:s WiFi "N2K-Calibrator" (förr "N2K-Kalibrator") för uppdatering över WiFi (kalibrator-givare).
//
// Kopplingar (ESP RX):  CAN-kort CTX -> GPIO17, CRX -> GPIO16
//                      GPIO25 (TX) -> ESP TX/RX GPIO26 (RX)
//                      GPIO26 (RX) <- ESP TX/RX GPIO25 (TX)   (används inte ännu, men dra den)
//                      CTX måste vara kopplad för att kortet ska synas i plotterns enhetslista.
//                      GND <-> GND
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
#ifndef FW_VER
#define FW_VER "dev"
#endif

static const char *AP_SSID = "N2K-Calibrator";
static const char *AP_PASS_DEFAULT = "sailing1234";
// Före v1.0.64 hette nätet N2K-Kalibrator med fabrikslösen segla1234. ESP RX provar båda, så den hittar
// ESP TX/RX oavsett vilken av dem som uppdaterades först.
static const char *AP_SSID_OLD = "N2K-Kalibrator";
static const char *AP_PASS_OLD = "segla1234";
static String apPass;          // sparat lösenord (skickas hit från ESP TX/RX när det byts)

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
static bool node = true;              // syns på givarbussen som enhet (men skickar ingen data)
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
  if (Bus.ReadResetAddressChanged()) { prefs.begin("n2k", false); prefs.putUChar("addr", Bus.GetN2kSource()); prefs.end(); }
}

static uint32_t sent = 0, dropped = 0;
WebServer web(80);
static String otaErr;
static void otaUpload() {
  HTTPUpload &u = web.upload();
  if (u.status == UPLOAD_FILE_START) {
    otaErr = ""; String n = u.filename; n.toLowerCase();   // fel fil gör kortet obrukbart tills det flashas med USB
    if (n.indexOf("-hel") >= 0 || n.indexOf("devkit") >= 0 || n.indexOf("espa") >= 0 || n.indexOf("skarm") >= 0) { otaErr = "Fel fil – ESP RX ska ha givare.bin (firmware-espB-givare.bin)"; return; }
    if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) otaErr = Update.errorString();
  }
  else if (u.status == UPLOAD_FILE_WRITE) { if (!otaErr.length() && Update.write(u.buf, u.currentSize) != u.currentSize) otaErr = Update.errorString(); }
  else if (u.status == UPLOAD_FILE_END) { if (!otaErr.length() && !Update.end(true)) otaErr = Update.errorString(); }
  else if (u.status == UPLOAD_FILE_ABORTED) { if (Update.isRunning()) Update.abort(); otaErr = "avbruten"; }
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

static void sendFrame(uint32_t pgn, uint8_t src, uint8_t prio, const uint8_t *data, int len) {
  // Huvud: PGN (3 byte LE), källa, prio, reserv, längd (2 byte LE) – samma som linkPoll() i main.cpp
  uint8_t h[8] = {(uint8_t)pgn, (uint8_t)(pgn >> 8), (uint8_t)(pgn >> 16), src, prio, 0, (uint8_t)len, (uint8_t)(len >> 8)};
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

// Under uppspelning i ESP TX/RX skickas inga givardata över länken (förnyas därifrån, släpper efter angiven tid)
static uint32_t pauseUntil = 0;
static bool linkPaused() { return pauseUntil && (int32_t)(pauseUntil - millis()) > 0; }

void onMsg(const tN2kMsg &m) {
  if (linkPaused()) return;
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
  prefs.begin("n2k", true); int addr = prefs.getUChar("addr", 37); prefs.end();
  Bus.SetN2kCANReceiveFrameBufSize(250);
  Bus.SetProductInformation("VAGA-CAL-B", 100, "N2K Kalibrator givarsida", "Givarsida " GIV_VER, "Kalibrator givarsida");
  Bus.SetDeviceInformation(unique, 130, 25, 2046);
  Bus.SetMode(tNMEA2000::N2km_ListenAndNode, addr);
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
    char b[288];
    snprintf(b, sizeof(b), "{\"fw\":\"%s\",\"paused\":%s,\"sent\":%lu,\"dropped\":%lu,\"node\":%s,\"addr\":%d,\"txerr\":%u,\"why\":\"%s\"}",
             FW_VER, linkPaused() ? "true" : "false", (unsigned long)sent, (unsigned long)dropped, node ? "true" : "false", node ? (int)Bus.GetN2kSource() : -1,
             (unsigned)MODULE_CAN->TXERR.B.TXERR, hiddenWhy);
    web.send(200, "application/json", b);
  });
  web.on("/api/pause", HTTP_POST, []() {
    String b = web.arg("plain"); int i = b.indexOf("\"s\""); long sec = i < 0 ? 0 : b.substring(b.indexOf(':', i) + 1).toInt();
    if (sec < 0) sec = 0; if (sec > 120) sec = 120;
    pauseUntil = sec ? millis() + sec * 1000UL : 0;
    web.send(200, "application/json", sec ? "{\"paused\":true}" : "{\"paused\":false}");
  });
  web.on("/api/appass", HTTP_POST, []() {
    String b = web.arg("plain"); int i = b.indexOf("\"pass\""); int q1 = i < 0 ? -1 : b.indexOf('"', b.indexOf(':', i) + 1);
    int q2 = q1 < 0 ? -1 : b.indexOf('"', q1 + 1);
    String np = (q1 >= 0 && q2 > q1) ? b.substring(q1 + 1, q2) : "";
    if (np.length() < 8 || np.length() > 63) { web.send(400, "text/plain", "fel"); return; }
    prefs.begin("wifi", false); prefs.putString("apPass", np); prefs.end();
    apPass = np; web.send(200, "application/json", "{\"ok\":true}");
  });
  web.on("/ota", HTTP_POST, otaDone, otaUpload);
  web.begin();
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
    wt = millis(); static uint8_t k = 0; k = (k + 1) % 4;   // nytt namn / gammalt namn × sparat lösen / fabrikslösen
    const char *ss = k < 2 ? AP_SSID : AP_SSID_OLD;
    const char *pw = (k & 1) ? (k < 2 ? AP_PASS_DEFAULT : AP_PASS_OLD) : apPass.c_str();
    WiFi.disconnect(); WiFi.begin(ss, pw);
  }
  ArduinoOTA.handle();
  web.handleClient();
}
