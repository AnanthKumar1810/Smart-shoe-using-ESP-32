/*
 * Smart Shoe using ESP32 + MPU6050 + FSR + Blynk
 *
 * Hardware:
 *   ESP32
 *   MPU6050 (I2C)
 *   FSR + fixed resistor voltage divider
 *
 * Connections:
 *   MPU6050 VCC -> 3.3V
 *   MPU6050 GND -> GND
 *   MPU6050 SDA -> GPIO 21
 *   MPU6050 SCL -> GPIO 22
 *
 *   FSR voltage divider output -> GPIO 34 (ADC)
 *
 * Blynk virtual pins:
 *   V0 -> Step count
 *   V1 -> Estimated calories
 *   V2 -> Shoe/foot presence LED
 *
 * Blynk event:
 *   step_count_notification
 *
 * Credentials are kept in secrets.h and should NOT be committed to GitHub.
 */

#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include "secrets.h"
#include <BlynkSimpleEsp32.h>

BlynkTimer timer;

const uint8_t MPU_ADDR = 0x68;
const uint8_t FSR_PIN = 34;

// Adjust this after observing your FSR readings.
const int FSR_THRESHOLD = 500;

// Adjust this after observing acceleration during walking.
const float STEP_THRESHOLD = 3000.0f;

// MPU6050 raw acceleration values
int16_t AcX = 0;
int16_t AcY = 0;
int16_t AcZ = 0;

float previousAccelerationMagnitude = 0.0f;

int stepCount = 0;
float caloriesBurned = 0.0f;

bool presenceDetected = false;
int lastNotificationStep = -1;

void wakeMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);  // Power Management 1 register
  Wire.write(0x00);  // Wake the MPU6050
  Wire.endTransmission(true);
}

bool readMPU6050() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);  // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  uint8_t bytesRequested = 14;
  uint8_t bytesReceived = Wire.requestFrom(MPU_ADDR, bytesRequested, true);

  if (bytesReceived != bytesRequested) {
    return false;
  }

  // Consume the high byte before the low byte on every compiler.
  auto readAxis = []() -> int16_t {
    const uint16_t high = Wire.read();
    const uint16_t low = Wire.read();
    return static_cast<int16_t>((high << 8) | low);
  };
  AcX = readAxis();
  AcY = readAxis();
  AcZ = readAxis();

  // Temperature and gyro registers are read and discarded.
  Wire.read();
  Wire.read();
  Wire.read();
  Wire.read();
  Wire.read();
  Wire.read();
  Wire.read();
  Wire.read();

  return true;
}

void detectStep() {
  float accelerationMagnitude =
      sqrt(
          (float)AcX * AcX +
          (float)AcY * AcY +
          (float)AcZ * AcZ
      );

  // Skip the very first comparison so startup does not create a false step.
  if (previousAccelerationMagnitude > 0.0f) {
    float accelerationChange =
        fabs(accelerationMagnitude - previousAccelerationMagnitude);

    if (accelerationChange > STEP_THRESHOLD) {
      stepCount++;
      caloriesBurned = 0.04f * stepCount;

      Serial.print("Step detected. Step Count: ");
      Serial.println(stepCount);

      // Notify once per 5-step milestone.
      if (stepCount % 5 == 0 && stepCount != lastNotificationStep) {
        Blynk.logEvent(
            "step_count_notification",
            String("Step milestone reached: ") + stepCount + " steps"
        );
        lastNotificationStep = stepCount;
      }
    }
  }

  previousAccelerationMagnitude = accelerationMagnitude;
}

void readFSR() {
  int fsrValue = analogRead(FSR_PIN);

  presenceDetected = (fsrValue > FSR_THRESHOLD);

  Serial.print("FSR Value: ");
  Serial.print(fsrValue);
  Serial.print(" | Presence: ");
  Serial.println(presenceDetected ? "Detected" : "Not Detected");
}

void sendToBlynk() {
  Blynk.virtualWrite(V0, stepCount);
  Blynk.virtualWrite(V1, caloriesBurned);
  Blynk.virtualWrite(V2, presenceDetected ? 255 : 0);
}

void printSensorData() {
  Serial.print("Acceleration X: ");
  Serial.println(AcX);

  Serial.print("Acceleration Y: ");
  Serial.println(AcY);

  Serial.print("Acceleration Z: ");
  Serial.println(AcZ);

  Serial.print("Steps: ");
  Serial.println(stepCount);

  Serial.print("Calories: ");
  Serial.println(caloriesBurned, 2);

  Serial.println("-----------------------------");
}

void setup() {
  Serial.begin(9600);
  delay(500);

  // FSR uses the ESP32 ADC.
  pinMode(FSR_PIN, INPUT);

  // ESP32 default I2C pins: SDA = GPIO 21, SCL = GPIO 22.
  Wire.begin(21, 22);
  wakeMPU6050();

  Serial.println();
  Serial.println("==================================");
  Serial.println("       SMART SHOE - ESP32");
  Serial.println("==================================");

  Serial.println("Connecting to Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);

  // Send dashboard data every 1 second.
  timer.setInterval(1000L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();

  if (readMPU6050()) {
    detectStep();
    printSensorData();
  } else {
    previousAccelerationMagnitude = 0.0f;
    Serial.println("Error: MPU6050 not responding.");
  }

  readFSR();

  delay(100);
}
