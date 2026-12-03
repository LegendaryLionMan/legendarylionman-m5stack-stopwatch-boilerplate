# Ideas and experiments

## Choose the size of the starter

| Approach | Benefits | Cost | When to choose it |
|---|---|---|---|
| Small buildable core | Fast onboarding and a clear place to change behavior. One console check and one watch build exercise the foundation. | Rich screens still need a graphical path. | Initial default. Start here and measure what the next project repeats. |
| Shared graphical preview | LVGL and SDL can render the same widgets, support visual QA, and shorten UI iteration. | Desktop dependencies, pixel baselines and configuration become part of maintenance. | Promote when a pilot needs multiple real screens or when screenshot review would prevent a likely regression. |
| Optional project profiles | Wearable, connected companion, or audio projects get useful starting wiring. | Each profile needs version and compatibility testing. | Add a profile when two projects need the same capability and their contracts have settled. |

## Experiments worth running

| Idea | First experiment | Evidence for adding it |
|---|---|---|
| LVGL and SDL preview | Draw one real watch screen using actual driver geometry, run it on desktop, and capture a deterministic image. | The same widget code can run on both targets and its reference output is stable across the supported setup. |
| Raise-to-wake, AOD, and haptics | Compare a minimal IMU gesture and screen timeout on USB and battery. Count false wakes and record perceived response. | A wearer can reproduce the gesture and reported sleep/wake behavior across several runs. |
| Shared persistence | Define a tiny versioned settings record, install a later build over it, and test interrupted writes and corrupted input. | A subsequent app needs the same storage boundary and migration behavior. |
| USB-first companion | Use one settings page for reading and changing a harmless value over USB. Measure recovery after disconnect. | More than one app needs onboarding. Add Wi-Fi or BLE transport when a real use case needs it. |
| Offline voice notebook | Record and export one short note from the watch. Measure storage, battery, handling of interrupted writes, and export effort. | The recording flow feels usable and off-device transcription can remain optional. |
| BLE companion protocol | Replay a golden payload through the real parser on host and device. Reconnect the real phone during a transfer. | Framing, status, and failure behavior carry over to a second companion app. |
| Performance and serial evidence | Capture repeatable boot and button-to-update timing on USB and battery. Log RAM, flash, and the tested revision. | Measurements identify a real regression or show that a later feature stays within its budget. |
| Release packaging | Produce installable artifacts from an exact commit and carry out a clean installation and rollback on a test watch. | A pilot has a distribution target and its flashing method is understood. |

## First pilot

Use one small new app to time the path from `project.py new` to a working custom feature on the watch. Keep track of required file edits, build time, hardware surprises, and any steps that still depend on an older checkout. Use those notes to choose the next module.
