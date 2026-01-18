# Technology Stack

This project is an embedded application developed for the Espressif 32 (ESP32) platform.

## Firmware

- **Primary Language:** C++
- **Framework:** Arduino
- **Build & Dependency Management:** PlatformIO
  - For ESP32-C6 support, the project uses a custom platform URL in `platformio.ini`: `https://github.com/pioarduino/platform-espressif32.git#develop`

## Core Libraries

The firmware relies on several key libraries for its core functionality:

- **Connectivity:**
  - **`h2zero/NimBLE-Arduino`**: Provides robust and efficient Bluetooth Low Energy (BLE) capabilities, essential for communicating with train controllers and remotes.
  - **`knolleary/PubSubClient`**: Implements the MQTT (Message Queuing Telemetry Transport) protocol, used to bridge communication between the ESP32 controller and the Rocrail server.

- **Data Handling:**
  - **`bblanchon/ArduinoJson`**: Used for parsing and serializing JSON documents. This is critical for handling configuration files (`controller_config.json`, `network_config.json`, etc.).

- **Logging:**
  - **`arcao/Syslog`**: Enables standardized logging capabilities, allowing for better debugging and system monitoring.
