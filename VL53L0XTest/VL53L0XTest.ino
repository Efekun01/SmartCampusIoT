#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>
#include "driver/gpio.h"

constexpr int I2C_SDA_PIN = 8;
constexpr int I2C_SCL_PIN = 9;
constexpr int VL53L0X_XSHUT_PIN = 5;

Adafruit_VL53L0X lox;
bool wireReady = false;
bool sensorReady = false;

void resetSensor() {
  // Release any GPIO hold latched by Deep Sleep before toggling XSHUT.
  gpio_hold_dis((gpio_num_t)VL53L0X_XSHUT_PIN);
  pinMode(VL53L0X_XSHUT_PIN, OUTPUT);
  digitalWrite(VL53L0X_XSHUT_PIN, LOW);
  delay(20);
  digitalWrite(VL53L0X_XSHUT_PIN, HIGH);
  delay(50);
}

bool scanI2C() {
  bool foundTarget = false;
  int count = 0;

  Serial.println("[I2C] Scanning 0x01..0x7E...");
  for (uint8_t addr = 0x01; addr <= 0x7E; ++addr) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("[I2C] Found device at 0x%02X\n", addr);
      ++count;
      if (addr == 0x29) {
        foundTarget = true;
      }
    }
  }

  if (count == 0) {
    Serial.println("[I2C] No devices responded.");
  } else if (!foundTarget) {
    Serial.println("[I2C] VL53L0X default address 0x29 not found.");
  }
  return foundTarget;
}

bool initSensor() {
  resetSensor();
  if (!wireReady) {
    wireReady = Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(100000);
  }
  scanI2C();

  if (!lox.begin(0x29, false, &Wire)) {
    Serial.println("[VL53L0X] begin() failed.");
    return false;
  }

  Serial.println("[VL53L0X] Initialized OK.");
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("\n=== VL53L0X Diagnostic Test ===");
  Serial.printf("Pins -> SDA: GPIO %d | SCL: GPIO %d | XSHUT: GPIO %d\n",
                I2C_SDA_PIN, I2C_SCL_PIN, VL53L0X_XSHUT_PIN);
  sensorReady = initSensor();
}

void loop() {
  if (!sensorReady) {
    Serial.println("Check VIN=3V3, GND, SDA=8, SCL=9, XSHUT=5; retrying in 3s...");
    delay(3000);
    sensorReady = initSensor();
    return;
  }

  VL53L0X_RangingMeasurementData_t measure = {};
  auto err = lox.rangingTest(&measure, false);

  if (err != 0) {
    Serial.printf("[VL53L0X] I2C read error (%d)\n", (int)err);
  } else if (measure.RangeStatus == 4) {
    Serial.printf("[VL53L0X] err=0 | status=4 | OUT OF RANGE\n");
  } else {
    Serial.printf("[VL53L0X] err=0 | status=%u | distance=%u mm\n",
                  measure.RangeStatus, measure.RangeMilliMeter);
  }

  delay(500);
}
