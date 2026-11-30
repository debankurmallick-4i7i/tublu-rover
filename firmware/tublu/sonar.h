// Front and rear HC-SR04 ranging.
#pragma once
#include <Arduino.h>
#include "config.h"

const long NO_ECHO = 999;

void sonarBegin();
void sonarUpdate();      // call every loop()
long frontCm();
long rearCm();
bool frontBlocked();
bool rearBlocked();
