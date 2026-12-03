# StopWatch project review

Snapshot from the six sibling directories under `C:\dev` on 2026-12-03. Project maturity and verification below reflect the evidence in those checkouts. The template’s verification is recorded in its own test matrix.

| Checkout | What exists | Reuse for the starter or a later module |
|---|---|---|
| `m5stack-stopwatch-casio` | Released watch firmware and a desktop LVGL preview. `src/hw/device_display.cpp`, `src/hw/device_power.cpp`, `tools/qa_native.ps1`, and `.github/skills/` document device bring-up and verification. | Carry forward the bounded expander probe, board configuration, and device recovery notes. Use its USB-safe power path, storage migration checks, and simulator workflow when those features are needed. |
| `m5stack-stopwatch-pixelpocketcolor` | Implemented app with separate game logic, UI, native/device adapters, and asset pipeline. `docs/ARCHITECTURE.md` and `docs/NEW_PROJECT_TEMPLATE.md` cover reuse. | Keep a host-buildable core and target-specific entry points. Reuse clean-copy and save-schema principles. Evaluate the graphical preview after a pilot needs it. |
| `m5stack-stopwatch-bearwatch` | Implemented watch and companion app. `docs/TESTING.md`, `docs/DATA.md`, and `docs/RELEASE.md` distinguish deterministic preview, live feeds, physical startup and open acceptance checks. | Carry forward reproducible fixtures and explicit hardware evidence. Consider a separate setup companion and wear testing for connected apps. |
| `m5stack-stopwatch-radiowatch` | Implemented radio app with a v1.0.0 release described in `README.md` and hardware audit notes in `BUG_AUDIT.md`. The checkout describes native tests, simulator cases, and serial benchmarks. | Test sustained work against explicit buffer and responsiveness budgets. Verify unplugged sleep, controls, and subjective audio on the device. Keep radio and streaming optional. |
| `m5stack-stopwatch-wayfinder` | Implemented watch, simulator, fake phone and Android companion. `BLE_PROTOCOL.md`, `testvectors/`, `verify.sh` and `NEXT-CHAT.md` document shared protocol verification and the remaining phone run. | Share codecs and protocol fixtures across targets. Make success depend on the actual operation, such as image decoding. Run an end-to-end check on the real transport. |
| `m5stack-stopwatch-notetaker` | Empty directory on inspection. | Explore the voice notebook as a pilot idea. The checkout has no implementation evidence to inherit. |

## What ships in the starter

- Portable timer state and deterministic test cases, with separate host and device entry points.
- A small device screen and board adapter that exercise the common bring-up path.
- One command for host tests, console preview, and firmware compile, with a place to record physical evidence.
- Reusable project records, a checkout generator, an agent skill, and GitHub build verification.

The design and product-specific assets, saves, local credentials, and feature code stay with their owning projects.
