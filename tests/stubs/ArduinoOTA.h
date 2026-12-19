#pragma once
#include "Arduino.h"
#include <functional>
typedef int ota_error_t;
struct OtaStub {
  void setHostname(const char*) {}
  void setPassword(const char*) {}
  void onStart(std::function<void()>) {}
  void onEnd(std::function<void()>) {}
  void onProgress(std::function<void(unsigned int, unsigned int)>) {}
  void onError(std::function<void(ota_error_t)>) {}
  void begin() {}
  void end() {}
  void handle() {}
};
inline OtaStub ArduinoOTA;
