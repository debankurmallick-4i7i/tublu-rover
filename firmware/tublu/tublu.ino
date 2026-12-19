/*
 * TUBLU - ESP32 + L298N 4WD rover with a browser control deck
 *
 * The ESP32 runs its own hotspot and also joins your router:
 *   http://192.168.4.1    (phone connected to the rover's hotspot)
 *   http://tublu.local    (phone on the same router, if mDNS works)
 *   http://<router IP>    (printed on Serial at 115200 baud)
 *
 * Speech recognition runs in the browser, not on the ESP32.
 *
 * Board: ESP32 Dev Module. Arduino-ESP32 core 2.x and 3.x.
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

#include "config.h"
#include "motors.h"
#include "sonar.h"
#include "page.h"     // generated from web/index.html

const char *HOST_NAME = "tublu";  // reachable as http://tublu.local

WebServer server(80);

Motion motion = STOP;
int  speedVal = DEFAULT_SPEED;
bool holding  = false;            // true while a button/key is held
bool mdnsOn   = false;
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

// ---------------------------------------------------------------- network
// Keeps the .local name alive: starts it once the router is joined,
// and restarts it after a Wi-Fi drop.
void updateMdns() {
  const bool online = WiFi.status() == WL_CONNECTED;
  if (online && !mdnsOn) {
    if (MDNS.begin(HOST_NAME)) {
      MDNS.addService("http", "tcp", 80);
      mdnsOn = true;
      Serial.print("mDNS         : http://");
      Serial.print(HOST_NAME);
      Serial.println(".local");
    }
  } else if (!online && mdnsOn) {
    MDNS.end();
    mdnsOn = false;
  }
}

void printNet() {
  Serial.println("--------------------------------------------");
  Serial.print("hotspot      : http://");
  Serial.println(WiFi.softAPIP());

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("on router    : http://");
    Serial.println(WiFi.localIP());
    if (mdnsOn) {
      Serial.print("name         : http://");
      Serial.print(HOST_NAME);
      Serial.println(".local");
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

  updateMdns();
  printNet();

  server.on("/",       handleRoot);
  server.on("/cmd",    handleCmd);
  server.on("/speed",  handleSpeed);
  server.on("/status", handleStatus);
  server.begin();
}

void loop() {
  server.handleClient();
  sonarUpdate();
  updateDrive();
  updateMdns();

  static unsigned long lastInfo = 0;
  if (millis() - lastInfo > 5000) {
    lastInfo = millis();
    printNet();
  }
}
