<p align="center"><img src="docs/images/banner.svg" alt="TUBLU - ESP32 4WD voice-controlled rover" width="100%"></p>

<p align="center">
  <img alt="ESP32" src="https://img.shields.io/badge/ESP32-Dev_Module-E7352C?style=for-the-badge&logo=espressif&logoColor=white">
  <img alt="Arduino" src="https://img.shields.io/badge/Arduino--ESP32-2.x_|_3.x-00878F?style=for-the-badge&logo=arduino&logoColor=white">
  <img alt="Web UI" src="https://img.shields.io/badge/Web_UI-Vanilla_JS-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black">
  <img alt="MIT" src="https://img.shields.io/badge/License-MIT-b7ff5a?style=for-the-badge">
</p>

<p align="center">
  <b>Drive it from your phone's browser. No app to install.</b><br>
  <a href="#-quick-start">Quick start</a> ·
  <a href="#-control-deck">Control deck</a> ·
  <a href="#-hardware">Hardware</a> ·
  <a href="#-safety-logic">Safety</a> ·
  <a href="docs/wiring.md">Wiring</a>
</p>

<p align="center"><img src="docs/images/rover-side.jpg" alt="TUBLU rover, side view" width="85%"></p>

## ✨ Features

| | |
|---|---|
| 🎮 **Hold-to-drive pad** | 8 directions with pivot and smooth turns; touch, mouse or keyboard |
| 🗣️ **Voice and text** | English and Bangla command words, recognised in the browser |
| 📡 **Two ways to connect** | The rover's own hotspot, or your home router |
| 🛑 **Obstacle stop** | Front and rear ultrasonic sensors, 25 cm threshold |
| 💓 **Failsafes** | Stops on a lost button release or a lost connection |
| 📊 **Live telemetry** | Distance readouts and real link status |

## 🧠 How it works

```mermaid
flowchart LR
    P["📱 Browser<br/>buttons · keys · voice"] -- "HTTP /cmd /speed" --> E["ESP32<br/>web server + safety"]
    E -- "HTTP /status" --> P
    F["Front HC-SR04"] --> E
    R["Rear HC-SR04"] --> E
    E -- "PWM + direction" --> L["L298N"]
    L --> M["4 × DC motors"]
```

## 🚀 Quick start

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the **esp32 by Espressif Systems** board package.
2. Clone or download this repository.
3. In `firmware/tublu/`, copy `secrets.example.h` to `secrets.h` and enter your Wi-Fi details.
4. Open `firmware/tublu/tublu.ino`, select **ESP32 Dev Module**, and upload.
5. Connect your phone to the rover's hotspot (the name you set, default `TUBLU-AP`) and open **http://192.168.4.1**.

To use your router instead, open the Serial Monitor at **115200 baud** and visit the printed IP.

> [!TIP]
> Lift the wheels off the ground for the first test.

### 🎙️ Enabling voice

Browsers only allow the microphone on secure pages, and the rover serves plain HTTP.
On Chrome for Android:

1. Open `chrome://flags/#unsafely-treat-insecure-origin-as-secure`
2. Add the rover's address, for example `http://192.168.4.1`
3. Enable the flag and relaunch Chrome.

This lowers browser security for that address, so remove it when you no longer need it.
Cloud speech recognition needs internet; the rover's hotspot has none. Use the router
connection, mobile data alongside the hotspot if your phone allows it, or **Offline voice**
where the browser supports it.

## 🕹️ Control deck

<p align="center">
  <img src="docs/images/deck-desktop.jpg" alt="Control deck on desktop (demo mode)" width="68%">
  <img src="docs/images/deck-mobile.jpg" alt="Control deck on mobile (demo mode)" width="27%">
</p>

> Preview it without a rover: open `web/index.html` in a browser. It runs in **demo mode** with simulated sensor values.

| Action | Keys | Voice / text examples |
|---|---|---|
| Forward | `W` `↑` | forward, go, সামনে, আগে |
| Back | `S` `↓` | back, go back, পিছনে |
| Pivot left / right | `A` `D` `←` `→` | left, right, বামে, ডানে |
| Smooth turns | `Q` `E` `Z` `C` | buttons and keys only |
| Stop | `Space` `Esc` | stop, থামো, বন্ধ |

Buttons and keys move the rover only while held. A voice or text command keeps going until
you say **stop**, an obstacle appears, or the page disconnects. Phrases containing
"don't", "not" or "না" with a command word are treated as stop.

## 🔩 Hardware

| Qty | Part |
|---|---|
| 1 | ESP32 DevKit (ESP32 Dev Module) |
| 1 | L298N dual H-bridge driver |
| 4 | DC gear motors with wheels |
| 1 | 4WD acrylic chassis |
| 2 | HC-SR04 ultrasonic sensors |
| 3 | 18650 Li-ion cells (series) |
| 2 + 2 | 1 kΩ and 2 kΩ resistors |
| 1 | Power switch, jumper wires, cable ties |

<p align="center"><img src="docs/images/circuit-diagram.png" alt="Circuit diagram" width="80%"></p>

Pin tables, power options and battery safety are in the **[wiring guide](docs/wiring.md)**.

> [!WARNING]
> Always divide the 5 V ECHO signal before it reaches the ESP32, and use a BMS with the Li-ion pack.

## 📸 Gallery

| Motor driver end | Battery end |
|---|---|
| ![View showing motor driver](docs/images/rover-rear.jpg) | ![View showing battery pack](docs/images/rover-front.jpg) |

![Side view with power bank](docs/images/rover-side-alt.jpg)

## 🛡️ Safety logic

| Situation | Response |
|---|---|
| Obstacle under 25 cm in the travel direction | Cancels the command; it does not resume by itself |
| Held button stops refreshing for 600 ms | Stop |
| No contact from the page for 2 s | Stop |
| Unknown command | Stop |

**Known limits**

- Pivot turns ignore the sensors.
- A disconnected or silent sensor reads as "clear".
- The web server has no login. Anyone on the same network can drive, so use a strong hotspot password.
- At low power the slower side in a smooth turn may stall.

## 🔌 HTTP API

| Endpoint | Purpose |
|---|---|
| `/cmd?c=forward` | Latched command: `forward` `back` `left` `right` `sfl` `sfr` `sbl` `sbr` `stop` |
| `/cmd?c=forward&hold=1` | Momentary command; repeat within 600 ms |
| `/speed?v=200` | Motor power, 0–255 |
| `/status` | `{"f":cm,"r":cm,"bf":0,"br":0}`, 999 means no echo |

## 🗂️ Project structure

```
tublu-rover/
├── firmware/tublu/     # Arduino sketch
│   ├── tublu.ino       # web routes, safety, Wi-Fi
│   ├── config.h        # pins and tuning
│   ├── motors.*        # L298N control
│   ├── sonar.*         # HC-SR04 ranging
│   └── page.h          # generated web page
├── web/index.html      # control deck source
├── tools/build_page.py # web page -> page.h
├── tests/              # desktop tests
└── docs/               # wiring guide and images
```

## 🧪 Development

Edit `web/index.html`, then regenerate the embedded page:

```bash
python3 tools/build_page.py
./tests/run.sh          # needs Python 3, Node.js and g++
```

## 🗺️ Ideas for next versions

- [ ] Detect failed sensors
- [ ] Autonomous obstacle avoidance
- [ ] Battery voltage on the dashboard
- [ ] Login for the control page

## 🏅 Robotics participation

Certificates of participation received by the author for robotics competitions.

| RoboQuest 2026 | Engineering the Future with Robotics |
|---|---|
| ![RoboQuest 2026 certificate of participation](docs/images/cert-roboquest-2026.jpg) | ![Project competition certificate of participation](docs/images/cert-future-robotics.jpg) |

## 👤 Author

**Debankur Mallick** · CSE, Narula Institute of Technology , 
**TEAM ROBOGEN RIZZLERS** · CSE, Narula Institute of Technology

## 📄 License

[MIT](LICENSE)
