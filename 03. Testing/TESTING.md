# Testing and evidence

Run from the repository root. Keep observed evidence with the date, tested revision, platform or board revision, command, and result.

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
| TPL-003 | Owner quick reference | Open `quick-reference.html` offline. Check the control labels, serial instructions, narrow-screen layout, and print output. |

When adding hardware features, add acceptance cases that exercise their actual peripherals and conditions. Examples include unplugged sleep and wake, a real phone for BLE, Wi-Fi reconnect, recording on the device, and installing over earlier saves.

## Initial template evidence

| Date | Scope | Result |
|---|---|---|
| 2026-12-03 | Windows host, starter at `b118b75` | `python tools/project.py verify` passed. Three native tests passed. The console demo reported 1500 ms. The ESP32 build reported 22,392 bytes RAM and 531,777 bytes flash. |
| 2026-12-03 | Fresh Windows project from `b118b75` | A generated checkout in a path with spaces passed the native and firmware checks. Its independent Git repository started on `main`, its status started at stage `00`, and its stage update and duplicate-destination checks passed. |
| 2026-12-03 | HTML quick reference | Chromium rendered offline with one column at 485 px and two columns at 1094 px without horizontal overflow. Print preview produced one page. |
| 2026-12-03 | Physical watch smoke test | Pending. No starter firmware was flashed during template setup. |

## Project evidence

For a new app, log evidence here for that app’s own revision.
