#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include <Adafruit_SH110X.h>
#include "manifest.h"

#define SDA_PIN     4
#define SCL_PIN     5
#define OLED_ADDR   0x3C
#define THRESHOLD   100
#define LOOP_DELAY  100
#define MAX_RETRIES 5

Adafruit_VL53L0X lox;
Adafruit_SH1106G display(128, 64, &Wire, -1);

bool sensorOk  = false;
bool displayOk = false;

enum State { IDLE, OBJECT_ACTIVE };
State currentState = IDLE;

bool initSensor() {
  for (int i = 0; i < MAX_RETRIES; i++) {
    if (lox.begin()) return true;
    delay(200);
  }
  return false;
}

bool initDisplay() {
  for (int i = 0; i < MAX_RETRIES; i++) {
    if (display.begin(OLED_ADDR, true)) return true;
    delay(200);
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  sensorOk  = initSensor();
  displayOk = initDisplay();

  if (!sensorOk)  Serial.println("[ERROR] VL53L0X init failed");
  if (!displayOk) Serial.println("[ERROR] OLED init failed");

  if (displayOk) showIdleScreen();
}

void loop() {
  static uint8_t errorStreak = 0;

  if (!sensorOk) {
    sensorOk = initSensor();
    delay(1000);
    return;
  }
  if (!displayOk) {
    displayOk = initDisplay();
    delay(1000);
    return;
  }

  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);

  if (measure.RangeStatus != 0 && measure.RangeStatus != 4) {
    errorStreak++;
    if (errorStreak >= 10) {
      sensorOk = false;
      errorStreak = 0;
    }
    delay(LOOP_DELAY);
    return;
  }
  errorStreak = 0;

  bool objectDetected = (measure.RangeStatus == 0 &&
                         measure.RangeMilliMeter < THRESHOLD);

  if (objectDetected && currentState == IDLE) {
    // объект появился — анимация + новый манифест
    currentState = OBJECT_ACTIVE;
    showManifestAnimation();
    showRandomManifest();

  } else if (!objectDetected && currentState == OBJECT_ACTIVE) {
    // объект убрали — возврат в ожидание
    currentState = IDLE;
    showIdleScreen();
  }

  delay(LOOP_DELAY);
}