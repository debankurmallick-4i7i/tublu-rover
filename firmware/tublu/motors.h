// L298N motor control.
#pragma once
#include <Arduino.h>
#include "config.h"

enum Motion { STOP, FWD, BACK, LEFT, RIGHT, SFL, SFR, SBL, SBR };

void motorsBegin();
void drive(Motion m, int speed);
