# Smart Dustbin Automation System (Arduino)

This project is an Arduino-based smart dustbin system that detects garbage using an ultrasonic sensor and automatically controls the lid mechanism.

## Features
- Garbage detection using ultrasonic sensor
- Automatic lid opening and closing mechanism
- Touchless waste disposal system
- Time-based lid control (auto close after delay)
- Real-time sensor-based operation

## Hardware Components
- Arduino (Uno/Nano)
- Ultrasonic Sensor (HC-SR04)
- Servo Motor (for lid control)
- Dustbin structure
- Power Supply
- IR sensors
- Connecting wires

## Working Principle
- The ultrasonic sensor detects the presence of an object (garbage/hand) near the dustbin
- When detected within a threshold distance, the Arduino triggers the servo motor
- The lid opens automatically for waste disposal
- After a delay (~3 seconds), the lid closes
- System resets and waits for the next detection

## Technical Concepts
- Embedded C programming
- Ultrasonic distance measurement
- Servo motor control using PWM
- Real-time sensor-based automation

## Applications
- Smart waste management systems
- Touchless hygiene systems
- IoT and automation projects
