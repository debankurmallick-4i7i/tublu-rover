// Front and rear HC-SR04 ranging (non-blocking, echo timed by interrupt).
#pragma once
#include <Arduino.h>
#include "config.h"

const long NO_ECHO = 999;   // nothing within MAX_RANGE_CM

void sonarBegin();
void sonarUpdate();      // call every loop(); never waits for a sensor
long frontCm();
long rearCm();
bool frontBlocked();
bool rearBlocked();
bool frontFault();       // true while the sensor does not answer at all
bool rearFault();
