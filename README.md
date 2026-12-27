# ESP32 Ultrasonic Radar

A DIY ultrasonic radar prototype built with an ESP32 DevKit V1, an MG90S servo motor, and an HC-SR04 ultrasonic sensor.

The system scans its surroundings by rotating the ultrasonic sensor and detects nearby objects. When an object enters the danger zone, a red LED and buzzer provide warnings.

## Features

- 180° servo scanning (0°–180°).
- Ultrasonic distance measurement.
- Object detection within 20 cm.
- Flashing red LED warning.
- Intermittent buzzer alarm.
- LED and buzzer timing controlled with `millis()`.

## Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| MG90S Servo Motor | 1 |
| 470µF 16V capacitor | 1 |
| Buzzer | 1 |
| Red LED | 1 |
| LED resistor | 1 |
| Breadboard and jumper wires | As needed |

## Pin Configuration

| Component | ESP32 GPIO |
|---|---:|
| Servo signal | GPIO 21 |
| Ultrasonic TRIG | GPIO 25 |
| Ultrasonic ECHO | GPIO 26 |
| Buzzer | GPIO 17 |
| Red LED | GPIO 15 |

## How It Works

1. The servo moves from 0° to 180° in 6° increments.
2. The ultrasonic sensor measures distance at each scan position.
3. The servo returns from 180° to 0°.
4. If an object is detected closer than 20 cm:
   - The red LED blinks.
   - The buzzer beeps.
5. The warnings stop when the measured distance is outside the danger threshold or no echo is received.

## Power and Wiring Notes

- The HC-SR04 ECHO signal is connected to GPIO 26 through a voltage divider to reduce the signal to a safe ESP32 logic level.
- In the current build, the servo is powered from the ESP32 5V/VIN connection.
- Servo motors can draw current spikes. A separate regulated 5V supply is recommended if the ESP32 resets, the servo jitters, or the board becomes unstable. Connect the external supply ground to ESP32 GND.
- A 470µF, 16V capacitor may help reduce supply dips when installed with correct polarity across the servo's 5V and GND supply rails.

## Software and Development

- C++
- Arduino Framework
- PlatformIO
- Visual Studio Code

## Project Status

Working prototype.

## What I Learned

- ESP32 GPIO programming.
- Servo motor control using PWM.
- Ultrasonic distance measurement.
- LEDC PWM channels.
- Non-blocking timing using `millis()`.
- Integrating multiple electronic components.

## Future Improvements

- Build a radar-style visual interface.
- Display detected objects and their distances.
- Improve scanning speed and accuracy.
- Integrate the radar with a robotic car.
- Develop a car that uses radar readings to navigate its surroundings.

## Author

Yaman Ibrahim
