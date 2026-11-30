// Minimal desktop stand-in for the Arduino API, used only by tests.
#pragma once
#include <cstdio>
#include <string>
#include <map>
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define PROGMEM
#ifndef ESP_ARDUINO_VERSION_MAJOR
#define ESP_ARDUINO_VERSION_MAJOR 3
#endif
extern unsigned long fakeMillis, fakeEchoFront, fakeEchoRear;
extern std::map<int,int> pinState, pwmState;
inline unsigned long millis() { return fakeMillis; }
inline void delay(unsigned long ms) { fakeMillis += ms; }
inline void delayMicroseconds(unsigned) {}
inline void pinMode(int, int) {}
inline void digitalWrite(int p, int v) { pinState[p] = v; }
inline unsigned long pulseIn(int p, int, unsigned long) { return p == 18 ? fakeEchoFront : fakeEchoRear; }
inline bool ledcAttach(int, int, int) { return true; }
extern std::map<int,int> channelPin;   // core 2.x writes by channel, 3.x by pin
inline void ledcSetup(int, int, int) {}
inline void ledcAttachPin(int pin, int ch) { channelPin[ch] = pin; }
inline void ledcWrite(int x, int v) {
  pwmState[ESP_ARDUINO_VERSION_MAJOR >= 3 ? x : channelPin.at(x)] = v;
}
template<class T> T constrain(T v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
struct String : std::string {
  using std::string::string;
  String() {}
  long toInt() const { return std::atol(c_str()); }
};
struct SerialStub { void begin(long) {} template<class T> void print(const T&) {} template<class T> void println(const T&) {} void println() {} };
extern SerialStub Serial;
