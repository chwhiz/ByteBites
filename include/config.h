/**
 * @file config.h
 * @brief Hardware pinouts, system timing, network configurations, and state definitions for ByteBites.
 * 
 * @author Gabriel Martin G. Guillergan (@gmguillergan)
 * @date August 3, 2026
 * @see https://github.com/gmguillergan/ByteBites
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <IPAddress.h>

// ==========================================
// 1. PIN CONFIGURATION (ESP32-S 38-Pin Board)
// ==========================================
// System Version & Info
#define SYSTEM_VERSION   "1.0.0"

// I2C LCD (16x2)
#define LCD_SDA_PIN      21
#define LCD_SCL_PIN      22
#define LCD_I2C_ADDR     0x27


// 8 Table Status LEDs (Odd: 14, 27, 25, 33 | Even: 18, 26, 32, 17)
const uint8_t TABLE_LEDS[8] = {14, 18, 27, 26, 25, 32, 33, 17};

// Actuators & Sensors
#define SERVO_BIN_PIN                13
#define BUZZER_PIN                   19
#define ULTRASONIC_TRIG_PIN          23 // Trigger output pin
#define ULTRASONIC_ECHO_PIN          4  // Echo input pin
#define SERVO_OPEN_ANGLE_DEFAULT     90
#define SERVO_CLOSED_ANGLE_DEFAULT   10
#define ULTRASONIC_THRESHOLD_DEF     5  // 5 cm default trigger distance

// ==========================================
// 2. TIMING & TIMERS
// ==========================================
const unsigned long DEBOUNCE_DELAY    = 250;  // ms
const unsigned long BIN_OPEN_DURATION = 3000; // 3 seconds auto-close

// ==========================================
// 3. NETWORK CONFIGURATION
// ==========================================
const char* STA_SSID = "Gabiran_IoT";
const char* STA_PASS = "IoTVLAN30"; // Add password if required

const char* AP_SSID  = "ByteBites";
const char* AP_PASS  = "Group5ofICT12-01";

const IPAddress local_IP(10, 12, 1, 5);
const IPAddress gateway(10, 12, 1, 5);
const IPAddress subnet(255, 255, 255, 0);

// ==========================================
// 4. DATA STRUCTURES & STATE MANAGEMENT
// ==========================================
struct TableState {
  uint8_t id;
  uint8_t capacity;
  String status; // "available" or "occupied"
  uint8_t pax;
};

enum SystemState {
  STATE_IDLE,
  STATE_SELECT_PAX,
  STATE_PROCESSING
};

#endif // CONFIG_H
