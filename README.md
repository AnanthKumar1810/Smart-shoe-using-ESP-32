# Smart Shoe Development using ESP32 and Blynk

## Review the project

**Review how steps and wear are tracked.** Start with the wiring and sketch. On the configured bench, compare step increments while walking with the wear state reported when the shoe is removed.

[Wiring](Circuit%20diagram/) · [ESP32 sketch](smart_shoe.ino)

An IoT-based Smart Shoe project developed using **ESP32**, **MPU6050 Accelerometer/Gyroscope**, **Force Sensitive Resistor (FSR)**, and **Blynk IoT Cloud**.

The system detects walking activity using the MPU6050, calculates the step count and estimated calories burned, and uses an FSR to detect whether the shoe is being worn.

## Features

* Step count detection using MPU6050
* Calorie estimation based on step count
* Shoe/foot presence detection using FSR
* Real-time data monitoring using Blynk
* Wi-Fi connectivity through ESP32
* Blynk notification for step milestones

## Components Required

* ESP32 Development Board
* MPU6050 Accelerometer/Gyroscope
* Force Sensitive Resistor (FSR)
* Resistor
* Breadboard
* Jumper Wires
* USB Cable

## Circuit Connections

### MPU6050 to ESP32

| MPU6050 Pin | ESP32 Pin |
| ----------- | --------- |
| VCC         | 3.3V      |
| GND         | GND       |
| SDA         | GPIO 21   |
| SCL         | GPIO 22   |

The MPU6050 communicates with the ESP32 using I2C.

**MPU6050 I2C Address:**

```text
0x68
```

### FSR to ESP32

The FSR is connected as an analog voltage divider.

```text
       3.3V
         |
        FSR
         |
         +---------- GPIO 34
         |
      Resistor
         |
        GND
```

The ESP32 reads the FSR through its ADC input:

```text
FSR Output → GPIO 34
```

The analog value obtained from the FSR is used to determine whether pressure is present on the shoe.

## Working Principle

### Step Detection

The MPU6050 provides acceleration values along the X, Y, and Z axes.

The acceleration magnitude is calculated as:

```text
Acceleration Magnitude = √(Ax² + Ay² + Az²)
```

The current acceleration magnitude is compared with the previous acceleration magnitude.

When the change exceeds the configured threshold, a step is counted.

```text
MPU6050
   ↓
Acceleration X, Y, Z
   ↓
Acceleration Magnitude
   ↓
Threshold Comparison
   ↓
Step Detected
   ↓
Step Count Incremented
```

### Calorie Calculation

The current implementation estimates calories using:

```text
Calories Burned = Step Count × 0.04
```

For example:

```text
1000 Steps × 0.04 = 40 Calories
```

This is a simple estimation used for the project.

### FSR Presence Detection

The Force Sensitive Resistor detects pressure applied by the foot.

```text
Foot Pressure
      ↓
     FSR
      ↓
Voltage Divider
      ↓
ESP32 ADC (GPIO 34)
      ↓
Analog Value
      ↓
Threshold Comparison
      ↓
Presence Detected / Not Detected
```

## Blynk IoT

The ESP32 sends the processed sensor data to Blynk Cloud through Wi-Fi.

### Blynk Virtual Pins

| Virtual Pin | Data               |
| ----------- | ------------------ |
| V0          | Step Count         |
| V1          | Calories Burned    |
| V2          | Shoe/Foot Presence |

### Blynk Event

The project uses the following Blynk event for step-count notifications:

```text
step_count_notification
```

## Software Requirements

* Arduino IDE
* ESP32 Board Package
* Blynk Library

### Required Libraries

```cpp
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
```

## Blynk Configuration

The project requires the following credentials:

```text
BLYNK_TEMPLATE_ID
BLYNK_TEMPLATE_NAME
BLYNK_AUTH_TOKEN
WIFI_SSID
WIFI_PASSWORD
```

Store these credentials in a local file named:

```text
secrets.h
```

Example:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Shoe"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

Do not upload the actual `secrets.h` file to a public GitHub repository.

Use the included `secrets.h.example` file as a template.

## Project Structure

```text
smart-shoe-esp32-blynk/
│
├── src/
│   └── smart_shoe.ino
│
├── docs/
│   └── wiring.md
│
├── secrets.h.example
├── .gitignore
├── LICENSE
└── README.md
```

## Setup

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Install the Blynk library.
4. Open `src/smart_shoe.ino`.
5. Create `secrets.h` using `secrets.h.example`.
6. Enter your Blynk and Wi-Fi credentials.
7. Connect the ESP32 to the computer.
8. Select the correct ESP32 board.
9. Select the correct COM port.
10. Upload the program.
11. Open the Serial Monitor.
12. Set the baud rate to **9600**.
13. Configure the Blynk dashboard using V0, V1, and V2.

## Serial Monitor Output

The ESP32 displays sensor and calculation data such as:

```text
Acceleration along X = ...
Acceleration along Y = ...
Acceleration along Z = ...

Angle X = ...
Angle Y = ...
Angle Z = ...

Step Count: ...
Calories Burned: ...

FSR Value: ...
Presence Detected
```

When no pressure is applied:

```text
FSR Value: ...
Presence Not Detected
```

## System Architecture

```text
             ┌──────────────┐
             │   MPU6050    │
             │ Accelerometer│
             │  /Gyroscope  │
             └──────┬───────┘
                    │
                    │ I2C
                    ▼
              ┌───────────┐
              │   ESP32   │
              └─────┬─────┘
                    │
          ┌─────────┴─────────┐
          │                   │
          ▼                   ▼
     Step Detection      FSR Sensor
          │                   │
          ▼                   ▼
      Step Count         Presence
          │                   │
          ▼                   │
      Calories                │
          │                   │
          └─────────┬─────────┘
                    ▼
               Wi-Fi / Blynk
                    │
                    ▼
              ┌─────────────┐
              │ Blynk Cloud │
              ├─────────────┤
              │ V0 → Steps  │
              │ V1 → Calories│
              │ V2 → Presence│
              └─────────────┘
```

## Project Status

This project is a working prototype demonstrating:

* ESP32 sensor interfacing
* MPU6050-based step detection
* FSR-based shoe presence detection
* Calorie estimation
* Blynk IoT cloud integration
* Real-time sensor monitoring
