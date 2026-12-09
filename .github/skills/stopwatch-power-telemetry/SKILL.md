---
name: stopwatch-power-telemetry
description: Add or diagnose M5Stack StopWatch C152 battery, charging and USB VBUS telemetry, or verify that AMOLED idle, sleep, and wake work on USB and battery.
---

# StopWatch power and telemetry

1. Start with [the ecosystem map's telemetry references](../../../04.%20Documentation/M5STACK-ECOSYSTEM.md#where-our-telemetry-came-from). Compare M5Unified's `M5.Power` API at the pinned version with the Radio Watch and Casio adapters before adding another driver.
2. Keep validity and units explicit in both the device adapter and its UI or protocol. Verify what an unavailable reading looks like. Set a polling interval that leaves room for the touch and IMU bus traffic, and report charging and USB presence according to observed device behavior.
3. For AOD or sleep changes, verify USB serial stays usable when USB is attached. Check that battery sleep restores the screen and clears wake sources on rejection or failure. Record the observed cause for button, timer, and other supported wake paths in the [test matrix](../../../03.%20Testing/TESTING.md).
4. Capture readings with USB attached, on battery, and during attach/detach. Compare against the known setup, include the board revision and firmware version, and record which power transitions and inputs were actually observed.
