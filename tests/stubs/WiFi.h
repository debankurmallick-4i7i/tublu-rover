#pragma once
#include "Arduino.h"
#define WIFI_AP_STA 3
#define WL_CONNECTED 3
struct WiFiStub {
  void mode(int) {} void softAP(const char*, const char*) {} void setAutoReconnect(bool) {}
  void setHostname(const char*) {}
  void begin(const char*, const char*) {} int status() { return WL_CONNECTED; }
  const char* softAPIP() { return "192.168.4.1"; } const char* localIP() { return "0.0.0.0"; }
  const char* gatewayIP() { return "0.0.0.0"; } int RSSI() { return -50; }
};
extern WiFiStub WiFi;
