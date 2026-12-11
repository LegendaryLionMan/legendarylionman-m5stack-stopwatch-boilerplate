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
| MOD-001 | Graphical profile | Run the SDL replay, compare raw RGB565 hashes, and verify round `468×468` circular RGBA PNG printscreens (`test_lvgl_replay.py`). On the watch, cold boot and exercise touch and A/B. Check round safe area and asymmetric pointer edge cases. |
| MOD-002 | Power profile | Observe USB attached, detached, and reattached. Compare valid battery/VBUS and charge values and read failures. Check sample cadence and that the timer stays responsive. |
| MOD-003 | USB setup | Verify request correlation and error handling in the browser harness. On the generated watch, read status, set brightness, restart, read again, and verify recovery after disconnect. |
| MOD-003 | Watch hotspot | Confirm the embedded HTML matches the desktop source. On the generated watch, check a short B reset, a near-threshold hold and a longer hold without a reset. Open the page from a separate client. Check the session key, rejection after a session change, reconnect, request timeout, stop and expiry. |

When adding hardware features, add acceptance cases that exercise their actual peripherals and conditions. Examples include unplugged sleep and wake, a real phone for BLE, Wi-Fi reconnect, recording on the device, and installing over earlier saves.

## Home Hardware Testing Checklist (Physical C152)

> **Remote session probe (`2026-12-10`)**: `Win32_SerialPort` / `Get-PnpDevice` detected **no** Espressif USB-Serial/JTAG (`VID_303A`) COM port on this host while away from the desk (watch likely powered off, in deep battery sleep, or on a charge-only cable). Run this full hardware pass when back at home:

1. **USB Enumeration & Recovery**: Connect with a known USB-C *data* cable. If no COM port appears, hold the power button ~2 s until the internal green LED turns on, release, and re-check Device Manager / `pio device list` (or run `python tools/bench_hw.py --port COMx` for automatic `esptool watchdog_reset`).
2. **Cold Boot & Panel Bring-Up (`SW-005`)**: Flash `m5stack-stopwatch-lvgl` (or active target) and record serial output (`M5IOE1` `0x4F`, `468×468` geometry, `~8 MB` OPI PSRAM, and `StopWatch ready`), plus physical screen inspection and button `A`/`B` + touch response (`BUG-002`).
3. **Power, Sleep & USB Companion (`MOD-002`, `MOD-003`)**: Verify live battery %, battery mV, USB VBUS mV (~5000 mV attached vs `0`/absent on battery), unplugged battery light-sleep wake via `BtnA`/`BtnB`, and live Web Serial companion + SoftAP (`192.168.4.1`) setup, timeout, and session-key expiry (`BUG-003`, `BUG-004`, `BUG-005`).
4. **Hardware Lock Discipline**: While flashing or benchmarking across repos, claim the shared USB lock (`python tools/project.py lock --hardware --owner "<agent>" --note "home C152 test"`) and release with `unlock --hardware`.

## Initial template evidence

| Date | Scope | Result |
|---|---|---|
| 2026-12-03 | Windows host, starter at `b118b75` | `python tools/project.py verify` passed. Three native tests passed. The console demo reported 1500 ms. The ESP32 build reported 22,392 bytes RAM and 531,777 bytes flash. |
| 2026-12-03 | Fresh Windows project from `b118b75` | A generated checkout in a path with spaces passed the native and firmware checks. Its independent Git repository started on `main`, its status started at stage `00`, and its stage update and duplicate-destination checks passed. |
| 2026-12-03 | HTML quick reference | Chromium rendered offline with one column at 485 px and two columns at 1094 px without horizontal overflow. Print preview produced one page. |
| 2026-12-03 | Physical watch smoke test | Pending. No starter firmware was flashed during template setup. |

<!-- project-evidence-log -->

## Project evidence

For a new app, log evidence here for that app’s own revision.

| Date | Scope | Result |
|---|---|---|
| 2026-12-03 | Windows, approved modules at `6b843a5` | Three portable timing tests and the console demo passed. The SDL replay passed both pointer scenarios and all six reference hashes. Six Chromium companion tests passed. The separate owner card fit both tested widths and printed on one page. The embedded companion was decoded and matched the desktop page. |
| 2026-12-03 | Generated archive at `6b843a5` | `python tools/project.py check-generation` passed for a generated directory with spaces. Verified stage, Git branch, module files, and owner card links. |
| 2026-12-03 | Initial ESP32 profile qualification | The first multi-profile run reported build failures, including an LVGL link failure. See the clean build rerun below. |
| 2026-12-03 | Generated Windows project from `6bd9411` | `python tools/project.py verify --module lvgl --module power --module setup --module setup-ap` passed from a clean checkout with spaces in its path. All five ESP32 profiles built. The native timer tests, SDL pixel replay, one-page owner card, and six Chromium companion tests passed. The embedded hotspot page matched the desktop source. The earlier LVGL link failure did not recur in an isolated build or in this generated project. |
| 2026-12-03 | Default and LVGL profiles on a USB-connected C152, generated from `6bd9411` | PlatformIO uploads verified the flash hashes. After USB resets, both builds found the M5IOE1 at `0x4F`, detected board ID 30, reported 468×468 geometry and 8,386,215 bytes of PSRAM, and reached `StopWatch ready`. The default build submitted its first M5GFX frame and the LVGL profile submitted its first LVGL frame. Visible pixels and physical input are separate acceptance checks. |
| 2026-12-03 | USB Setup profile on the same C152, generated from `6bd9411` | The board booted and replied to correlated setup requests over COM3 at 115200 baud. It reported 100% battery, 4,116 mV battery voltage, 5,094 mV VBUS, charge state and memory values. It rejected brightness 15, accepted 142, and returned 142 after an ESP32 reset. The test then restored brightness 128. This verifies the device-side USB protocol. The Chromium checks used mocks, and the browser-to-watch flow still needs a manual run. |
| 2026-12-03 | Hotspot Setup profile on the same C152, generated from `6bd9411` | The hotspot build uploaded, booted, and passed the same USB request and brightness restart checks. The live wireless session, separate client, authorization and expiry still need physical verification. |
| 2026-12-03 | Recovery after device tests | The saved 2 MiB flash region covering all test writes was restored to the C152. Esptool verified the restored hash. |
| 2026-12-03 | Wearer check on the reloaded LVGL profile, generated from `6bd9411` | After the LVGL firmware was reloaded on the USB-connected C152, the wearer confirmed that the timer was visible and that both the physical buttons and on-screen controls worked. |
| 2026-12-04 | Windows host at `91ee515` | Three verification-workflow tests, five native tests, and six Chromium companion tests passed. The console demo paused at 1500 ms, the LVGL replay passed all six pixel hashes and its two-run comparison, and the owner card printed on one page in Chrome and Edge. A host harness with pinned ArduinoJson 7.4.3 confirmed the framing fix. |
| 2026-12-04 | Default, LVGL, Power, USB Setup, and Hotspot Setup firmware at `91ee515` | All five ESP32 profiles built. The embedded hotspot page matched the desktop companion. No firmware from this review was flashed. See [BUG-002](BUG_REPORT.md#bug-002) and [BUG-005](BUG_REPORT.md#bug-005) for the pending physical gesture and request-timeout retests. |
| 2026-12-09 | Windows host on `feat/optimize-stopwatch-template` | `project.py doctor` (`layout_ok`, 0 security findings), `project.py check`, `security_audit.py` (0 findings), 12 host `unittest` cases (round `468×468` RGBA PNG clipping, repo root tidiness, `.agents/`↔`.github/` skill parity, verification), `check_owner_card.py` (485 px & 1089 px + 1-page print), and 6 Chromium companion tests (`>= 44 px` tap target) passed. PlatformIO (`pio`), `g++`, and SDL2 (`pkg-config`) are not installed on this host; firmware/SDL2 matrix builds remain for CI. |
| 2026-12-09 | Windows host + GitHub Actions CI (`feat/branding-qa-lineage`, run `48373249054`) | `project.py doctor`, `project.py check`, `security_audit.py` (0 findings), 21 host `unittest` cases (including `TPL-008` banner/QA gallery/version parity & `TPL-009` SemVer/manifest/adopt/`init`/simulated 3-way upgrade), `check_owner_card.py`, 6 companion tests, `render_branding.py` (`2240×720`), `check-generation`, and `%TEMP%` `project.py init` smoke check passed. All 6 CI jobs (`verify`, `modules` × 4, `merge-ready`) passed on Linux; authentic LVGL 9.6 `lvgl-captures` artifact (`idle.png`, `running.png`, `paused.png`) imported into `qa_screenshots/01..03` via `qa_capture.py --lvgl-dir` and visually verified. |
| 2026-12-11 | Physical C152 (`COM5`, MAC `cc:68:c7:8b:80:74`, `ESP32-S3 QFN56 v0.2`, `16 MB` QIO Flash, `8 MB` OPI PSRAM) — `v1.6.0` 5-firmware pass | Backed up `0x0..0x200000` (`2 MiB`, SHA-256 verified), flashed & MD5-verified all 5 `*-v1.6.0-merged.bin` release assets (`esptool v5.7.0`, `--after watchdog-reset`): `m5stack-stopwatch`, `m5stack-stopwatch-power`, and `m5stack-stopwatch-setup` logged `board 30`, `468 x 468`, `PSRAM 8386215 bytes`, and `StopWatch ready`; `power` emitted 4 `[power]` samples (`100%`, `4144..4146 mV`, `vbus_mv=4972`); `setup` (`freeDramBytes=353620`) and `setup-ap` (`freeDramBytes=319596`) both passed full `SW1` round-trip (`hello`, `diagnostics.get`, reject `15`, set `142`, **persisted `142` across full NVS reboot**, restored `128`); `m5stack-stopwatch-lvgl` flashed & exited download mode cleanly (`esptool --before no-reset read-mac` returned `rc=2` with zero panic/WDT loops; startup lines completed before `COM5` reopened and visual/touch/SoftAP checks remain manual). Restored `2 MiB` backup & verified live `PIXELPOCKET COLOUR` (`lv=25`) recovery. |
