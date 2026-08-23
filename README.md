# Smart-shoe-using-ESP-32# Smart Shoe Development Using ESP32, MPU6050 and Blynk

An IoT-based **Smart Shoe** project built using an **ESP32**, **MPU6050 accelerometer/gyroscope**, and an **FSR (Force Sensitive Resistor)**. The system monitors walking activity, estimates step count and calories burned, detects whether the shoe is being worn, and sends the collected information to the **Blynk IoT Cloud** platform.

## Project Overview

The smart shoe uses two main sensors:

* **MPU6050** – measures acceleration and movement of the shoe for step detection.
* **FSR (Force Sensitive Resistor)** – detects pressure applied by the foot to determine whether the shoe is being worn.

The ESP32 processes the sensor data and sends useful information to Blynk through Wi-Fi.

### Main Features

* Step count estimation using the MPU6050
* Basic calorie-burn estimation
* Foot/shoe presence detection using an FSR
* Real-time data monitoring through Blynk
* Serial Monitor output for debugging and sensor values
* Blynk notification for step milestones

## Hardware Components

| Component                      |    Quantity | Purpose                                |
| ------------------------------ | ----------: | -------------------------------------- |
| ESP32 Development Board        |           1 | Main controller and Wi-Fi connectivity |
| MPU6050                        |           1 | Accelerometer and gyroscope            |
| Force Sensitive Resistor (FSR) |           1 | Detects pressure from the foot         |
| Resistor                       |           1 | Forms a voltage divider with the FSR   |
| Breadboard                     |           1 | Circuit prototyping                    |
| Jumper Wires                   | As required | Electrical connections                 |
| USB Cable                      |           1 | Programming and power                  |

## Circuit Connections

### MPU6050 to ESP32

The MPU6050 communicates with the ESP32 using the **I2C protocol**.

| MPU6050 Pin | ESP32 Pin |
| ----------- | --------- |
| VCC         | 3.3V      |
| GND         | GND       |
| SDA         | GPIO 21   |
| SCL         | GPIO 22   |

The MPU6050 is configured with the I2C address:

```text
0x68
```

### FSR to ESP32

The FSR is connected as an **analog voltage divider**.

A typical arrangement is:

```text
3.3V
 │
 │
[ FSR ]
 │
 ├──────────── GPIO 34 (ADC)
 │
[ Resistor ]
 │
 │
GND
```

The ESP32 reads the voltage produced by the FSR through its ADC input.

For this project:

```text
FSR Analog Pin → GPIO 34
```

GPIO 34 is used as an **input-only ADC pin**, making it suitable for reading the FSR voltage.

> The exact resistor value and FSR threshold may need to be adjusted depending on the FSR being used and the required sensitivity.

## Working Principle

### 1. Step Detection

The MPU6050 continuously measures acceleration along the X, Y, and Z axes.

The program calculates the magnitude of the acceleration vector:

```text
Acceleration Magnitude =
√(Ax² + Ay² + Az²)
```

The current acceleration is compared with the previous acceleration.

When the change exceeds the selected threshold, the program considers it a step.

```text
MPU6050
   ↓
Acceleration X/Y/Z
   ↓
Acceleration Magnitude
   ↓
Compare with Previous Magnitude
   ↓
Threshold Exceeded?
   ↓
Step Count++
```

Because this is a threshold-based prototype, the threshold should be calibrated according to the position of the MPU6050 inside the shoe.

## 2. Calorie Estimation

The current prototype uses a simple estimate:

```text
Calories Burned = Steps × 0.04
```

For example:

```text
1000 steps × 0.04 = 40 calories
```

This value is only an approximate project-level estimate and should not be treated as medical or fitness-grade calorie measurement.

## 3. Foot Presence Detection

The FSR detects pressure from the user's foot.

The ESP32 reads the analog value:

```cpp
int forceValue = analogRead(FSR_PIN);
```

A threshold is then used to determine whether pressure is present.

Conceptually:

```text
FSR Pressure
     ↓
Voltage Divider
     ↓
ESP32 ADC
     ↓
Analog Value
     ↓
Compare with Threshold
     ↓
Presence Detected / Not Detected
```

The threshold can be changed in the source code depending on the experimental readings.

## Blynk IoT Integration

The ESP32 connects to the Blynk Cloud through Wi-Fi.

The following virtual pins can be used in the Blynk dashboard:

| Virtual Pin | Data               |
| ----------- | ------------------ |
| V0          | Step Count         |
| V1          | Calories Burned    |
| V2          | Foot/Shoe Presence |

### Suggested Blynk Dashboard

You can create:

```text
┌───────────────────────────────┐
│       SMART SHOE              │
├───────────────────────────────┤
│ Steps           [ 1250 ]      │
│ Calories        [ 50.0 ]      │
│ Presence        [ ON ]        │
└───────────────────────────────┘
```

A Blynk LED widget can be connected to **V2** to indicate whether the shoe is being worn.

## Blynk Notification

The project can use a Blynk event:

```text
step_count_notification
```

The ESP32 can trigger the event after a step milestone is reached.

For example:

```text
5 steps
10 steps
15 steps
20 steps
...
```

The milestone can be changed according to the requirements of the project.

## Software Requirements

Install the following software and libraries:

### Arduino IDE

Download and install Arduino IDE:

https://www.arduino.cc/en/software

### ESP32 Board Support

Add the ESP32 board package to Arduino IDE and select your ESP32 development board.

### Required Libraries

Install:

```text
Blynk
```

The following libraries are normally available with the ESP32 Arduino environment:

```cpp
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClient.h>
```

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

## Blynk Configuration

Create a new device/template in Blynk IoT and obtain:

```text
BLYNK_TEMPLATE_ID
BLYNK_TEMPLATE_NAME
BLYNK_AUTH_TOKEN
```

Also provide your Wi-Fi credentials.

For security, keep them in a local file such as:

```text
secrets.h
```

Example:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Shoe"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

Do **not** upload the real `secrets.h` file to a public GitHub repository.

The repository should contain only:

```text
secrets.h.example
```

## Uploading the Program

1. Open `src/smart_shoe.ino` in Arduino IDE.
2. Select the appropriate ESP32 board.
3. Select the correct COM port.
4. Connect the ESP32 using USB.
5. Enter your Blynk and Wi-Fi credentials in `secrets.h`.
6. Compile the program.
7. Upload the program to the ESP32.
8. Open Serial Monitor.
9. Set the baud rate to:

```text
9600
```

10. Open your Blynk dashboard and monitor the sensor values.

## Expected Serial Monitor Output

Example:

```text
Acceleration along X = 1234
Acceleration along Y = -456
Acceleration along Z = 16234

Angle X = 182.5
Angle Y = 179.8
Angle Z = 91.2

Step Count: 25
Calories Burned: 1.00

FSR Value: 823
Presence Detected
```

When there is no pressure:

```text
FSR Value: 120
Presence Not Detected
```

The actual values will vary depending on the sensor placement and hardware.

## System Architecture

```text
             ┌──────────────────┐
             │      MPU6050     │
             │ Accelerometer /  │
             │    Gyroscope     │
             └────────┬─────────┘
                      │ I2C
                      │
                      ▼
                 ┌──────────┐
                 │  ESP32   │
                 └────┬─────┘
                      │
             ┌────────┴────────┐
             │                 │
             ▼                 ▼
       Step Detection      FSR Sensor
             │                 │
             ▼                 ▼
        Step Count        Presence State
             │                 │
             ▼                 │
      Calorie Estimate         │
             │                 │
             └────────┬────────┘
                      ▼
                 Wi-Fi / Blynk
                      │
                      ▼
              ┌───────────────┐
              │ Blynk Cloud   │
              ├───────────────┤
              │ V0 → Steps    │
              │ V1 → Calories │
              │ V2 → Presence │
              └───────────────┘
```

## Important Calibration

The step-detection and FSR algorithms are prototype implementations and should be calibrated.

### MPU6050 Calibration

The step threshold depends on:

* MPU6050 orientation
* Shoe placement
* Walking speed
* User's walking style
* Sensor noise

Collect acceleration readings while:

```text
1. Standing
2. Walking slowly
3. Walking normally
4. Walking quickly
```

Then tune the step threshold.

### FSR Calibration

Record the analog value of the FSR under:

```text
No pressure
Light pressure
Normal standing pressure
Strong pressure
```

Choose a threshold that reliably separates "shoe not worn" and "shoe worn."

## Future Improvements

The prototype can be extended with:

* Better step detection using filtering and peak detection
* Accelerometer noise filtering
* More accurate calorie estimation using user weight, height, age, and activity
* Multiple FSR sensors for pressure distribution
* Real-time gait analysis
* Foot-pressure heat maps
* Fall detection
* Abnormal walking-pattern detection
* Battery-powered operation
* Mobile application integration
* GPS tracking
* Machine-learning-based activity recognition

## Security

Never publish:

```text
Wi-Fi password
Blynk Auth Token
API keys
Other private credentials
```

Use:

```text
secrets.h
```

locally and keep it excluded from Git using `.gitignore`.

## Disclaimer

This project is an **educational and experimental IoT prototype**. The step count, presence detection, and calorie values are based on simplified sensor-processing methods and are not intended for medical diagnosis or clinical fitness measurement.

## License

This project is released under the MIT License.

See the `LICENSE` file for details.
