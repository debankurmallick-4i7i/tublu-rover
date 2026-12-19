// Minimal desktop stand-in for the Arduino API, used only by tests.
#pragma once
#include <cstdio>
#include <cstdarg>
#include <string>
#include <map>
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define CHANGE 3
#define PROGMEM
#define IRAM_ATTR
#ifndef ESP_ARDUINO_VERSION_MAJOR
#define ESP_ARDUINO_VERSION_MAJOR 3
#endif
extern unsigned long fakeMillis, fakeEchoFront, fakeEchoRear;
extern std::map<int,int> pinState, pwmState;

// ---- time
inline unsigned long millis() { return fakeMillis; }
inline void delay(unsigned long ms) { fakeMillis += ms; }
inline void delayMicroseconds(unsigned) {}
inline void pinMode(int, int) {}

// ---- HC-SR04 simulation.
// Two ways to read a sensor are supported:
//   pulseIn()                     the old blocking code
//   attachInterrupt() + micros()  the interrupt-timed code
// fakeEchoFront / fakeEchoRear is the echo pulse width in microseconds
// (10 * 58 = an obstacle at 10 cm, 0 = nothing in range).
inline std::map<int, void (*)(void)> isrMap;
struct EchoEvent { bool active; unsigned long riseUs, fallUs; bool hasFall, riseDone; };
inline std::map<int, EchoEvent> echoEv;
inline bool          overrideOn = false;
inline unsigned long overrideUs = 0;

inline void deliverEchoes() {              // fires the edges that are due by now
  const unsigned long nowUs = fakeMillis * 1000UL;
  for (auto &kv : echoEv) {
    const int pin = kv.first;
    EchoEvent &e = kv.second;
    if (!e.active) continue;
    if (!e.riseDone && e.riseUs <= nowUs) {
      pinState[pin] = 1;
      overrideOn = true; overrideUs = e.riseUs;
      if (isrMap.count(pin)) isrMap[pin]();
      overrideOn = false;
      e.riseDone = true;
    }
    if (e.riseDone && e.hasFall && e.fallUs <= nowUs) {
      pinState[pin] = 0;
      overrideOn = true; overrideUs = e.fallUs;
      if (isrMap.count(pin)) isrMap[pin]();
      overrideOn = false;
      e.active = false;
    }
  }
}
inline unsigned long micros() {
  if (overrideOn) return overrideUs;       // an interrupt handler is running
  deliverEchoes();
  return fakeMillis * 1000UL;
}
inline int  digitalRead(int p) { return pinState[p]; }
inline void attachInterrupt(int pin, void (*fn)(void), int) { isrMap[pin] = fn; }
inline int  digitalPinToInterrupt(int p) { return p; }
inline void digitalWrite(int p, int v) {
  if ((p == 5 || p == 21) && pinState[p] == HIGH && v == LOW) {   // trigger pulse ended
    const int echo = p == 5 ? 18 : 19;
    const unsigned long w = p == 5 ? fakeEchoFront : fakeEchoRear;
    const unsigned long t = fakeMillis * 1000UL;
    EchoEvent &e = echoEv[echo];
    pinState[echo] = 0;
    e.active = true; e.riseUs = t + 500; e.fallUs = t + 500 + w;
    e.hasFall = w > 0; e.riseDone = false;
  }
  pinState[p] = v;
}
inline unsigned long pulseIn(int p, int, unsigned long) { return p == 18 ? fakeEchoFront : fakeEchoRear; }

// ---- PWM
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
struct SerialStub {
  void begin(long) {}
  template<class T> void print(const T&) {}
  template<class T> void println(const T&) {}
  void println() {}
  void printf(const char *, ...) __attribute__((format(printf, 2, 3))) {}
};
extern SerialStub Serial;
