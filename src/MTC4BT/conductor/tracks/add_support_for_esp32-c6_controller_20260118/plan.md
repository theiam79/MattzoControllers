# Implementation Plan: Add Support for Seeed Studio XIAO ESP32-C6

## Phase 1: Board Configuration

- [ ] **Task:** Add new `platformio.ini` environment for ESP32-C6.
  - [ ] **Sub-task:** Create a new environment named `[env:seeed_xiao_esp32c6]`.
  - [ ] **Sub-task:** Set the `board` to `seeed_xiao_esp32c6`.
  - [ ] **Sub-task:** Copy relevant build flags from another environment, ensuring S3/S6 specific flags are removed.
  - [ ] **Sub-task:** Add a build flag to undefine `WIRED` to disable Ethernet support for this board.
- [ ] **Task:** Conductor - User Manual Verification 'Phase 1: Board Configuration' (Protocol in workflow.md)
