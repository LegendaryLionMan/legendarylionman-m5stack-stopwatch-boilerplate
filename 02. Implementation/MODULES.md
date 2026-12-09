# Optional StopWatch modules

The `m5stack-stopwatch` firmware and `native` console demo are the default. A generated project carries each profile under its own PlatformIO environment. Choose the one you need at build time. The Setup profiles include the power adapter.

| Module | Check | Device profile | Physical verification |
|---|---|---|---|
| LVGL/SDL | `python tools/project.py verify --module lvgl` | `m5stack-stopwatch-lvgl` | USB boot and 468×468 geometry confirmed. Wearer confirmed the visible timer, physical buttons and on-screen controls. Battery cold boot pending. |
| Power telemetry | `python tools/project.py verify --module power` | `m5stack-stopwatch-power` | Battery and VBUS sampled with USB attached using the Setup profile. Battery-only readings and attach/detach transitions pending. |
| USB setup | `python tools/project.py verify --module setup` | `m5stack-stopwatch-setup` | Device-side USB and brightness persistence confirmed on the initial profile. The revised parser passed host checks. Browser-to-watch connection pending. |
| Hotspot setup | `python tools/project.py verify --module setup-ap` | `m5stack-stopwatch-setup-ap` | Boot and USB setup fallback confirmed on the initial profile. The revised B handler and key recovery passed native and browser checks. Live Wi-Fi, request timeout, expiry and gesture retest pending. |

Each hardware-dependent profile needs a fresh device test from a generated project before it qualifies as ready to enable. See [Testing](../03.%20Testing/TESTING.md) for the acceptance checks.

## LVGL/SDL preview

Install SDL2 development headers and `pkg-config` alongside the host compiler. On Windows, keep the compiler, SDL2 and pkg-config from the same MSYS2 UCRT64 environment on PATH. On Ubuntu the development package is `libsdl2-dev`.

```powershell
pio run -e native-lvgl -t exec
python tools/project.py verify --native-only --module lvgl
python tools/project.py verify --native-only --module lvgl --capture-dir .tmp/lvgl-shots
```

Click the controls on the preview. The graphical profile keeps the same portable timer as the console build. LVGL lays out and updates the view on both targets. The native path presents it in SDL2; the watch path uses RGB565 partial drawing and queries the real dimensions. The replay drives real SDL mouse events, compares raw RGB565 pixel hashes for determinism, and saves round `468×468` circular RGBA PNG printscreens with transparent corners (pass `--shape square` to `tools/lvgl_replay.py` only when inspecting the raw rectangular framebuffer). The starter's native preview uses a 468×468 fixture.

**Source lineage.** Casio `src/hw/device_display.cpp` demonstrated stride-aware PSRAM buffers and the shared hardware bring-up. Bear Watch's `src/main_native.cpp` and `tools/qa_native.ps1` demonstrated pointer events and replay. Pixel Pocket Color's `src/main_native.cpp` demonstrated deterministic state and reviewed references.

## Power and boot diagnostics

Use the Power profile to sample official M5Unified battery level, battery voltage, VBUS and charging, plus internal and PSRAM free bytes. Numeric fields use `-1` when unavailable. A VBUS value of zero means the PMIC confirmed no USB supply. Charge state has a separate validity indicator. The module samples at a fixed interval, with no automatic sleep or clock-speed changes.

Open a 115200 baud serial monitor for bring-up and periodic power readings. A successful boot record establishes software reached the display path. Check the visible face and physical inputs on the device.

**Source lineage.** Radio Watch and Casio `src/hw/device_power.cpp` demonstrated M5Unified power reads and memory diagnostics. Bear Watch `src/main_esp32.cpp` demonstrated compact startup state and USB evidence. See the [official tools and API map](../04.%20Documentation/M5STACK-ECOSYSTEM.md).

## Browser setup

Open [the setup companion](../companion/index.html) in desktop Chrome or Edge. Close the serial monitor before choosing the USB device. The watch must run the Setup profile. Read current settings and power status, then use **Save brightness** to change the watch and persist the setting.

The Hotspot profile contains the same HTML as the desktop companion. Hold B for about 1.6 seconds to start or stop a short local setup session. A short press still resets the timer when released. Follow the access instructions in the directly attached USB serial output. Join the watch's Wi-Fi from a second client, then use the setup key printed for that session. Disconnect from the watch network when finished. The default firmware, LVGL profile and USB Setup profile leave the hotspot off.

For browser checks, use Node.js 22 or later and an installed compatible version of Chrome or Chromium.

```powershell
npm --prefix "03. Testing/companion" ci
python tools/project.py verify --native-only --module setup
```

**Source lineage.** Bear Watch `companion/quick-reference.html`, `tools/embed_companion.py` and `tests/companion/browser.mjs` demonstrated a single HTML source, embedded distribution and simulated browser transports. Casio `quick-reference.html` and `src/hw/device_portal.cpp` demonstrated matching replies to requests and gating hotspot access. The template's command set covers brightness and power status.
