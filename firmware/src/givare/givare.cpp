// ESP RX – givarbussen. Lyssnar bara, även i hårdvaran (skickar inte ens ACK – helt osynlig) och skickar alla meddelanden
// över serieporten till ESP TX/RX, som kalibrerar och skickar ut på plotterbussen.
// Ansluter som klient till ESP TX/RX:s WiFi "N2K-Kalibrator" för uppdatering över WiFi (kalibrator-givare).
//
// Kopplingar (ESP RX):  CAN-kort CTX -> GPIO17, CRX -> GPIO16
//                      GPIO25 (TX) -> ESP TX/RX GPIO26 (RX)
//                      GPIO26 (RX) <- ESP TX/RX GPIO25 (TX)   (används inte ännu, men dra den)
//                      CTX behöver inte kopplas – kortet sänder aldrig.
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

void onMsg(const tN2kMsg &m) {
  if (m.Destination != 0xFF || isManagement(m.PGN) || m.DataLen > 223) return;
  sendFrame(m.PGN, m.Source, m.Priority, m.Data, m.DataLen);
}

void setup() {
  Serial.begin(115200);
  Serial2.setTxBufferSize(4096);
  Serial2.begin(921600, SERIAL_8N1, LINK_RX, LINK_TX);

  Bus.SetN2kCANReceiveFrameBufSize(250);
  Bus.SetProductInformation("VAGA-CAL-B", 100, "N2K Kalibrator givarsida", "1.0.0", "1.0.0");
  Bus.SetMode(tNMEA2000::N2km_ListenOnly);
  Bus.EnableForward(false);
  Bus.SetMsgHandler(onMsg);
  Bus.Open();
  canHwListenOnly(true);

  WiFi.mode(WIFI_STA);
  WiFi.setHostname("kalibrator-givare");
  prefs.begin("wifi", true); apPass = prefs.getString("apPass", AP_PASS_DEFAULT); prefs.end();
  WiFi.begin(AP_SSID, apPass.c_str());
  ArduinoOTA.setHostname("kalibrator-givare");
  ArduinoOTA.setPassword(apPass.c_str());
  ArduinoOTA.begin();
  web.on("/api/info", HTTP_GET, []() {
    char b[96]; snprintf(b, sizeof(b), "{\"fw\":\"%s\",\"sent\":%lu,\"dropped\":%lu}", FW_VER, (unsigned long)sent, (unsigned long)dropped);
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
  web.on("/ota", HTTP_POST, otaDone, otaUpload);
  web.begin();
}

void loop() {
  Bus.ParseMessages();
  static uint32_t hb = 0;
  if (!MODULE_CAN->MOD.B.LOM) canHwListenOnly(true);   // om biblioteket startat om styrenheten
  if (millis() - hb > 1000) {          // livstecken så att ESP TX/RX vet att länken finns
    hb = millis();
    uint8_t hbp[20] = {0}; int hl = 4;
    if (WiFi.status() == WL_CONNECTED) { IPAddress ip = WiFi.localIP(); for (int i = 0; i < 4; i++) hbp[i] = ip[i]; }
    for (const char *v = FW_VER; *v && hl < 20; v++) hbp[hl++] = *v;
    sendFrame(0, 0, 0, hbp, hl);
    Serial.printf("skickat %u, tappat %u, WiFi %s\n", sent, dropped, WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString().c_str() : "nej");
  }
  static uint32_t wt = 0;
  if (WiFi.status() != WL_CONNECTED && millis() - wt > 15000) {
    wt = millis(); tryDefault = !tryDefault;
    WiFi.disconnect(); WiFi.begin(AP_SSID, tryDefault ? AP_PASS_DEFAULT : apPass.c_str());
  }
  ArduinoOTA.handle();
  web.handleClient();
}
