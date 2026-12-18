# Smart_Home

Multi-node **ESP8266 (NodeMCU)** Arduino IoT smart-home safety and monitoring system using **LM35** temperature, **MQ-4** combustible gas, and **PIR** motion sensors synchronized through **Firebase Realtime Database** (with optional ThingSpeak telemetry) and an **SSD1306** OLED status display.

---

## System Architecture

```mermaid
flowchart LR
    MQ4["MQ-4 Gas Sensor (A0 / D1)"] --> NODE2["Sensor Node (gaz_olcum_hareket_tespit.ino)"]
    PIR["PIR Motion Sensor (D2, 5s Hold)"] --> NODE2
    NODE2 -->|"Firebase: Gaz, Hareket"| FB["Firebase Realtime Database"]
    LM35["LM35 Temperature Sensor (A0)"] --> NODE1["Main Hub Node (akilli_ev.ino)"]
    FB -->|"Read Gaz, Hareket / Write Sicaklik"| NODE1
    NODE1 --> OLED["SSD1306 128x64 I2C OLED (0x3C)"]
    NODE1 --> ALM["Alarm Outputs (D3, D4, D6)"]
```

---

## Repository Structure

| Sketch | Role | Key Hardware & Pins |
| :--- | :--- | :--- |
| `akilli_ev/akilli_ev.ino` | **Central Alarm Hub:** Reads local LM35 temperature (`A0`), fetches remote `Gaz` and `Hareket` values from Firebase, writes `Sicaklik` back to Firebase, drives the SSD1306 OLED (`0x3C`), and activates fire (`> 27 °C`), gas leak (`>= 800`), or intruder (`== 1`) alarm modes. | ESP8266, LM35 (`A0`), SSD1306 OLED (I2C `0x3C`), Alarm/Buzzer/LED outputs (`D3`, `D4`, `D6`) |
| `gaz_olcum_hareket_tespit/gaz_olcum_hareket_tespit.ino` | **Remote Sensor Node:** Calibrates PIR for 30 s on startup, reads MQ-4 analog gas levels (`A0`) and PIR motion (`D2`) with a 5-second motion hold timer, and pushes `Gaz` and `Hareket` keys to Firebase. | ESP8266, MQ-4 (`A0`, `D1`), PIR (`D2`), onboard LED (`D4`) |
| `gaz_olcum/gaz_olcum.ino` | **Standalone MQ-4 Test:** Prints raw analog (`A0`) and digital (`D1`) gas sensor readings over Serial (`9600` baud). | ESP8266, MQ-4 |
| `PIRMotionSensor/PIRMotionSensor.ino` | **Standalone PIR Test:** Tests 30 s sensor warm-up, 5-second hold logic, and active-low onboard LED (`D4`) feedback over Serial (`9600` baud). | ESP8266, PIR (`D2`), onboard LED (`D4`) |

---

## Alarm Priority Modes (`akilli_ev.ino`)

1. **Fire Mode (`sicaklik > 27`):** Displays `!YANGIN!` on the OLED and pulses alarm pins `D3`, `D4`, and `D6`.
2. **Gas Leak Mode (`gaz >= 800`):** Displays `!GAZ! !KACAGI! !MEVCUT!` and activates alarms.
3. **Intruder Mode (`hareket == 1`):** Displays `!HIRSIZ!` and activates alarms.
4. **Normal State:** Clears `D6` and shows `Evinize Hosgeldiniz` on the OLED.

---

## Requirements & Setup

- **Arduino IDE** with **ESP8266** board package installed
- Libraries:
  - `ESP8266WiFi`
  - `FirebaseArduino`
  - `ThingSpeak`
  - `Adafruit_SSD1306` & `Adafruit_GFX`
  - `Wire` (built-in)
- Update `ssid`, `password`, `FIREBASE_HOST`, `FIREBASE_AUTH`, and ThingSpeak keys before flashing.

> **Security Note:** Avoid committing live Wi-Fi passwords, ThingSpeak API keys, or Firebase database secrets to public repositories. Rotate exposed credentials and move them into a git-ignored `secrets.h` header.
