# Remote Door Security System

### My First Step into the World of IoT

---

## Introduction

This project marks my entry into the world of IoT. Instead of only learning concepts in theory, I wanted to build something real that connects hardware, the internet, and a live user interface.

The result is a Remote Door Security System built using the ESP32-CAM module, a PIR motion sensor, and a servo motor. The system allows remote monitoring and control of a door using Telegram from anywhere with an internet connection.

This was developed as a self-learning project to understand how IoT systems actually work in real life.

---

## What This System Does

The system combines three main functions:

* Motion detection using a PIR sensor
* Live image capture using ESP32-CAM
* Remote door control through Telegram

The ESP32 connects to WiFi and communicates securely with a Telegram bot. From the Telegram app, the user can control and monitor the system.

Available commands:

* `/photo` → Capture and send a live image
* `/lock` → Lock the door
* `/unlock` → Unlock the door

---

## Hardware Setup

![Hardware Setup](images/hardware_setup.png)

The image above shows the complete hardware setup of the project.

It includes:

* ESP32-CAM module
* PIR motion sensor for detecting movement
* Servo motor used as the door locking mechanism
* Proper 5V power supply
* Jumper wire connections

This setup forms the physical part of the IoT system.

---

## Telegram Bot Interface

![Telegram Bot Interface](images/telegram_interface.png)

This image shows how the system interacts with the user through Telegram.

From the Telegram chat:

* The user sends commands like `/lock`, `/unlock`, and `/photo`
* The system replies with confirmation messages
* Live images are received when motion is detected or when requested

This demonstrates real-time communication between the hardware device and the user over the internet.

---

## How It Works

1. The ESP32-CAM connects to WiFi.
2. It connects securely to the Telegram server.
3. The system continuously:

   * Monitors the PIR sensor for motion.
   * Checks for new Telegram commands.
4. If motion is detected:

   * The camera captures an image.
   * The image is sent to Telegram.
   * If motion continues for 3 minutes, another image is sent.
5. If a Telegram command is received:

   * `/lock` → Servo moves to lock position.
   * `/unlock` → Servo moves to unlock position.
   * `/photo` → Camera captures and sends an image instantly.

The system is designed to avoid sending repeated images continuously. It only sends images when necessary.

---

## What I Learned

Through this project, I learned:

* How IoT devices communicate over the internet
* How to integrate hardware with cloud-based services
* How secure HTTPS communication works
* How to manage memory limitations in embedded systems
* How to debug real hardware and networking problems

This project helped me move from theoretical understanding to practical IoT development.

---

## Why This Project Matters to Me

This project represents my first real step into IoT development. It gave me confidence to build connected systems that combine hardware, networking, and software together.

It is not just a college submission — it reflects my effort to explore and understand the practical side of IoT.

---

## Future Improvements

In the future, this system can be expanded with:

* Face recognition
* Cloud storage for images
* Mobile app interface
* Door status sensors
* Power-saving modes

---

## Conclusion

The Remote Door Security System shows how IoT can be used to build practical and meaningful security solutions using affordable hardware.

This project marks the beginning of my journey into the world of IoT and connected systems.

---

## Author

**Abdul Bari**
IoT & Embedded Developer

---
