#include "sonar.h"

static long distF = NO_ECHO, distR = NO_ECHO;
static unsigned long lastPing = 0;
static bool pingFront = true;

static long readCm(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(3);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long us = pulseIn(echo, HIGH, 25000UL);
  return us == 0 ? NO_ECHO : (long)(us / 58);
}

void sonarBegin() {
  pinMode(TRIG_F, OUTPUT);
  pinMode(TRIG_R, OUTPUT);
  digitalWrite(TRIG_F, LOW);
  digitalWrite(TRIG_R, LOW);
  pinMode(ECHO_F, INPUT);
  pinMode(ECHO_R, INPUT);
}

// Reads one sensor per cycle so the two never hear each other's ping.
void sonarUpdate() {
  if (millis() - lastPing < PING_INTERVAL_MS) return;
  lastPing = millis();

  if (pingFront) distF = readCm(TRIG_F, ECHO_F);
  else           distR = readCm(TRIG_R, ECHO_R);
  pingFront = !pingFront;
}

long frontCm()      { return distF; }
long rearCm()       { return distR; }
bool frontBlocked() { return distF < STOP_CM; }
bool rearBlocked()  { return distR < STOP_CM; }
