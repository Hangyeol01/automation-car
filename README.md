# Automation Car

An autonomous line-following car built on two Arduino boards. It follows a black line with three IR sensors, steers with a servo, goes around obstacles it detects with an ultrasonic sensor, and uses an MPU-6050 gyroscope/accelerometer to notice when it is driving up a ramp and give the motor more power.

## Features

- **Line following** with three IR sensors (left, middle, right) and servo steering.
- **End-of-track stop**: the car stops when all three sensors see white.
- **Obstacle avoidance**: a second Arduino watches the ultrasonic sensor and signals the main board, which steers left and then right to go around the obstacle.
- **Ramp detection**: the MPU-6050 detects the car tilting onto a ramp and raises the target speed, then drops back to normal speed once the car is level again.
- **Smooth acceleration**: motor speed ramps up or down one step every 100 ms instead of jumping.

## Hardware

| Part | Purpose |
| --- | --- |
| 2 × Arduino (Uno or compatible) | Main controller and ultrasonic helper |
| 3 × IR line sensors | Line tracking |
| HC-SR04 ultrasonic sensor | Obstacle detection |
| MPU-6050 (I2C) | Tilt and rotation for ramp detection |
| BTS7960 motor driver (or similar RPWM/LPWM driver) | Drive motor |
| Servo | Steering |

## Wiring

### Main Arduino (`fc.ino`)

| Pin | Connected to |
| --- | --- |
| D9 | IR sensor, left |
| D10 | IR sensor, middle |
| D11 | IR sensor, right |
| D5 | Motor driver RPWM |
| D6 | Motor driver LPWM |
| A0 | Steering servo signal |
| D2 | Obstacle signal from the second Arduino |
| SDA / SCL | MPU-6050 |

### Second Arduino (`sketch_jun7a/sketch_jun7a.ino`)

| Pin | Connected to |
| --- | --- |
| D2 | Ultrasonic TRIG |
| D4 | Ultrasonic ECHO |
| D10 | Obstacle signal to D2 on the main Arduino |

Connect the GND of both boards together so the signal line has a common reference.

## Project structure

```
.
├── fc.ino                  # Main Arduino: setup() and loop()
├── motor_servo.h / .ino    # Drive motor and steering servo
├── ir_sensors.h / .ino     # Line-following logic
├── ultrasonic.h / .ino     # Obstacle avoidance manoeuvre
├── gyro_acce.h / .ino      # MPU-6050 setup and readings
└── sketch_jun7a/
    └── sketch_jun7a.ino    # Second Arduino: ultrasonic sensor
```

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the **NewPing** library (Sketch → Include Library → Manage Libraries → search "NewPing"). `Servo` and `Wire` come with the IDE.
3. Upload `sketch_jun7a/sketch_jun7a.ino` to the second Arduino.
4. Upload `fc.ino` to the main Arduino. The Arduino IDE expects the sketch folder to have the same name as the main `.ino` file, so if it asks to move `fc.ino` into a folder called `fc`, accept it and keep the other `.h`/`.ino` files next to it.
5. Place the car on the track and power it on.

## Tuning

Values you will probably want to adjust for your own track and motor:

| Where | Value | What it does |
| --- | --- | --- |
| `fc.ino` | `normal_speed = 17` | Cruising speed (0–100) |
| `fc.ino` | `ramp_speed = 45` | Speed while climbing a ramp |
| `fc.ino` | `interval = 2000` | Minimum time (ms) between two obstacle manoeuvres |
| `motor_servo.h` | `ORIGIN_POS`, `LEFT_POS`, `RIGHT_POS` | Servo angles for straight, left and right |
| `motor_servo.ino` | `delay(850)`, `delay(2200)` | Duration of the turns used to go around an obstacle |
| `sketch_jun7a.ino` | `MAX_DISTANCE 50` | Ultrasonic range (cm) that counts as an obstacle |

Open the Serial Monitor at **9600 baud** to see what the car is doing ("Car is moving forward", "Car is turning left", and so on).
