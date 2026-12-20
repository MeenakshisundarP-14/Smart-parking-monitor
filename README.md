# Smart Parking & Distance Monitor (ESP32)

An ESP32-based parking slot occupancy and vehicle proximity monitor built and simulated in Wokwi as part of the GlowLogics Solutions IoT Internship. It measures vehicle distance with an HC-SR04 ultrasonic sensor, displays real-time readings on a 16×2 I2C LCD, drives status LEDs, and triggers distance-based buzzer alerts.

## Features
- Real-time ultrasonic distance sensing (`HC-SR04`) every 200 ms
- Live distance and spot status on a 16×2 I2C LCD (`0x27`)
- Three-zone visual indicator using Green, Yellow, and Red LEDs
- Non-blocking buzzer beep rate using `millis()` (silent, slow beep, fast beep)
- Out-of-range detection and Serial Monitor logging (`115200` baud)

## Threshold Logic

| Distance | LED | Buzzer | LCD Status |
| :--- | :--- | :--- | :--- |
| `> 100 cm` | Green | Off | `FREE` |
| `30 – 100 cm` | Yellow | Slow beep (150 ms / 1000 ms) | `CAUTION` |
| `≤ 30 cm` | Red | Fast beep (100 ms / 250 ms) | `STOP/FULL` |
| Out of range / timeout | All Off | Off | `OUT RANGE` |

## Hardware & Pin Mapping

| Component | Pin | ESP32 GPIO | Purpose |
| :--- | :--- | :--- | :--- |
| HC-SR04 | `VCC` / `GND` | `5V` / `GND` | Power |
| HC-SR04 | `TRIG` / `ECHO` | `GPIO 27` / `GPIO 26` | Distance measurement |
| 16×2 I2C LCD | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | I2C display (`0x27`) |
| Green LED (+220 Ω) | Anode | `GPIO 19` | `FREE` indicator |
| Yellow LED (+220 Ω) | Anode | `GPIO 18` | `CAUTION` indicator |
| Red LED (+220 Ω) | Anode | `GPIO 23` | `STOP/FULL` indicator |
| Buzzer | `+` / `-` | `GPIO 25` / `GND` | Proximity alert |

> **Hardware Note:** When wiring this on a physical ESP32 board, add a resistor voltage divider on the `ECHO` line because standard HC-SR04 modules output 5 V logic while ESP32 GPIO pins are rated for 3.3 V.

## Project Files
- `sketch.ino` — ESP32 Arduino firmware
- `diagram.json` — Wokwi circuit schematic and wiring
- `libraries.txt` — Required library (`LiquidCrystal I2C`)
- `README.md` — Project documentation

## How to Run in Wokwi
1. Open [Wokwi](https://wokwi.com/projects/483910283983100929) and create a new **ESP32** project.
2. Replace `diagram.json` and `sketch.ino` with the files from this repository.
3. Add `LiquidCrystal I2C` in the **Library Manager** (or copy `libraries.txt`).
4. Click **Start Simulation** and click the **HC-SR04** sensor to drag the distance slider across `120 cm`, `60 cm`, and `20 cm`.

## Live Simulation & Screenshots
- **Wokwi Simulation Link:** `<PASTE_YOUR_WOKWI_SHARE_LINK_HERE>`
- **Screenshots:** Add captures of `FREE`, `CAUTION`, and `STOP/FULL` states in a `screenshots/` folder.

## Author
**Meenakshisundar P**  
GlowLogics Solutions — IoT Internship Project 4
