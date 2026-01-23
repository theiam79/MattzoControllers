# Initial Concept

The project, MTC4BT, is a C++ firmware for ESP32 microcontrollers that acts as a bridge between Bluetooth Low Energy (BLE) model train hardware and the Rocrail control software. The primary programming language is C++ using the PlatformIO build system and the Arduino framework. The architecture is event-driven and well-structured, separating concerns into distinct components: a main controller class (`MTC4BTController`) manages device state, a static handler (`MTC4BTMQTTHandler`) translates the XML-over-MQTT protocol used by Rocrail, and a dedicated scanner (`BLEHubScanner`) discovers BLE devices in a background task. This specific controller logic is built upon a generic base framework (`MController`) that provides common functionality for all MattzoBricks hardware controllers. In one sentence, the project's goal is to enable the control of BLE-powered model trains and accessories using the comprehensive Rocrail model railroad software.

# Primary Functionalities / Features

The primary functionalities of this project include:
- **Control BLE model trains:** This encompasses managing their speed, direction, and various functions.
- **Integrate with Rocrail software via MQTT:** Establishing communication with the Rocrail model railroad software using the MQTT protocol.
- **Scan and discover BLE train devices:** Actively searching for and identifying compatible Bluetooth Low Energy train devices.