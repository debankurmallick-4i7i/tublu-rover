// Runs the real sketch on a desktop and checks the safety rules.
#include "Arduino.h"
#include "WiFi.h"
unsigned long fakeMillis = 1000, fakeEchoFront = 0, fakeEchoRear = 0;
std::map<int,int> pinState, pwmState, channelPin;
SerialStub Serial;
WiFiStub WiFi;
#include "../firmware/tublu/tublu.ino"
#include <cassert>

static void run(unsigned long ms) { for (unsigned long i = 0; i < ms; i += 10) { fakeMillis += 10; loop(); } }
static void cmd(const char *c, bool hold = false) {
  server.args.clear(); server.args["c"] = c; if (hold) server.args["hold"] = "1"; handleCmd();
}
static bool moving() { return pwmState[ENA] > 0 || pwmState[ENB] > 0; }

int main() {
  setup(); run(300);
  assert(!moving());

  cmd("forward"); assert(moving());
  assert(pinState[IN2] == 1 && pinState[IN4] == 1);       // forward polarity unchanged
  cmd("left"); assert(pinState[IN1] == 1 && pinState[IN4] == 1);
  cmd("stop"); assert(!moving());
  cmd("nonsense"); assert(!moving());

  // held command stops if refreshes stop, even while status polling continues
  cmd("forward", true);
  for (int i = 0; i < 10; i++) { run(100); handleStatus(); }
  assert(!moving());
  // held command keeps going while refreshed
  for (int i = 0; i < 10; i++) { cmd("forward", true); run(200); assert(moving()); }
  cmd("stop");

  // latched command lives with the heartbeat, dies without it
  cmd("forward");
  for (int i = 0; i < 20; i++) { run(300); handleStatus(); assert(moving()); }
  run(2100); assert(!moving());

  // obstacle cancels and does not auto-resume
  cmd("forward"); fakeEchoFront = 10 * 58; run(300); assert(!moving());
  fakeEchoFront = 0; handleStatus(); run(300); assert(!moving());
  // front obstacle still allows reverse and pivot
  fakeEchoFront = 10 * 58; run(300);
  cmd("back"); assert(moving()); cmd("right"); assert(moving());
  cmd("sfl"); assert(!moving());
  fakeEchoFront = 0; fakeEchoRear = 10 * 58; run(300);
  cmd("back"); assert(!moving()); cmd("forward"); assert(moving());

  // one missed echo must not make an obstacle vanish; a real clear takes a few readings
  cmd("stop"); fakeEchoRear = 0;
  fakeEchoFront = 10 * 58; run(300); assert(frontBlocked());
  fakeEchoFront = 0; run(70);  assert(frontBlocked());
  run(400); assert(!frontBlocked());

  server.args.clear(); server.args["v"] = "999"; handleSpeed(); assert(speedVal == 255);
  server.args.clear(); handleSpeed(); assert(speedVal == 255);
  std::puts("firmware safety tests passed");
}
