# Automatic Pick and Place Robot Using Arduino and ESP32

An automatic object-picking robot built with Arduino, ESP8266, and ESP32. The transmitter side uses an ultrasonic sensor to detect objects within 10 cm, then sends a stop command to the ESP32 receiver. After stopping, the robotic arm with 3 servo motors and 1 DC motor picks the object and resets for the next cycle.

## Features
- Ultrasonic object detection.
- Wi-Fi communication between transmitter and receiver.
- ESP32-based motor control.
- Robotic arm with 3 servos and 1 gripper motor.
- Automatic stop, pick, and resume workflow.

## Hardware Used
- Arduino board
- ESP8266 Wi-Fi module
- ESP32 WROOM
- Ultrasonic sensor (HC-SR04)
- 3 Servo motors
- 1 DC motor with motor driver
- Motor driver for robot wheels
- Robot chassis and battery pack

## Working Principle
1. Ultrasonic sensor detects an object in front of the robot.
2. If the object is within 10 cm, Arduino sends `/stop` to the ESP32.
3. ESP32 stops the drive motors.
4. The robotic arm picks the object using servos and gripper motor.
5. Arduino sends `/forward` to continue movement.

## How to Use
1. Upload the ESP32 receiver code first.
2. Note the ESP32 IP address from Serial Monitor.
3. Replace that IP address in the Arduino transmitter code.
4. Upload the transmitter code to Arduino.
5. Power the robot and test object detection.

## Notes
- Use a separate power supply for servos and motor driver.
- Connect all grounds together.
- Update Wi-Fi name, password, and ESP32 IP before uploading.
