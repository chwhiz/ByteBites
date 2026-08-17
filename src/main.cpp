/**
 * @file main.cpp
 * @brief Core application entry point and logic for ByteBites Smart Canteen System.
 * 
 * Handles hardware drivers (I2C LCD, Servo, HC-SR04, LEDs, Buzzer), Wi-Fi setup (STA/SoftAP),
 * and REST API endpoints via ESPAsyncWebServer.
 * 
 * @author Gabriel Martin G. Guillergan (@gmguillergan)
 * @date August 3, 2026
 * @see https://github.com/gmguillergan/ByteBites
 */

#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <ArduinoJson.h>

#include "config.h"
#include "dashboard_html.h"

// ==========================================
// 1. HARDWARE & SERVER INSTANCES
// ==========================================
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, 16, 2);
Servo wasteBinServo;
AsyncWebServer server(80);

// ==========================================
// 2. STATE MANAGEMENT & TIMERS
// ==========================================
TableState tablesState[8] = {
  {1, 2, "available", 0},
  {2, 2, "available", 0},
  {3, 4, "available", 0},
  {4, 4, "available", 0},
  {5, 4, "available", 0},
  {6, 4, "available", 0},
  {7, 6, "available", 0},
  {8, 6, "available", 0}
};

SystemState currentState = STATE_IDLE;
uint8_t paxCount = 1;


// Servo Waste Bin Timers & Angles
bool isBinOpen                     = false;
bool triggeredByUltrasonic         = false;
unsigned long binOpenTime          = 0;
unsigned long ultrasonicClearedTime= 0;
uint8_t binOpenAngle               = SERVO_OPEN_ANGLE_DEFAULT;
uint8_t binClosedAngle             = SERVO_CLOSED_ANGLE_DEFAULT;

// Ultrasonic Sensor State
float currentDistanceCm              = 999.0f;
uint8_t ultrasonicThresholdCm        = ULTRASONIC_THRESHOLD_DEF;
unsigned long lastUltrasonicReadTime = 0;

// Dynamic LCD Message Display Reset Timer & 5s Rotating Idle Screens
unsigned long lcdMessageResetTime      = 0;
bool lcdNeedsReset                     = false;
unsigned long lastIdleScreenRotateTime = 0;
uint8_t idleScreenIndex                = 0; // 0 = IP/SoftAP, 1 = Project Info, 2 = Diorama Info

// ==========================================
// 3. FORWARD FUNCTION DECLARATIONS
// ==========================================
void triggerBeep(uint16_t durationMs = 80, uint16_t frequencyHz = 2000);
void beepSuccess();
void beepError();
void playBootJingle();
void playBootAnimation();

void updateLCDDisplay();
int  reserveTable(uint8_t pax);
void clearTable(uint8_t tableNum);
void openWasteBin(bool fromUltrasonic = false);
void closeWasteBin();
void updateBinState();

void setupAsyncServerEndpoints();

// Dedicated LEDC Channel 7 for Buzzer (Isolates from ESP32Servo Channels 0-3)
#define BUZZER_LEDC_CHANNEL 7

void triggerBeep(uint16_t durationMs, uint16_t frequencyHz) {
  ledcAttachPin(BUZZER_PIN, BUZZER_LEDC_CHANNEL);
  ledcWriteTone(BUZZER_LEDC_CHANNEL, frequencyHz);
  delay(durationMs);
  ledcWriteTone(BUZZER_LEDC_CHANNEL, 0);
  ledcDetachPin(BUZZER_PIN);
}

void beepSuccess() {
  triggerBeep(100, 1800);
  delay(50);
  triggerBeep(150, 2600);
}

void beepError() {
  triggerBeep(150, 800);
  delay(50);
  triggerBeep(250, 500);
}

void playBootJingle() {
  triggerBeep(120, 523);  // C5
  delay(30);
  triggerBeep(120, 659);  // E5
  delay(30);
  triggerBeep(120, 784);  // G5
  delay(30);
  triggerBeep(280, 1047); // C6
}

void playBootAnimation() {
  // Bootscreen Display: ByteBites v1.0.0 & Group #5 for CP3
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ByteBites v" + String(SYSTEM_VERSION));
  lcd.setCursor(0, 1);

  delay(1000);
  lcd.print("G5 of ICT 12-01");
  // Play "Ta-Da!" Fanfare Tone
  triggerBeep(120, 784);  // Ta- (G5)
  delay(60);
  triggerBeep(350, 1047); // Da! (C6)

  delay(2500); // Display bootscreen for 2.5 seconds
}

// ==========================================
// 5. HARDWARE CONTROL FUNCTIONS
// ==========================================
void setTableLED(uint8_t tableNum, bool state) {
  if (tableNum >= 1 && tableNum <= 8) {
    digitalWrite(TABLE_LEDS[tableNum - 1], state ? HIGH : LOW);
  }
}

void closeWasteBin() {
  wasteBinServo.write(binClosedAngle);
  isBinOpen = false;
  triggeredByUltrasonic = false;
  ultrasonicClearedTime = 0;
  Serial.printf("[SERVO] Waste bin cover closed to %d deg.\n", binClosedAngle);
}

void openWasteBin(bool fromUltrasonic) {
  if (!isBinOpen) {
    triggerBeep(80, 2200);
    wasteBinServo.write(binOpenAngle);
    isBinOpen = true;
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Waste Bin: OPEN");
    lcd.setCursor(0, 1);
    lcd.print("Auto-Closing...");

    lcdNeedsReset = true;
    lcdMessageResetTime = millis() + 3000;
    Serial.printf("[SERVO] Waste bin cover opened to %d deg.\n", binOpenAngle);
  }
  binOpenTime = millis();
  triggeredByUltrasonic = fromUltrasonic;
  if (fromUltrasonic) {
    ultrasonicClearedTime = 0;
  }
}

void updateBinState() {
  // Web triggered auto-close after 3 seconds (BIN_OPEN_DURATION)
  if (isBinOpen && !triggeredByUltrasonic && (millis() - binOpenTime >= BIN_OPEN_DURATION)) {
    closeWasteBin();
  }
}

float readUltrasonicDistanceCM() {
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // Short timeout 6000us (~1 meter max range) prevents web server thread lag if sensor is disconnected
  long duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, 6000); 
  if (duration == 0) return 999.0f;
  return (duration * 0.0343f) / 2.0f;
}

void updateUltrasonicBinControl() {
  if (millis() - lastUltrasonicReadTime >= 150) {
    lastUltrasonicReadTime = millis();
    currentDistanceCm = readUltrasonicDistanceCM();

    // If object is detected within threshold (<= 5cm), open bin cover & refresh timer
    if (currentDistanceCm > 0.0f && currentDistanceCm <= (float)ultrasonicThresholdCm) {
      openWasteBin(true);
    } 
    // If object moved away and bin was opened by Ultrasonic, wait 1 second (1000ms) before closing
    else if (isBinOpen && triggeredByUltrasonic) {
      if (ultrasonicClearedTime == 0) {
        ultrasonicClearedTime = millis();
      } else if (millis() - ultrasonicClearedTime >= 1000) { // 1 second delay
        closeWasteBin();
      }
    }
  }
}

// ==========================================
// 6. DISPLAY MANAGEMENT
// ==========================================
void updateLCDDisplay() {
  lcd.clear();
  if (currentState == STATE_IDLE) {
    if (idleScreenIndex == 0) {
      // Screen 0: Wi-Fi STA IP or SoftAP Info
      if (WiFi.status() == WL_CONNECTED) {
        lcd.setCursor(0, 0);
        lcd.print("ByteBites");
        lcd.setCursor(0, 1);
        String ipStr = WiFi.localIP().toString();
        if (ipStr.length() + 3 <= 16) {
          lcd.printf("IP:%s", ipStr.c_str());
        } else {
          lcd.print(ipStr);
        }
      } else {
        lcd.setCursor(0, 0);
        lcd.print("SSID: ByteBites");
        lcd.setCursor(0, 1);
        lcd.print(" UI: 10.12.1.5  ");
      }
    } else if (idleScreenIndex == 1) {
      // Screen 1: Project Info
      lcd.setCursor(0, 0);
      lcd.print("Project of:");
      lcd.setCursor(0, 1);
      lcd.print("Group 5 | CP3");
    } else if (idleScreenIndex == 2) {
      // Screen 2: Diorama Info
      lcd.setCursor(0, 0);
      lcd.print("Smart City");
      lcd.setCursor(0, 1);
      lcd.print("Diorama | PT #1");
    }
  } else if (currentState == STATE_SELECT_PAX) {
    lcd.setCursor(0, 0);
    lcd.printf("Select Pax: %d", paxCount);
    lcd.setCursor(0, 1);
    lcd.print("B1:Cycle B2:Conf");
  }
}

// ==========================================
// 7. TABLE RESERVATION & CLEAR ALGORITHMS
// ==========================================
int reserveTable(uint8_t pax) {
  int targetIndex = -1;

  // 1st Priority: Find available table matching or exceeding pax capacity
  for (int i = 0; i < 8; i++) {
    if (tablesState[i].status == "available" && tablesState[i].capacity >= pax) {
      targetIndex = i;
      break;
    }
  }

  // 2nd Priority: Fallback to any available table
  if (targetIndex == -1) {
    for (int i = 0; i < 8; i++) {
      if (tablesState[i].status == "available") {
        targetIndex = i;
        break;
      }
    }
  }

  if (targetIndex != -1) {
    tablesState[targetIndex].status = "occupied";
    tablesState[targetIndex].pax    = pax;
    
    digitalWrite(TABLE_LEDS[targetIndex], HIGH);
    
    uint8_t tableNum = tablesState[targetIndex].id;
    Serial.printf("[SYSTEM] Table %d reserved for %d pax (LED HIGH)\n", tableNum, pax);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.printf("Table %d Assigned!", tableNum);
    lcd.setCursor(0, 1);
    lcd.printf("Pax: %d | Enjoy!", pax);

    lcdNeedsReset = true;
    lcdMessageResetTime = millis() + 4000;
    currentState = STATE_IDLE;
    beepSuccess();
    return tableNum;
  }

  // Failed Reservation
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Reserve Failed");
  lcd.setCursor(0, 1);
  lcd.print("No Table Avail");
  
  lcdNeedsReset = true;
  lcdMessageResetTime = millis() + 3000;
  currentState = STATE_IDLE;
  beepError();
  return 0;
}

void clearTable(uint8_t tableNum) {
  if (tableNum >= 1 && tableNum <= 8) {
    uint8_t idx = tableNum - 1;
    tablesState[idx].status = "available";
    tablesState[idx].pax    = 0;

    digitalWrite(TABLE_LEDS[idx], LOW);
    Serial.printf("[SYSTEM] Table %d cleared to VACANT (LED LOW)\n", tableNum);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.printf("Table %d Cleared", tableNum);
    lcd.setCursor(0, 1);
    lcd.print("Status: Vacant");

    lcdNeedsReset = true;
    lcdMessageResetTime = millis() + 3000;
    triggerBeep(100, 1500);
  }
}

// ==========================================
// 8. ASYNC WEB SERVER ROUTING SETUP
// ==========================================
void setupAsyncServerEndpoints() {
  // 1. Serve Embedded Dashboard HTML
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", INDEX_HTML);
  });

  // 2. GET /api/status - Dynamic system status payload
  server.on("/api/status", HTTP_GET, [](AsyncWebServerRequest *request){
    JsonDocument doc;
    JsonArray array = doc["tables"].to<JsonArray>();
    
    for (int i = 0; i < 8; i++) {
      JsonObject t = array.add<JsonObject>();
      t["id"]       = tablesState[i].id;
      t["capacity"] = tablesState[i].capacity;
      t["status"]   = tablesState[i].status;
      t["pax"]      = tablesState[i].pax;
    }

    doc["bin_open"]                 = isBinOpen;
    doc["bin_open_angle"]           = binOpenAngle;
    doc["bin_closed_angle"]         = binClosedAngle;
    doc["ultrasonic_distance_cm"]   = (currentDistanceCm > 300.0f) ? -1.0f : currentDistanceCm;
    doc["ultrasonic_threshold_cm"]  = ultrasonicThresholdCm;
    doc["pax_count"]                = paxCount;

    String jsonStr;
    serializeJson(doc, jsonStr);
    request->send(200, "application/json", jsonStr);
  });

  // 3. POST /api/reserve - Accept JSON {"pax": INT}
  server.on("/api/reserve", HTTP_POST, 
    [](AsyncWebServerRequest *request){}, 
    NULL, 
    [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total){
      JsonDocument doc;
      DeserializationError err = deserializeJson(doc, data, len);
      
      int pax = 1;
      if (!err && !doc["pax"].isNull()) {
        pax = doc["pax"].as<int>();
      } else if (request->hasParam("pax")) {
        pax = request->getParam("pax")->value().toInt();
      }
      if (pax < 1) pax = 1;

      int assignedTable = reserveTable(pax);
      
      JsonDocument resDoc;
      if (assignedTable > 0) {
        resDoc["status"]         = "success";
        resDoc["assigned_table"] = assignedTable;
        resDoc["pax"]            = pax;
        resDoc["message"]        = "Table reserved successfully";
      } else {
        resDoc["status"]  = "error";
        resDoc["message"] = "No available table matching capacity";
      }

      String response;
      serializeJson(resDoc, response);
      request->send(assignedTable > 0 ? 200 : 400, "application/json", response);
    }
  );

  // Fallback GET /api/reserve?pax=X
  server.on("/api/reserve", HTTP_GET, [](AsyncWebServerRequest *request){
    int pax = 1;
    if (request->hasParam("pax")) {
      pax = request->getParam("pax")->value().toInt();
    }
    int assignedTable = reserveTable(pax);

    JsonDocument resDoc;
    if (assignedTable > 0) {
      resDoc["status"]         = "success";
      resDoc["assigned_table"] = assignedTable;
      resDoc["pax"]            = pax;
    } else {
      resDoc["status"]  = "error";
      resDoc["message"] = "No available table matching capacity";
    }

    String response;
    serializeJson(resDoc, response);
    request->send(assignedTable > 0 ? 200 : 400, "application/json", response);
  });

  // 4. GET /api/clear?table=X - Clear table status
  server.on("/api/clear", HTTP_GET, [](AsyncWebServerRequest *request){
    if (request->hasParam("table")) {
      int tableNum = request->getParam("table")->value().toInt();
      if (tableNum >= 1 && tableNum <= 8) {
        clearTable(tableNum);
        
        JsonDocument doc;
        doc["status"]        = "success";
        doc["cleared_table"] = tableNum;
        String res;
        serializeJson(doc, res);
        request->send(200, "application/json", res);
        return;
      }
    }
    request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Invalid table number\"}");
  });

  // 5. GET /api/actuator?action=X - Trigger open_bin, close_bin, toggle_lights, set_bin_angles, test_servo_angle
  server.on("/api/actuator", HTTP_GET, [](AsyncWebServerRequest *request){
    if (request->hasParam("action")) {
      String act = request->getParam("action")->value();
      if (act == "open_bin") {
        openWasteBin();
        request->send(200, "application/json", "{\"status\":\"success\",\"action\":\"open_bin\"}");
        return;
      } else if (act == "close_bin") {
        triggerBeep(60, 1500);
        wasteBinServo.write(binClosedAngle);
        isBinOpen = false;
        request->send(200, "application/json", "{\"status\":\"success\",\"action\":\"close_bin\"}");
        return;
      } else if (act == "set_bin_angles") {
        if (request->hasParam("open")) {
          int openA = request->getParam("open")->value().toInt();
          if (openA >= 0 && openA <= 180) binOpenAngle = (uint8_t)openA;
        }
        if (request->hasParam("closed")) {
          int closedA = request->getParam("closed")->value().toInt();
          if (closedA >= 0 && closedA <= 180) binClosedAngle = (uint8_t)closedA;
        }

        JsonDocument doc;
        doc["status"]           = "success";
        doc["action"]           = "set_bin_angles";
        doc["bin_open_angle"]   = binOpenAngle;
        doc["bin_closed_angle"] = binClosedAngle;
        String res;
        serializeJson(doc, res);
        request->send(200, "application/json", res);
        return;
      } else if (act == "test_servo_angle") {
        if (request->hasParam("angle")) {
          int targetAngle = request->getParam("angle")->value().toInt();
          if (targetAngle >= 0 && targetAngle <= 180) {
            wasteBinServo.write(targetAngle);
            JsonDocument doc;
            doc["status"] = "success";
            doc["action"] = "test_servo_angle";
            doc["angle"]  = targetAngle;
            String res;
            serializeJson(doc, res);
            request->send(200, "application/json", res);
            return;
          }
        }
      } else if (act == "set_ultrasonic_threshold") {
        if (request->hasParam("threshold")) {
          int thresh = request->getParam("threshold")->value().toInt();
          if (thresh >= 1 && thresh <= 50) ultrasonicThresholdCm = (uint8_t)thresh;
        }

        JsonDocument doc;
        doc["status"]                  = "success";
        doc["action"]                  = "set_ultrasonic_threshold";
        doc["ultrasonic_threshold_cm"] = ultrasonicThresholdCm;
        String res;
        serializeJson(doc, res);
        request->send(200, "application/json", res);
        return;
      }
    }
    request->send(400, "application/json", "{\"status\":\"error\",\"message\":\"Invalid action or parameter\"}");
  });

  // 6. GET /api/trigger_reservation - Trigger LCD Pax selection mode
  server.on("/api/trigger_reservation", HTTP_GET, [](AsyncWebServerRequest *request){
    currentState = STATE_SELECT_PAX;
    paxCount = 1;
    updateLCDDisplay();
    request->send(200, "application/json", "{\"status\":\"success\",\"mode\":\"pax_select\"}");
  });
}

// ==========================================
// 10. ARDUINO SETUP
// ==========================================
void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\n==================================================");
  Serial.println("[BYTEBITES] Standalone AP & Async Web Server Mode");
  Serial.println("==================================================");

  // Initialize Table Status LEDs (Default: OFF)
  for (int i = 0; i < 8; i++) {
    pinMode(TABLE_LEDS[i], OUTPUT);
    digitalWrite(TABLE_LEDS[i], LOW);
  }

  // Initialize Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  triggerBeep(100, 2000);

  // Initialize Sensors

  // Initialize HC-SR04 Ultrasonic Sensor
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // Initialize Waste Bin Servo Motor
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  wasteBinServo.setPeriodHertz(50); // Standard 50Hz Servo PWM
  wasteBinServo.attach(SERVO_BIN_PIN, 500, 2400); // 500us - 2400us min/max pulse width
  wasteBinServo.write(10); // 0 degrees = Closed

  // Initialize I2C LCD
  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();
  
  // Run Custom Bootup Animation & Musical Jingle
  playBootAnimation();

  // ==========================================
  // WIFI CONNECTION SETUP (STA with AP Fallback)
  // ==========================================
  Serial.printf("[WIFI] Attempting connection to STA: %s...\n", STA_SSID);
  WiFi.mode(WIFI_STA);
  if (strlen(STA_PASS) > 0) {
    WiFi.begin(STA_SSID, STA_PASS);
  } else {
    WiFi.begin(STA_SSID);
  }

  bool isConnected = false;
  for (int remainingSec = 10; remainingSec > 0; remainingSec--) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Connecting...");
    lcd.setCursor(0, 1);
    lcd.printf("%s (%ds)", STA_SSID, remainingSec);

    if (WiFi.status() == WL_CONNECTED) {
      isConnected = true;
      break;
    }
    delay(1000);
  }

  if (isConnected) {
    Serial.printf("[WIFI] Connected successfully to %s! IP: %s\n", STA_SSID, WiFi.localIP().toString().c_str());
    triggerBeep(100, 2000); // Beep ONCE on connection success

    // Display Connect Success and IP for 5 seconds with time enclosed in parenthesis
    for (int remainingSec = 5; remainingSec > 0; remainingSec--) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Connect Success!");
      lcd.setCursor(0, 1);
      String ipStr = WiFi.localIP().toString();
      if (ipStr.length() + 5 <= 16) {
        lcd.printf("%s (%ds)", ipStr.c_str(), remainingSec);
      } else {
        lcd.printf("IP:%s (%ds)", ipStr.c_str(), remainingSec);
      }
      delay(1000);
    }
  } else {
    Serial.println("[WIFI] Connection failed. Activating SoftAP fallback mode...");
    beepError();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Conn Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Activating AP...");
    delay(1500);

    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(local_IP, gateway, subnet);
    bool apSuccess = WiFi.softAP(AP_SSID, AP_PASS);

    if (apSuccess) {
      Serial.printf("[WIFI] SoftAP Active! SSID: %s | Pass: %s\n", AP_SSID, AP_PASS);
      Serial.printf("[WIFI] Access Point IP Address: %s\n", WiFi.softAPIP().toString().c_str());
    } else {
      Serial.println("[WIFI] SoftAP Configuration FAILED!");
    }
  }

  // Setup Async Web Server Endpoints
  setupAsyncServerEndpoints();
  server.begin();
  Serial.println("[HTTP] Async Web Server Started on Port 80.");

  // Initial LCD Update
  updateLCDDisplay();
  Serial.println("[BYTEBITES] Setup Complete. Ready for reservations.\n");
}

// ==========================================
// 11. ARDUINO MAIN LOOP
// ==========================================
void loop() {
  // Handle HC-SR04 Ultrasonic Distance Sensor & Auto-Open Trigger
  updateUltrasonicBinControl();

  // Handle Waste Bin Servo Auto-Close Timer
  updateBinState();

  // Reset LCD display after transient notification message
  if (lcdNeedsReset && millis() > lcdMessageResetTime) {
    lcdNeedsReset = false;
    if (currentState == STATE_PROCESSING) {
      currentState = STATE_IDLE;
    }
    idleScreenIndex = 0;
    lastIdleScreenRotateTime = millis();
    updateLCDDisplay();
  }

  // 5-Second Interval Rotating Idle Screen Logic
  if (currentState == STATE_IDLE && !lcdNeedsReset) {
    if (millis() - lastIdleScreenRotateTime >= 5000) {
      lastIdleScreenRotateTime = millis();
      idleScreenIndex = (idleScreenIndex + 1) % 3;
      updateLCDDisplay();
    }
  }

  delay(10);
}