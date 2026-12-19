#include "sonar.h"

// Non-blocking HC-SR04 ranging. A pin interrupt times the echo pulse, so
// loop() never waits for a sensor. The two sensors take turns.
//
// Filtering is deliberately lopsided for safety:
//   - a close reading blocks at once (CLOSE_CONFIRM readings, default 1)
//   - a missed echo does NOT clear an obstacle; it takes CLEAR_CONFIRM
//     clear readings in a row

struct Sensor {
  int trig, echo;

  // written by the interrupt handler
  volatile unsigned long riseUs;
  volatile unsigned long widthUs;
  volatile bool gotRise;       // ECHO went high after the trigger (module is alive)
  volatile bool done;          // a full echo pulse was measured

  // filtered result
  long dist;                   // what the rest of the code sees
  bool blocked;
  int  closeStreak, clearStreak, deadStreak;
  bool fault;

  // one-second statistics for SONAR_DEBUG
  unsigned long pings, misses, deads;
  long minCm, maxCm;
};

static Sensor sensors[2];                 // 0 = front, 1 = rear
static volatile int activeIdx = -1;       // sensor being pinged, -1 = none
static unsigned long pingStartUs = 0;
static int nextSensor = 0;

static const unsigned long MIN_ECHO_US     = 100;                       // shorter pulses are noise
static const unsigned long ECHO_TIMEOUT_US = MAX_RANGE_CM * 58UL + 1000UL;

// ---------------------------------------------------------------- interrupt
static void IRAM_ATTR handleEdge(int i) {
  Sensor &s = sensors[i];
  if (activeIdx != i) return;             // not our ping: ignore noise
  const unsigned long now = micros();
  if (digitalRead(s.echo)) {
    s.riseUs  = now;
    s.gotRise = true;
  } else if (s.gotRise) {
    const unsigned long w = now - s.riseUs;
    if (w >= MIN_ECHO_US) {               // anything shorter is a glitch
      s.widthUs = w;
      s.done    = true;
    }
  }
}
static void IRAM_ATTR isrFront() { handleEdge(0); }
static void IRAM_ATTR isrRear()  { handleEdge(1); }

// ---------------------------------------------------------------- filtering
static void record(Sensor &s, long cm, bool answered) {
  s.pings++;

  // Does the module answer at all? A working HC-SR04 raises ECHO after every
  // trigger, even when nothing is in range.
  if (!answered) {
    s.deads++;
    if (++s.deadStreak >= DEAD_PINGS && !s.fault) {
      s.fault = true;
      Serial.printf("sonar: sensor on TRIG %d / ECHO %d does not answer - check power and wiring\n",
                    s.trig, s.echo);
    }
  } else {
    s.deadStreak = 0;
    if (s.fault) {
      s.fault = false;
      Serial.printf("sonar: sensor on ECHO %d answers again\n", s.echo);
    }
  }

  if (cm == NO_ECHO) {
    s.misses++;
  } else {
    if (cm < s.minCm) s.minCm = cm;
    if (cm > s.maxCm) s.maxCm = cm;
  }

  if (cm < STOP_CM) {
    s.clearStreak = 0;
    if (++s.closeStreak >= CLOSE_CONFIRM) {
      s.blocked = true;
      s.dist    = cm;
    }
  } else {
    s.closeStreak = 0;
    if (!s.blocked) {
      s.dist = cm;
    } else if (++s.clearStreak >= CLEAR_CONFIRM) {
      s.blocked     = false;
      s.clearStreak = 0;
      s.dist        = cm;
    }
    // else: still blocked, keep showing the last close reading
  }
}

static void debugPrint() {
  static unsigned long last = 0;
  if (!SONAR_DEBUG || millis() - last < 1000) return;
  last = millis();

  const char *name[2] = {"F", "R"};
  for (int i = 0; i < 2; i++) {
    Sensor &s = sensors[i];
    Serial.printf("sonar %s: pings=%lu miss=%lu dead=%lu min=%ld max=%ld now=%ld%s\n",
                  name[i], s.pings, s.misses, s.deads, s.minCm, s.maxCm, s.dist,
                  s.blocked ? " BLOCKED" : "");
    s.pings = s.misses = s.deads = 0;
    s.minCm = NO_ECHO;
    s.maxCm = 0;
  }
}

// ---------------------------------------------------------------- pinging
static void startPing(int i) {
  Sensor &s = sensors[i];
  s.gotRise = false;
  s.done    = false;
  s.widthUs = 0;

  digitalWrite(s.trig, LOW);
  delayMicroseconds(4);
  digitalWrite(s.trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(s.trig, LOW);

  pingStartUs = micros();
  activeIdx   = i;                        // from now on the interrupt listens
}

void sonarBegin() {
  sensors[0].trig = TRIG_F;  sensors[0].echo = ECHO_F;
  sensors[1].trig = TRIG_R;  sensors[1].echo = ECHO_R;

  for (Sensor &s : sensors) {
    pinMode(s.trig, OUTPUT);
    digitalWrite(s.trig, LOW);
    pinMode(s.echo, INPUT);
    s.dist  = NO_ECHO;
    s.minCm = NO_ECHO;
    s.maxCm = 0;
  }
  attachInterrupt(digitalPinToInterrupt(ECHO_F), isrFront, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ECHO_R), isrRear,  CHANGE);
}

// Call every loop(). Finishes the ping in flight, then starts the next one.
void sonarUpdate() {
  debugPrint();
  const unsigned long now = micros();

  if (activeIdx >= 0) {
    Sensor &s = sensors[activeIdx];
    if (s.done) {
      const long cm = (long)(s.widthUs / 58);
      activeIdx = -1;
      record(s, cm <= MAX_RANGE_CM ? cm : NO_ECHO, true);
    } else if (now - pingStartUs > ECHO_TIMEOUT_US) {
      const bool alive = s.gotRise;       // ECHO rose but stayed high: nothing in range
      activeIdx = -1;
      record(s, NO_ECHO, alive);
    } else {
      return;                             // still waiting for the echo
    }
  }

  if (now - pingStartUs < PING_INTERVAL_MS * 1000UL) return;

  nextSensor ^= 1;
  startPing(nextSensor);
}

long frontCm()      { return sensors[0].dist; }
long rearCm()       { return sensors[1].dist; }
bool frontBlocked() { return sensors[0].blocked || (BLOCK_WHEN_DEAD && sensors[0].fault); }
bool rearBlocked()  { return sensors[1].blocked || (BLOCK_WHEN_DEAD && sensors[1].fault); }
bool frontFault()   { return sensors[0].fault; }
bool rearFault()    { return sensors[1].fault; }
