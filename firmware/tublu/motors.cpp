#include "motors.h"

// Arduino-ESP32 core 3.x changed the LEDC (PWM) API; support both.
#if ESP_ARDUINO_VERSION_MAJOR >= 3
static void pwmAttach(int pin)          { ledcAttach(pin, 1000, 8); }
static void pwmWrite(int pin, int duty) { ledcWrite(pin, duty); }
#else
static int  channelFor(int pin)         { return pin == ENA ? 0 : 1; }
static void pwmAttach(int pin)          { ledcSetup(channelFor(pin), 1000, 8);
                                          ledcAttachPin(pin, channelFor(pin)); }
static void pwmWrite(int pin, int duty) { ledcWrite(channelFor(pin), duty); }
#endif

// dir: +1 / -1 / 0. With this wiring, -1 drives the rover forward.
static void side(int en, int inA, int inB, int dir, int pwm) {
  digitalWrite(inA, dir > 0);
  digitalWrite(inB, dir < 0);
  pwmWrite(en, dir == 0 ? 0 : pwm);
}

static void sides(int leftDir, int leftPwm, int rightDir, int rightPwm) {
  side(ENA, IN1, IN2, leftDir, leftPwm);
  side(ENB, IN3, IN4, rightDir, rightPwm);
}

void motorsBegin() {
  const int pins[] = {IN1, IN2, IN3, IN4};
  for (int p : pins) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }
  pwmAttach(ENA);
  pwmAttach(ENB);
  drive(STOP, 0);
}

void drive(Motion m, int speed) {
  const int turn = speed > TURN_FLOOR ? speed : TURN_FLOOR;

  // Smooth turns: fast side has a floor, slow side is a fixed ratio of it
  int fast = speed > SMOOTH_FAST_FLOOR ? speed : SMOOTH_FAST_FLOOR;
  if (fast > 255) fast = 255;
  const int slow = fast * SMOOTH_PERCENT / 100;

  switch (m) {
    case FWD:   sides(-1, speed, -1, speed); break;
    case BACK:  sides( 1, speed,  1, speed); break;
    // Pivot turns: sides run in opposite directions
    case LEFT:  sides( 1, turn,  -1, turn);  break;
    case RIGHT: sides(-1, turn,   1, turn);  break;
    // Smooth turns: same direction, different speeds
    case SFL:   sides(-1, slow,  -1, fast);  break;
    case SFR:   sides(-1, fast,  -1, slow);  break;
    case SBL:   sides( 1, slow,   1, fast);  break;
    case SBR:   sides( 1, fast,   1, slow);  break;
    default:    sides( 0, 0,      0, 0);     break;
  }
}
