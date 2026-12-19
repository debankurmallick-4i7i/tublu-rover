// Pins and tuning values. Change hardware settings here only.
#pragma once

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets.example.h"
  #warning "secrets.h not found - using placeholder Wi-Fi settings"
#endif

// L298N motor driver
const int ENA = 14;   // left speed (PWM)
const int IN1 = 27;   // left direction
const int IN2 = 26;
const int IN3 = 25;   // right direction
const int IN4 = 33;
const int ENB = 32;   // right speed (PWM)

// HC-SR04 sensors (ECHO must go through a voltage divider)
const int TRIG_F = 5,  ECHO_F = 18;
const int TRIG_R = 21, ECHO_R = 19;

// Behaviour
const int STOP_CM       = 25;    // obstacle stop distance
const int DEFAULT_SPEED = 200;   // 0-255
const int TURN_FLOOR    = 170;   // minimum PWM for pivot turns

// Smooth (arc) turns: slow side = SMOOTH_PERCENT % of the fast side.
// Try 50-70. Lower = sharper turn, higher = gentler drift.
const int SMOOTH_PERCENT    = 60;
// Fast side never goes below this, so the slow side
// (170 * 60% = 102) always stays above the motor stall point.
const int SMOOTH_FAST_FLOOR = 170;

// Distance sensors
// Gap between two pings. The sensors take turns, so each one is read every
// 2 x this. Keep it between 20 and 60 (below 20 a sensor can be re-triggered
// while its last echo pulse is still running).
const unsigned long PING_INTERVAL_MS = 30;
const int  MAX_RANGE_CM    = 200;    // farther than this counts as "clear"
const int  CLOSE_CONFIRM   = 1;      // close readings in a row before blocking (1 = fastest)
const int  CLEAR_CONFIRM   = 3;      // clear readings in a row before unblocking
const int  DEAD_PINGS      = 6;      // pings with no answer at all before a sensor is called dead
const bool BLOCK_WHEN_DEAD = false;  // true: a dead sensor counts as an obstacle
const bool SONAR_DEBUG     = false;  // true: print sensor statistics once a second on Serial

const unsigned long HOLD_TIMEOUT_MS  = 600;   // held button must refresh within this
const unsigned long LINK_TIMEOUT_MS  = 2000;  // voice/text commands need a live page
