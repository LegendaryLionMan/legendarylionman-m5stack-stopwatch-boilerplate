# StopWatch skill inventory

Skills under `.agents/skills/` travel with the template and are mirrored byte-for-byte under `.github/skills/`. Each skill links to the source of truth for the active app.

| Template skill | Origin | Reusable scope |
|---|---|---|
| [stopwatch-project](../.agents/skills/stopwatch-project/SKILL.md) | Written for this template. | Project kickoff, stage handoff, requirements, test evidence, and release preparation. |
| [stopwatch-quick-reference](../.agents/skills/stopwatch-quick-reference/SKILL.md) | Adapted from Casio's `stopwatch-user-qrc`; companion patterns checked against Radio Watch and Bear Watch HTML. | Offline owner card, print checks, and setup or diagnostics controls backed by firmware capabilities. |
| [stopwatch-device-bringup](../.agents/skills/stopwatch-device-bringup/SKILL.md) | Consolidates Casio's `m5stack-stopwatch-display-bringup` and `diagnose-stopwatch-black-screen`. | C152 power-up sequence, startup evidence, and conditional LVGL checks (including round circular RGBA replay captures). |
| [stopwatch-power-telemetry](../.agents/skills/stopwatch-power-telemetry/SKILL.md) | Adapted from Casio's `stopwatch-power-aod`; telemetry examples traced in Radio Watch and Bear Watch. | M5Unified power data, USB versus battery operation, and physical sleep and wake checks. |

The Casio originals live in the sibling `m5stack-stopwatch-casio` repository under `.github/skills/`. The device and power skills point to optional workflows. Activating a skill guides the task and leaves the choice of which peripherals or transports to implement with the project's requirements.
