# Testing and evidence

Run from the repository root. Keep observed evidence with the date, tested revision, platform or board revision, command, and result.

Track defects, investigations, and debug-session handoffs in [BUG_REPORT.md](BUG_REPORT.md).

| Requirement | Check | Command or observation |
|---|---|---|
| SW-004 | Native logic | `pio test -e native` |
| SW-004 | Native smoke | `pio run -e native -t exec` prints the paused sample of 1500 ms. |
| SW-001 | Firmware compile | `pio run -e m5stack-stopwatch` reports successful build and memory use. |
| SW-001 | Watch cold boot | Flash the intended revision, power cycle, read the visible zero state, and record USB startup, screen geometry and PSRAM. |
| SW-002, SW-003 | Watch inputs | Start, pause, wait, resume, and reset in both states. Hold each button and check for unwanted repeat actions. |
| SW-001 | Watch recovery | Reset while USB is attached, confirm logging resumes, then cold boot on battery. |
| TPL-001 | Fresh checkout | Generate to a new directory, check stage `00`, Git root and source revision, and run the checks in the resulting checkout. |
| TPL-002 | Repeatability | Run `python tools/project.py verify` locally, then inspect the GitHub Actions job when a remote is used. |
| TPL-003 | Owner quick reference | Open `quick-reference.html` offline. Review control labels and serial instructions. Run `python tools/check_owner_card.py` for narrow/desktop layout and one-page print checks. |
| SW-005 | Bring-up evidence | Record available USB stage reports, panel geometry and PSRAM. Observe the screen and physical controls on the same boot. |
| TPL-004 | Generated module contents | Generate at a clean path with spaces. Run `check` and `verify` with each adopted module and confirm all dependencies and documentation ship. |
| TPL-005 | Generated bug report | Run `python tools/project.py check-generation`. Verify the new checkout includes the reporting instructions and has a blank issue and session log. |
| TPL-006 | Branch workflow | `python tools/project.py check-generation` checks that the new repository points to the local push guard. On GitHub, open a PR to `main` and verify that `merge-ready` reflects the core and all module jobs. |
| TPL-007 | Governance, tidiness & security | `python tools/project.py doctor`, `python tools/security_audit.py`, and `python -B -m unittest discover -s "03. Testing/host"` verify root tidiness, `.agents/skills/` ↔ `.github/skills/` parity, and 0 secret/hardcoded-path findings. |
| TPL-008 | Banner & QA gallery | `python tools/render_branding.py`, `python tools/qa_capture.py`, and `test_hygiene.py` verify `2240×720` `header-banner.png`, `468×468` RGBA transparent-corner dial captures (`01..03`), `0` console errors, `0px` horizontal overflow, `>= 44px` tap targets, and `branding.json`/`README.md`/`CHANGELOG.md` version parity. |
| TPL-009 | Lineage & upgrades | `python tools/project.py version`, `init`, `adopt`, `upgrade --check/--plan/--apply`, and `test_boilerplate_upgrade.py` verify SemVer comparison, manifest classification, changelog upgrade-notes parsing, and clean 3-way branch upgrades between tags. |
| TPL-010 | GitHub metadata, Markdown anchors & packaging | `test_hygiene.py` validates `branding.json` `github.topics` and verifies every internal Markdown link and heading `#anchor` resolves; `python tools/project.py sync-github --dry-run`, `tools/bench_hw.py --help`, and `tools/release_package.py --help` succeed cleanly. |
| TPL-012 | Clear instructions & command separation | `README.md`, `USER_MANUAL.md`, `quick-reference.html`, `tools/build_pages_hub.py`, `tools/flash_update.py`, and `05. Go-Live/RELEASE.md` follow [WRITING-GUIDE.md](../04.%20Documentation/WRITING-GUIDE.md) and [GLOSSARY.md](../04.%20Documentation/GLOSSARY.md). |
| TPL-013 | Accessible visuals and offline selector | Follow [VISUAL-GUIDE.md](../04.%20Documentation/VISUAL-GUIDE.md). Test all 16 feature selections and the script-free fallback in `companion.test.cjs`. Check both Pages routes and custom profiles in `test_pages_hub.py`. |
| TPL-014 | Documentation checks | `python tools/check_documentation.py` blocks on broken links, missing text equivalents and profile mismatches, including feature switches. Test faults in `test_documentation.py`. Use `--advisory` for optional prose review. |
| MOD-001 | Graphical profile | Run the SDL replay, compare raw RGB565 hashes, and verify round `468×468` circular RGBA PNG printscreens (`test_lvgl_replay.py`). On the watch, cold boot and exercise touch and A/B. Check round safe area and asymmetric pointer edge cases. |
| MOD-002 | Power profile | Observe USB attached, detached, and reattached. Compare estimated battery %, battery mV, USB VBUS mV, and charge state and read failures. Check sample cadence and that the timer stays responsive. |
| MOD-003 | USB setup | Verify request correlation and error handling in the browser harness. On the generated watch, read status, set brightness (saved before first frame on boot), restart, read again, and verify recovery after disconnect. |
| MOD-003 | Watch hotspot | Confirm the embedded HTML matches the desktop source. On the generated watch, check a short B reset, a near-threshold hold and a longer hold without a reset. Open `http://192.168.4.1/` from a separate client. Check the session key, rejection after a session change, reconnect, request timeout, busy vs expired 503, stop and expiry. |
| HW-C152 | Physical C152 acceptance | Record `boardRev` (`C152`), `468×468` panel, `8 MB` PSRAM, single-touch glass (`CST820B`), button A/B, and USB/battery telemetry separately for `C152`. |
| HW-C152V11 | Physical C152-V11 acceptance | Verify touch initialization, panel dimensions, PSRAM, `A`/`B` controls, and power/setup round-trips separately on `C152-V11` hardware revision when available. |

When adding hardware features, add acceptance cases that exercise their actual peripherals and conditions. Examples include unplugged sleep and wake, a real phone for BLE, Wi-Fi reconnect, recording on the device, and installing over earlier saves.

<!-- project-evidence-log -->

## Project evidence

For a new app, log evidence here for that app’s own revision.

| Date | Scope | Result |
|---|---|---|
| 2026-12-03 | Windows host, starter at `b118b75` | `python tools/project.py verify` passed. Three native tests passed. The console demo reported 1500 ms. The ESP32 build reported 22,392 bytes RAM and 531,777 bytes flash. |
| 2026-12-03 | Fresh Windows project from `b118b75` | A generated checkout in a path with spaces passed the native and firmware checks. Its independent Git repository started on `main`, its status started at stage `00`, and its stage update and duplicate-destination checks passed. |
| 2026-12-03 | HTML quick reference | Chromium rendered offline with one column at 485 px and two columns at 1094 px without horizontal overflow. Print preview produced one page. |
| 2026-12-03 | Windows, approved modules at `6b843a5` | Three portable timing tests and the console demo passed. The SDL replay passed both pointer scenarios and all six reference hashes. Six Chromium companion tests passed. The separate owner card fit both tested widths and printed on one page. The embedded companion was decoded and matched the desktop page. |
| 2026-12-03 | Generated archive at `6b843a5` | `python tools/project.py check-generation` passed for a generated directory with spaces. Verified stage, Git branch, module files, and owner card links. |
| 2026-12-03 | Generated Windows project from `6bd9411` | `python tools/project.py verify --module lvgl --module power --module setup --module setup-ap` passed from a clean checkout with spaces in its path. All five ESP32 profiles built. |
| 2026-12-03 | Default, LVGL, Power, USB Setup, and Hotspot profiles on a USB-connected C152, generated from `6bd9411` | Flash hashes verified; `board 30`, `468×468` geometry, `8,386,215` B PSRAM, `StopWatch ready`; USB `SW1` brightness persistence `142` verified across reboot; 2 MiB flash backup restored. |
| 2026-12-04 | Windows host & 5 ESP32 profiles at `91ee515` | Host, native, SDL replay, owner-card print, pinned ArduinoJson harness, and companion tests passed; physical gesture/timeout retests remain pending under `BUG-002` and `BUG-005`. |
| 2026-12-09 | Windows host + CI (`feat/branding-qa-lineage`, run `48373249054`) | `doctor`, `check`, `security_audit`, 21 host tests, owner card, companion tests, banner, `check-generation`, `%TEMP%` `init`, and all 6 CI jobs passed; authentic LVGL `lvgl-captures` imported into `qa_screenshots/01..03`. |
| 2026-12-11 | Physical C152 (`COM5`, MAC `cc:68:c7:8b:80:74`, `ESP32-S3 QFN56 v0.2`) — `v1.6.0` 5-firmware pass | Verified all 5 `*-v1.6.0-merged.bin` images (`esptool v5.7.0`, `--after watchdog-reset`): `board 30`, `468×468`, `PSRAM 8386215 B`, `[power]` telemetry, `SW1` brightness persistence (`142` across reboot), and 2 MiB backup restore. |
| 2026-12-17 | Windows and Chromium, `571d0c9` plus selector changes (TPL-012–014) | `python -B -m unittest discover -s "03. Testing/host"` passed 88 tests. `node --test "03. Testing/companion/companion.test.cjs"` passed nine, including 16 selections and fallback. `python tools/check_documentation.py` passed. Intentional broken links failed and long prose stayed advisory. |
| 2026-12-17 | Staged Pages and local QA, same revision | `python tools/qa_capture.py --skip-dials` verified the gallery in a scratch copy. Inspected selector screenshots at 360, 390, 768, 1024 and 1440 px. Checked both routes, custom paths and disabled or absent companions. `python tools/check_owner_card.py` confirmed one-page printing. Rendered ten diagrams. No physical watch tests. |

## Boilerplate Maintainer Physical Checklist (C152 & C152-V11)

Before starting physical testing:
1. Acquire the hardware lock with `python tools/project.py lock --hardware --owner "<agent>" --note "bench check"`.
2. Connect the target watch with a USB-C data cable.
3. Record the board, date, revision, method and measured outcome for each check. Leave untested cases pending.
4. After testing, release the lock with `python tools/project.py unlock --hardware --owner "<agent>"`.

Use separate records for each board. Source review and browser mocks cannot close physical checks.
If a test saves brightness, record the original value first. Restore it after the persistence check.
For HW-06, record the measured duration if available. Use native tests for exact millisecond boundaries.
For HW-07, use a second client on `StopWatch-Setup-*` at `http://192.168.4.1/`. Keep credentials out of the evidence.

| Check ID | Profile | Single Action | Observable Outcome | C152 Status | C152-V11 Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **HW-01** | `default` | Cold boot over USB and read serial monitor (`115200`). | `StopWatch ready`, `468×468` geometry, `8,386,215 B` PSRAM, `00:00.0` visible. | `observed` (`v1.6.0`, `COM5`) | `pending` |
| **HW-02a** | `default` | Press Button A while paused. | The timer starts. | observed (v1.6.0, COM5) | pending |
| **HW-02b** | `default` | Press Button A while running. | The timer pauses. | observed (v1.6.0, COM5) | pending |
| **HW-02c** | `default` | Press Button B. | Elapsed time resets on press. The running or paused state stays the same. | reset observed (v1.6.0, COM5), timing pending | pending |
| **HW-03a** | `lvgl` | Cold boot the watch. | The touch dial appears. | boot observed (v1.6.0) | pending |
| **HW-03b** | `lvgl` | Tap one touch control per trial. | Record start, pause and reset separately. | pending | pending |
| **HW-03c** | `lvgl` | Drag off a touch control before release. | The timer state stays the same. | pending | pending |
| **HW-04a** | `power` | Read a `[power]` sample on USB. | Record estimated battery %, battery mV and VBUS mV. | USB attached observed (v1.6.0) | pending |
| **HW-04b** | `power` | Disconnect USB. | Confirm battery operation. Record VBUS only if an independent readout is available. | pending | pending |
| **HW-04c** | `power` | Reconnect USB. | Serial telemetry resumes with nonzero VBUS. | pending | pending |
| **HW-05a** | `setup` | Connect the companion over USB in Chrome or Edge. | Record `panelWidth`, `psramBytes`, `touchCapable` and `boardRev`. | live browser pending | pending |
| **HW-05b** | `setup` | Save a different brightness. | The watch acknowledges the saved value. | SW1 observed (v1.6.0), browser pending | pending |
| **HW-05c** | `setup` | Restart the watch. | The saved level persists. | SW1 observed (v1.6.0), browser pending | pending |
| **HW-05d** | `setup` | Reconnect the browser. | The displayed value matches the saved level. | pending | pending |
| **HW-06a** | `setup-ap` | Release Button B before 1.6 s. | The timer resets on release. | pending | pending |
| **HW-06b** | `setup-ap` | Hold Button B through 1.6 s (`BUG-002`). | The hotspot toggles once. Release causes no reset. | pending | pending |
| **HW-07a** | `setup-ap` | Connect with the current Setup Key. | The browser displays watch diagnostics. | pending | pending |
| **HW-07b** | `setup-ap` | Try the old key in a new session. | A request with the stale key returns `403 unauthorized`. | pending | pending |
| **HW-07c** | `setup-ap` | Allow a valid session to expire. | The hotspot stops. A request caught at expiry can return `503 session_expired` before disconnect. | pending | pending |
| **HW-07d** | `setup-ap` | Reconnect with a fresh session and key. | Current diagnostics replace the disconnected state. | pending | pending |
| **HW-07e** | `setup-ap` | Test a late request body (`BUG-005`). | The watch rejects the timeout with `408`. Saved settings remain unchanged. | pending | pending |
