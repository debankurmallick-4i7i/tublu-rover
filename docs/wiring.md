# Wiring guide

![Circuit diagram](images/circuit-diagram.png)

## ESP32 to L298N

| ESP32 | L298N | Function |
|---|---|---|
| GPIO14 | ENA | Left speed (PWM). Remove the ENA jumper |
| GPIO27 | IN1 | Left direction |
| GPIO26 | IN2 | Left direction |
| GPIO25 | IN3 | Right direction |
| GPIO33 | IN4 | Right direction |
| GPIO32 | ENB | Right speed (PWM). Remove the ENB jumper |

Left motors (2 in parallel) go to OUT1/OUT2. Right motors (2 in parallel) go to OUT3/OUT4.

## HC-SR04 sensors

| Sensor | TRIG | ECHO (through divider) |
|---|---|---|
| Front | GPIO5 | GPIO18 |
| Rear | GPIO21 | GPIO19 |

VCC goes to 5 V, GND to common ground.

### ECHO voltage divider (required)

ECHO outputs 5 V, but ESP32 pins are rated for 3.3 V.

```
ECHO ---[ 1 kΩ ]---+--- ESP32 GPIO
                   |
                 [ 2 kΩ ]
                   |
                  GND            5 V x 2/(1+2) = 3.33 V
```

## Power

The motor battery is 3 x 18650 (11.1 V nominal) on the L298N `+12V` terminal.
All grounds must be joined.

Power the ESP32 in **one** of these ways:

| Option | ESP32 supply | L298N `+5V` to VIN |
|---|---|---|
| A (circuit diagram) | L298N 5 V regulator, jumper ON | Connected |
| B | USB power bank | **Disconnected** |

A fully charged pack is about 12.6 V, slightly above the 12 V limit usually quoted
for using the L298N on-board 5 V regulator. Check your module's rating; option B
with the 5 V jumper removed needs a separate 5 V feed for the sensors.

## Battery safety

- Use a 3S protection board (BMS) and charge with a matching charger.
- Insulate every exposed cell terminal and solder joint.
- Add a fuse and keep the power switch in the positive lead.
- Never charge damaged or hot cells.
