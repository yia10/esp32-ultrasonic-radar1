# ESP32 Ultrasonic Radar

A DIY ultrasonic radar prototype built with an ESP32 DevKit V1, an MG90S servo motor, and an HC-SR04 ultrasonic sensor.

The servo rotates the ultrasonic sensor to scan its surroundings. When an object enters the adjustable danger zone, the system switches from normal scanning to tracking the object's direction. A red LED and buzzer provide warnings, while an OLED display shows the measured distance and the selected danger threshold.

## Features

- 180° servo scanning (0°–180°).
- Ultrasonic distance measurement using the HC-SR04.
- Adjustable danger distance from 10 cm to 100 cm using a potentiometer.
- Danger threshold adjustment in 5 cm steps.
- Three operating states: `SCANNING`, `TRACKING`, and `WAITING`.
- Object tracking within ±20° of the angle where the object was detected.
- Returns to normal scanning after an object has been lost for 1 second.
- Flashing red LED warning.
- Intermittent 1 kHz buzzer alarm.
- 128×64 OLED display showing measured distance and danger limit.
- Servo, sensor, LED, and buzzer timing managed mainly with `millis()`.

## Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| MG90S Servo Motor | 1 |
| 128×64 SSD1306 OLED Display (I2C) | 1 |
| 10 kΩ Potentiometer | 1 |
| 470µF 16V capacitor | 1 |
| Buzzer | 1 |
| Red LED | 1 |
| LED resistor | 1 |
| Breadboard and jumper wires | As needed |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---:|
| Servo signal | GPIO 13 |
| Ultrasonic TRIG | GPIO 25 |
| Ultrasonic ECHO | GPIO 26 |
| Buzzer | GPIO 17 |
| Red LED | GPIO 15 |
| Potentiometer output (middle pin) | GPIO 34 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |

The OLED uses I2C address `0x3C`.

## How It Works

### 1. Normal Scanning

- The servo scans from 0° to 180° and back.
- It moves in 3° increments, with a 20 ms interval between servo updates.
- The ultrasonic sensor measures distance approximately every 60 ms.

### 2. Adjustable Danger Distance

- The potentiometer controls the danger distance.
- The threshold can be adjusted from 10 cm to 100 cm.
- The value changes in 5 cm steps.
- The OLED displays the current threshold as `L`.

### 3. Object Detection and Tracking

When an object is detected closer than the selected danger distance:

- The system enters `TRACKING` mode.
- It saves the servo angle at which the object was detected.
- The servo scans within ±20° of that saved angle.
- The red LED flashes and the buzzer beeps.

### 4. Waiting and Returning to Scanning

When the object is no longer detected:

- The system enters `WAITING` mode.
- It continues scanning around the saved tracking angle.
- If the object is detected again within 1 second, tracking resumes.
- If no object is detected for 1 second, the system returns to normal 0°–180° scanning.

### 5. OLED Display

The SSD1306 OLED displays:

- `D`: measured distance in centimeters.
- `L`: current danger distance limit.
- An exclamation mark (`!`) when an object is inside the danger zone.
- `D: >400cm` when no echo is received within the sensor's measurement timeout.

## Power and Wiring Notes

- The HC-SR04 ECHO signal is connected to GPIO 26 through a voltage divider to reduce the signal to a safe ESP32 logic level.
- In the current build, the servo is powered from the ESP32 5V/VIN connection.
- Servo motors can draw current spikes. A separate regulated 5V supply is recommended if the ESP32 resets, the servo jitters, or the board becomes unstable. Connect the external supply ground to ESP32 GND.
- A 470µF, 16V capacitor may help reduce supply dips when installed with correct polarity across the servo's 5V and GND supply rails.
- Check the OLED module's voltage requirements and connect its SDA and SCL pins to the ESP32 I2C pins.

## Software and Development

- C++
- Arduino Framework
- PlatformIO
- Visual Studio Code
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Project Status

Working prototype with adjustable detection distance, OLED feedback, and object-tracking behavior.

## What I Learned

- ESP32 GPIO programming.
- Servo motor control using LEDC PWM.
- Ultrasonic distance measurement.
- Reading analog values from a potentiometer.
- I2C communication with an OLED display.
- Displaying sensor data using the Adafruit graphics libraries.
- Using enums and state machines to organize program behavior.
- Implementing timed servo movement and alarms with `millis()`.
- Integrating multiple electronic components into one project.

## Future Improvements

- Build a radar-style visual interface on the OLED.
- Display the scanning angle and detected object position.
- Improve distance measurement stability and filtering.
- Improve object tracking accuracy.
- Integrate the radar with a robotic car.
- Develop a car that uses radar readings to navigate its surroundings.

## AI Assistance

AI tools were used to help write and organize this README.

## Author

Yaman Ibrahim
