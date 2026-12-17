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
| TPL-013 | Accessible visuals & offline firmware selector | [VISUAL-GUIDE.md](../04.%20Documentation/VISUAL-GUIDE.md) standards apply; Mermaid flows include written equivalents; `04. Documentation/firmware-selector.html` runs offline with zero external requests and passes multi-viewport layout/focus/reduced-motion checks. |
| TPL-014 | Documentation checks | `python tools/check_documentation.py` blocks on missing assets, broken anchors, profile-flag mismatches, and missing text equivalents (`test_documentation.py`); `python tools/check_documentation.py --advisory` reports prose suggestions without blocking CI. |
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

## Boilerplate Maintainer Physical Checklist (C152 & C152-V11)

Before starting physical testing:
1. Acquire the hardware lock: `python tools/project.py lock --hardware --owner "<agent>" --note "bench check"`.
2. Connect the target watch with a USB-C *data* cable (if dark or unresponsive, hold Power ~2 s until the green LED lights up, then release).
3. Record each check separately below (`observed` with date, revision, and measured output vs. `pending`). Never carry `C152` results over as `C152-V11` evidence or close physical checks via documentation review.
4. Release the lock when finished: `python tools/project.py unlock --hardware --owner "<agent>"`.

| Check ID | Profile | Single Action | Observable Outcome | C152 Status | C152-V11 Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **HW-01** | `default` | Cold boot over USB and read serial monitor (`115200`). | `StopWatch ready`, `468×468` geometry, `8,386,215 B` PSRAM, `00:00.0` visible. | `observed` (`v1.6.0`, `COM5`) | `pending` |
| **HW-02** | `default` | Press Btn A (`Start`/`Pause`) and short Btn B (`Reset`). | Timer starts/pauses on A and resets on B preserving state. | `observed` (`v1.6.0`, `COM5`) | `pending` |
| **HW-03** | `lvgl` | Cold boot, tap `A Start`/`Pause`, `B Reset`, and drag off a button. | Touch matches Btn A/B; drag-off cancels tap without toggle. | `observed` (`v1.6.0` boot); drag-cancel `pending` | `pending` |
| **HW-04** | `power` | Sample `[power]` with USB attached, then detach and reattach USB. | Battery % (est.)/mV update cleanly; VBUS toggles nonzero ↔ `0 mV`. | USB attached `observed` (`v1.6.0`); detach/reattach `pending` | `pending` |
| **HW-05** | `setup` | Connect `companion/index.html` over USB Web Serial (`Chrome`/`Edge`), save brightness, restart watch, reconnect. | Telemetry renders (`panelWidth`, `psramBytes`, `touchCapable`, `boardRev`), saved brightness persists across restart. | `SW1` brightness persistence `observed` (`v1.6.0`); E02 live browser view `pending` | `pending` |
| **HW-06** | `setup-ap` | Hold Btn B for `1599 ms`, `1600 ms`, `1601 ms` (`BUG-002`). | `< 1.6 s` resets on release; `>= 1.6 s` toggles hotspot without resetting timer. | `pending` | `pending` |
| **HW-07** | `setup-ap` | Join `StopWatch-Setup-*`, open `http://192.168.4.1/`, test key expiry and reconnect (`BUG-005`). | Valid Setup Key connects; expired/rotated session returns `503`, clears UI, and allows clean reconnect. | `pending` | `pending` |

## VIS-001 · Visual regression checks

Run `python tools/check_visuals.py` and `python tools/check_owner_card.py --responsive`.
Inspect the README at normal display size. Verify all controls against firmware before claiming hardware acceptance.

2026-12-17 · VIS-001 on 571d0c9 with the proposed guide changes. Windows and Chromium passed six viewport checks from 360 to 1440 px, keyboard printing and one A4 page. The visual audit and documentation check passed. Device behavior remains unverified.
