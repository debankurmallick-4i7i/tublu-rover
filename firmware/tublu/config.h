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

const unsigned long PING_INTERVAL_MS = 60;    // one sensor per interval
const unsigned long HOLD_TIMEOUT_MS  = 600;   // held button must refresh within this
const unsigned long LINK_TIMEOUT_MS  = 2000;  // voice/text commands need a live page
