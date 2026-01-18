# Implementation Plan: Add Support for Seeed Studio XIAO ESP32-C6

## Phase 1: Board Configuration

- [x] **Task:** Add new `platformio.ini` environment for ESP32-C6.
  - [x] **Sub-task:** Create a new environment named `[env:seeed_xiao_esp32c6]`.
  - [x] **Sub-task:** Set the `board` to `seeed_xiao_esp32c6`.
  - [x] **Sub-task:** Copy relevant build flags from another environment, ensuring S3/S6 specific flags are removed.
  - [x] **Sub-task:** Add a build flag to undefine `WIRED` to disable Ethernet support for this board.
- [x] **Task:** Conductor - User Manual Verification 'Phase 1: Board Configuration' (Protocol in workflow.md) [checkpoint: 1381388]