#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include <Adafruit_SH110X.h>

#define SDA_PIN 4
#define SCL_PIN 5

Adafruit_VL53L0X lox;
Adafruit_SH1106G display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!lox.begin()) {
    Serial.println("VL53L0X не найден!");
    while (1);
  }

  if (!display.begin(0x3C, true)) {
    Serial.println("OLED не найден!");
    while (1);
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);

  if (measure.RangeStatus != 4) {
    display.print(measure.RangeMilliMeter);
    display.println(" mm");
  } else {
    display.println("Out of range");
  }

  display.display();
  delay(100);
}