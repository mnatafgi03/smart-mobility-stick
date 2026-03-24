# Smart Mobility Stick for the Visually Impaired

A hardware and AI-powered assistive device designed to help visually impaired people navigate their environment safely. The stick detects obstacles, recognizes surroundings, and keeps the user's guardian informed at all times.

## Features

- **Obstacle Detection** — ultrasonic sensor continuously measures distance to nearby objects and triggers a vibration motor and buzzer to alert the user
- **AI Camera** — recognizes objects and environment elements in real time to provide context-aware assistance
- **GPS Tracking** — streams the user's live location so a guardian can monitor them remotely
- **Emergency Button** — when pressed, automatically sends a WhatsApp message with the user's GPS coordinates to the guardian

## Components

- Ultrasonic Sensor (HC-SR04)
- Vibration Motor
- Buzzer
- AI Camera Module
- GPS Module (Neo-6M)
- GSM Module (for WhatsApp messaging)
- Raspberry Pi / Arduino (microcontroller)
- Rechargeable Battery Pack

## Technologies

- Python / C++ (Arduino)
- OpenCV (camera processing)
- Twilio API / WhatsApp Business API (emergency messaging)
- GPS NMEA parsing

## Impact

This project was built to improve the independence and safety of visually impaired individuals while giving their families peace of mind through real-time monitoring and emergency alerts.
