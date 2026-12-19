/*
 * TUBLU - ESP32 + L298N 4WD rover with a browser control deck
 *
 * The ESP32 runs its own hotspot and also joins your router:
 *   http://192.168.4.1    (phone connected to the rover's hotspot)
 *   http://tublu.local    (phone on the same router, if mDNS works)
 *   http://<router IP>    (printed on Serial at 115200 baud)
 *
 * New code can be uploaded over Wi-Fi (OTA): in the Arduino IDE pick the
 * "tublu" network port. The first upload must still be done over USB.
 *
 * Speech recognition runs in the browser, not on the ESP32.
 *
 * Board: ESP32 Dev Module. Arduino-ESP32 core 2.x and 3.x.
 * Partition scheme must have OTA slots (the default one does).
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>

#include "config.h"
#include "motors.h"
#include "sonar.h"
#include "page.h"     // generated from web/index.html

#ifndef OTA_PASS
  #define OTA_PASS "tublu-ota"
  #warning "OTA_PASS not set in secrets.h - using a default password"
#endif

const char *HOST_NAME = "tublu";  // http://tublu.local and the OTA port name

WebServer server(80);

Motion motion = STOP;
int  speedVal = DEFAULT_SPEED;
bool holding  = false;            // true while a button/key is held
bool netOn    = false;            // mDNS + OTA are running
unsigned long lastCmd = 0, lastSeen = 0;

struct Command { const char *name; Motion motion; };
const Command COMMANDS[] = {
  {"forward", FWD}, {"back", BACK}, {"left", LEFT}, {"right", RIGHT},
  {"sfl", SFL}, {"sfr", SFR}, {"sbl", SBL}, {"sbr", SBR},
};

Motion parseMotion(const String &name) {
  for (const Command &c : COMMANDS)
    if (name == c.name) return c.motion;
  return STOP;                    // "stop" and anything unknown
}

bool isBlocked(Motion m) {
  if (m == FWD  || m == SFL || m == SFR) return frontBlocked();
  if (m == BACK || m == SBL || m == SBR) return rearBlocked();
  return false;                   // pivot turns are always allowed
}

// All safety rules live here; this is the only place that drives the motors.
void updateDrive() {
  if (motion != STOP) {
    const unsigned long now = millis();
    if (isBlocked(motion)) {
      motion = STOP;              // cancel, so it never resumes by itself
    } else if (holding && now - lastCmd > HOLD_TIMEOUT_MS) {
      motion = STOP;              // the "release" request was lost
    } else if (now - lastSeen > LINK_TIMEOUT_MS) {
      motion = STOP;
      Serial.println("link lost, stopping");
    }
  }
  drive(motion, speedVal);
}

// ---------------------------------------------------------------- routes
void handleRoot() {
  server.send_P(200, "text/html", PAGE);
}

// /cmd?c=forward          latched (voice, text)
// /cmd?c=forward&hold=1   momentary: the page re-sends it while held
void handleCmd() {
  motion  = parseMotion(server.arg("c"));
  holding = server.arg("hold") == "1";
  lastCmd = lastSeen = millis();
  updateDrive();
  server.send(200, "text/plain", "ok");
}

void handleSpeed() {
  if (server.hasArg("v")) speedVal = constrain(server.arg("v").toInt(), 0, 255);
  updateDrive();
  server.send(200, "text/plain", "ok");
}

void handleStatus() {
  lastSeen = millis();
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"f\":%ld,\"r\":%ld,\"bf\":%d,\"br\":%d}",
           frontCm(), rearCm(), frontBlocked() ? 1 : 0, rearBlocked() ? 1 : 0);
  server.send(200, "application/json", buf);
}

// ---------------------------------------------------------------- OTA
void setupOta() {
  ArduinoOTA.setHostname(HOST_NAME);
  ArduinoOTA.setPassword(OTA_PASS);

  ArduinoOTA.onStart([]() {
    motion = STOP;                // never move while the firmware is replaced
    drive(STOP, 0);
    Serial.println("OTA: update starting");
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA: done, rebooting");
  });
  ArduinoOTA.onProgress([](unsigned int done, unsigned int total) {
    static int lastPct = -1;
    const int pct = done * 100 / total;
    if (pct / 10 != lastPct / 10) Serial.printf("OTA: %d%%\n", pct);
    lastPct = pct;
  });
  ArduinoOTA.onError([](ota_error_t err) {
    drive(STOP, 0);
    Serial.printf("OTA: error %u\n", (unsigned)err);
  });
}

// ---------------------------------------------------------------- network
// Starts the .local name and OTA once the router is joined, and restarts
// them after a Wi-Fi drop. ArduinoOTA starts mDNS under HOST_NAME itself.
void updateNet() {
  const bool online = WiFi.status() == WL_CONNECTED;
  if (online && !netOn) {
    ArduinoOTA.begin();
    MDNS.addService("http", "tcp", 80);
    netOn = true;
    Serial.print("mDNS + OTA   : http://");
    Serial.print(HOST_NAME);
    Serial.println(".local");
  } else if (!online && netOn) {
    ArduinoOTA.end();
    netOn = false;
  }
}

void printNet() {
  Serial.println("--------------------------------------------");
  Serial.print("hotspot      : http://");
  Serial.println(WiFi.softAPIP());

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("on router    : http://");
    Serial.println(WiFi.localIP());
    if (netOn) {
      Serial.print("name         : http://");
      Serial.print(HOST_NAME);
      Serial.println(".local   (OTA ready)");
    }
    Serial.print("gateway      : ");
    Serial.print(WiFi.gatewayIP());
    Serial.print("   signal ");
    Serial.println(WiFi.RSSI());
  } else {
    Serial.print("router       : NOT joined (");
    Serial.print(WIFI_SSID);
    Serial.println(") - check name, password, and that it is 2.4 GHz");
  }
  Serial.println("--------------------------------------------");
}

// ---------------------------------------------------------------- main
void setup() {
  Serial.begin(115200);
  motorsBegin();
  sonarBegin();

  WiFi.mode(WIFI_AP_STA);
  WiFi.setHostname(HOST_NAME);    // name shown in the router's device list
  WiFi.softAP(AP_SSID, AP_PASS);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("joining ");
  Serial.print(WIFI_SSID);
  const unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(400);
    Serial.print('.');
  }
  Serial.println();

  setupOta();
  updateNet();
  printNet();

  server.on("/",       handleRoot);
  server.on("/cmd",    handleCmd);
  server.on("/speed",  handleSpeed);
  server.on("/status", handleStatus);
  server.begin();
}

void loop() {
  if (netOn) ArduinoOTA.handle();
  server.handleClient();
  sonarUpdate();
  updateDrive();
  updateNet();

  static unsigned long lastInfo = 0;
  if (millis() - lastInfo > 5000) {
    lastInfo = millis();
    printNet();
  }
}
