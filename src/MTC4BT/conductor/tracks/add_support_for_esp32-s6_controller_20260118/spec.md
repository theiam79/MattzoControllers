# Specification: Add Support for Seeed Studio XIAO ESP32-S6

## 1. Overview

This track covers the work required to add initial support for the Seeed Studio XIAO ESP32-S6 board as a target platform for the MTC4BT firmware. The primary goal is to enable the project to be compiled for this new hardware, laying the groundwork for future functional testing.

## 2. Functional Requirements

- **FR1: PlatformIO Board Definition:** A new environment shall be added to the `platformio.ini` file specifically for the `seeed_xiao_esp32s6` board.
- **FR2: Disable Ethernet:** The build configuration for the ESP32-S6 shall explicitly disable support for wired Ethernet, as it is not in scope for this initial implementation.

## 3. Non-Functional Requirements

- **NFR1: No Regression:** The changes must not affect existing board configurations or introduce compilation errors for other targets.

## 4. Acceptance Criteria

- **AC1: Successful Compilation:** The firmware must compile successfully without errors or critical warnings when using the newly created `seeed_xiao_esp32s6` build environment in PlatformIO.

## 5. Out of Scope

- Full functional testing of all features (BLE, MQTT, Rocrail integration) on the ESP32-S6 hardware.
- GPIO pin mapping and hardware-level debugging.
- Support for wired Ethernet on the ESP32-S6.
