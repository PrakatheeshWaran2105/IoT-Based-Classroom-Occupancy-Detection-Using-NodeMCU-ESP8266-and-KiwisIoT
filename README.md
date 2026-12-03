# IoT-Based-Classroom-Occupancy-Detection-Using-NodeMCU-ESP8266-and-KiwisIoT
The IoT-Based Classroom Occupancy Detection system is designed to automatically monitor the number of people inside a classroom
## About the Project

The IoT-Based Classroom Occupancy Detection project is designed to automatically count the number of people inside a classroom using two HC-SR04 ultrasonic sensors and a NodeMCU ESP8266.

The first ultrasonic sensor detects people entering the classroom, while the second sensor detects people leaving. The ESP8266 processes the sensor sequence and calculates the current occupancy count.

The collected information is transmitted through Wi-Fi to the KiwisIoT platform, where users can monitor classroom occupancy, entry count, exit count and capacity status through a dashboard.

## Components Used

- NodeMCU ESP8266
- 2 × HC-SR04 Ultrasonic Sensors
- Red LED
- Green LED
- Buzzer
- 220Ω resistors
- Jumper wires
- USB power supply

## Working Principle

1. The entry sensor detects a person entering the classroom.
2. The exit sensor detects a person leaving the classroom.
3. The NodeMCU identifies the sensor detection sequence.
4. The occupancy count is increased or decreased accordingly.
5. The system checks the configured classroom capacity.
6. Sensor data and occupancy information are sent to KiwisIoT using Wi-Fi.

## Features

- Automatic classroom people counting
- Entry and exit tracking
- Real-time occupancy monitoring
- Configurable maximum classroom capacity
- LED and buzzer alerts
- Cloud dashboard monitoring using KiwisIoT

## KiwisIoT Dashboard Data

| Channel | Data |
|---|---|
| Channel 0 | Current Occupancy |
| Channel 1 | Total Entries |
| Channel 2 | Total Exits |
| Channel 3 | Classroom Status |

## Applications

- Schools and colleges
- Smart classrooms
- Computer laboratories
- Training centres
- Meeting rooms
- Office spaces

## Project Link

👉 [https://www.kiwisiot.com/](https://www.hackster.io/prakatheesh2105/iot-based-classroom-occupancy-detection-using-kiwisiot-027e7f)

## Learn More

Explore the KiwisIoT platform to connect your IoT hardware, monitor sensor data and build your own dashboards.

👉 https://kiwisiot.in/
