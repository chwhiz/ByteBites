# ByteBites 🍱 — Smart Canteen & Waste Management System

![ESP32](https://img.shields.io/badge/Hardware-ESP32--S-blue?style=for-the-badge&logo=espressif)
![PlatformIO](https://img.shields.io/badge/Toolchain-PlatformIO-orange?style=for-the-badge&logo=platformio)
![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

**ByteBites** is an IoT-powered Smart Canteen System built on the ESP32-S platform. It provides automated canteen table seating reservation, real-time LED status indicators, a touchless ultrasonic-assisted smart waste bin, an interactive 16x2 LCD interface, and a modern embedded web control dashboard.

---

## Key Features

- **Smart Table Management**:
  - Monitors **8 individual canteen tables** with varying seat capacities (2-seater, 4-seater, 6-seater).
  - Real-time physical **LED status indicators** for each table (ON = Occupied, OFF = Available).
  - Remote table booking and vacating via Web Dashboard or hardware interface.

- **Touchless Smart Waste Bin**:
  - Automated cover opening driven by an **HC-SR04 Ultrasonic Distance Sensor** ($\le 5\text{ cm}$ threshold).
  - Automatic servo-driven closure timer (3 seconds delay).
  - Manual override trigger available via the Web Dashboard.

- **Embedded Web Control Dashboard**:
  - Built with **ESPAsyncWebServer** and **AsyncTCP**.
  - Modern, responsive dark-themed dashboard served directly from ESP32 Flash memory (`PROGMEM`).
  - Real-time JSON API polling (`/api/status`) for instant UI synchronization without page reloads.

- **Interactive 16x2 LCD & Audio Feedback**:
  - Rotating 5-second idle screens displaying Network IP, Project Info, and Diorama Info.
  - Onboard tactile button pax selection mode.
  - Dedicated PWM audio buzzer feedback with custom boot jingles and action sound effects.

- **Dual Network Connectivity**:
  - Wi-Fi Station (STA) mode with automatic fallback to standalone Access Point (SoftAP `ByteBites` @ `10.12.1.5`).

---

## Hardware Pinout & Wiring Configuration

### 1. I2C LCD (16x2 Display)
| Component | ESP32 Pin | Details |
| :--- | :--- | :--- |
| **SDA** | `GPIO 21` | I2C Data |
| **SCL** | `GPIO 22` | I2C Clock |
| **Address** | `0x27` | Standard LiquidCrystal I2C |

### 2. Table Status LEDs (8 Tables)
| Table # | Capacity | ESP32 GPIO Pin |
| :---: | :---: | :---: |
| **Table 1** | 2 Pax | `GPIO 14` |
| **Table 2** | 2 Pax | `GPIO 18` |
| **Table 3** | 4 Pax | `GPIO 27` |
| **Table 4** | 4 Pax | `GPIO 26` |
| **Table 5** | 4 Pax | `GPIO 25` |
| **Table 6** | 4 Pax | `GPIO 32` |
| **Table 7** | 6 Pax | `GPIO 33` |
| **Table 8** | 6 Pax | `GPIO 17` |

### 3. Actuators & Sensors
| Device | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **Servo Motor** | `GPIO 13` | Waste Bin Cover Servo PWM |
| **Buzzer** | `GPIO 19` | Audio Tone Generator (LEDC Channel 7) |
| **Ultrasonic Trigger** | `GPIO 23` | HC-SR04 Trig Pin |
| **Ultrasonic Echo** | `GPIO 4` | HC-SR04 Echo Pin |

---

## REST API Endpoints

The embedded web server exposes several JSON endpoints:

| Endpoint | Method | Description |
| :--- | :---: | :--- |
| `/api/status` | `GET` | Returns full system state (tables status, bin state, distance reading). |
| `/api/reserve` | `POST` | Reserve best fit available table based on requested `pax` count. |
| `/api/clear_table` | `POST` | Vacate specified `table_id`. |
| `/api/open_bin` | `POST` | Manually open the smart waste bin cover. |
| `/api/config` | `POST` | Update ultrasonic distance trigger threshold dynamically. |
| `/api/trigger_reservation` | `GET` | Trigger manual pax selection mode on hardware LCD. |

---

## Installation & Build Guide

### Prerequisites
- [VS Code](https://code.visualstudio.com/) with the [PlatformIO IDE Extension](https://platformio.org/).
- ESP32-S (38-pin) Development Board.

### Setup Steps
1. **Clone Repository**:
   ```bash
   git clone https://github.com/gmguillergan/ByteBites.git
   cd ByteBites
   ```

2. **Open in PlatformIO**:
   Open the project folder in VS Code. PlatformIO will automatically install required libraries:
   - `ESPAsyncWebServer`
   - `AsyncTCP`
   - `LiquidCrystal_I2C`
   - `ESP32Servo`
   - `ArduinoJson` v7

3. **Configure Wi-Fi (Optional)**:
   Edit `include/config.h` to set your local Wi-Fi SSID and password:
   ```cpp
   const char* STA_SSID = "YOUR_WIFI_SSID";
   const char* STA_PASS = "YOUR_WIFI_PASSWORD";
   ```

4. **Build & Upload**:
   - Connect your ESP32 via USB.
   - Click **PlatformIO: Upload** or run in terminal:
     ```bash
     pio run --target upload
     ```
   - Open Serial Monitor at **115200 baud**.

---

## Directory Structure

```text
ByteBites/
├── include/
│   ├── config.h          # Hardware pinout & system constants configuration
│   └── dashboard_html.h  # Embedded dark-mode web dashboard HTML/CSS/JS
├── src/
│   └── main.cpp          # Main ESP32 application logic & web server routes
├── platformio.ini        # PlatformIO environment configuration & library dependencies
└── README.md             # Project documentation
```

---

## 👥 Team Members & Project Roles

**Section**: ICT 12-01  
**Group**: Group 5 (Performance Task #1 — Smart City Diorama Project)

| Member Name | Project Role |
| :--- | :--- |
| [**Gabriel Martin G. Guillergan**](https://github.com/gmguillergan) | Project Manager / Technology Specialist |
| **Ribhecca Brielle J. Azares** | Documentation Leader |
| **Jazmine Iris A. Bobon** | Quality Assurance Officer |
| **Keno C. Cabayacruz** | Assistant Builder / Logistics |
| **Kyle F. Canare** | Materials Manager |
| **Nicolas Angelo S. Delluta** | System Designer |
| **Brent Yvoh F. Edic** | Builder / Engineer |
| **Andrei John B. Pernites** | Presenter |

---

## License
This project is open-source under the [MIT License](LICENSE).
