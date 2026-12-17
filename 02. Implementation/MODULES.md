# Optional StopWatch modules

The `m5stack-stopwatch` firmware and `native` console demo are the default. A generated project carries each profile under its own PlatformIO environment. Choose the one you need at build time. The Setup profiles include the power adapter.

| Module | Check | Device profile | Physical verification |
|---|---|---|---|
| LVGL/SDL | `python tools/project.py verify --module lvgl` | `m5stack-stopwatch-lvgl` | USB boot and 468×468 geometry confirmed. Wearer confirmed the visible timer, physical buttons and on-screen controls. Battery cold boot pending. |
| Power telemetry | `python tools/project.py verify --module power` | `m5stack-stopwatch-power` | Battery and VBUS sampled with USB attached using the Setup profile. Battery-only readings and attach/detach transitions pending. |
| USB setup | `python tools/project.py verify --module setup` | `m5stack-stopwatch-setup` | Device-side USB and brightness persistence confirmed on the initial profile. The revised parser passed host checks. Browser-to-watch connection pending. |
| Hotspot setup | `python tools/project.py verify --module setup-ap` | `m5stack-stopwatch-setup-ap` | Boot and USB setup fallback confirmed on the initial profile. The revised B handler and key recovery passed native and browser checks. Live Wi-Fi, request timeout, expiry and gesture retest pending. |

Each hardware-dependent profile needs a fresh device test from a generated project before it qualifies as ready to enable. See [Testing](../03.%20Testing/TESTING.md) for the acceptance checks, or open the offline [Firmware Selector](../04.%20Documentation/firmware-selector.html) to compare options without flashing.

```mermaid
flowchart TD
  Start["Pick a starter profile"] --> Touch{"Need glass touch UI?"}
  Touch -- "Yes" --> Extra{"Also need power or setup?"}
  Extra -- "No" --> LVGL["m5stack-stopwatch-lvgl<br/>(Touch + SDL2 replay · USB serial diagnostics only)"]
  Extra -- "Yes" --> Custom["Unsupported prebuilt mix — combine modules in derived platformio.ini"]
  Touch -- "No" --> AP{"Need Watch Hotspot (192.168.4.1)?"}
  AP -- "Yes" --> SetupAP["m5stack-stopwatch-setup-ap<br/>(Power + USB setup + Hotspot)"]
  AP -- "No" --> USB{"Need USB Web Serial setup?"}
  USB -- "Yes" --> Setup["m5stack-stopwatch-setup<br/>(Power + USB setup only)"]
  USB -- "No" --> Pwr{"Need battery & VBUS logs?"}
  Pwr -- "Yes" --> Power["m5stack-stopwatch-power"]
  Pwr -- "No" --> Default["m5stack-stopwatch (Default)"]
```

**Written equivalent:**
1. Need touchscreen dials (`LVGL`) only → choose `m5stack-stopwatch-lvgl`.
2. Need touchscreen dials *plus* power or setup → no single starter profile combines them; combine modules in your derived app's `platformio.ini`.
3. Need Watch Hotspot (`192.168.4.1`) → choose `m5stack-stopwatch-setup-ap` (includes USB setup and power telemetry).
4. Need USB Web Serial setup without hotspot → choose `m5stack-stopwatch-setup` (includes power telemetry).
5. Need battery/VBUS serial logs only → choose `m5stack-stopwatch-power`; otherwise use `m5stack-stopwatch`.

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

Open [the setup companion](../companion/index.html) in desktop Chrome or Edge. Close the serial monitor before choosing the USB device. Both `setup` and `setup-ap` support USB setup, whereas only `setup-ap` serves the Watch Hotspot at `http://192.168.4.1/`.

```mermaid
sequenceDiagram
  participant User as Browser Companion
  participant USB as USB Web Serial (setup & setup-ap)
  participant AP as Watch Hotspot 192.168.4.1 (setup-ap only)
  User->>USB: SW1 hello / diagnostics.get / settings.set
  USB-->>User: Correlated SW1 {id, ok, data}
  Note over User,AP: Hold Btn B ~1.6 s on setup-ap to start WPA2 SoftAP
  User->>AP: POST with session X-Setup-Key
  AP-->>User: 200 OK (valid) / 403 / 503 expired (clear state & reconnect)
```

**Written setup communication steps:**
1. On `setup` or `setup-ap`, connect over USB Web Serial (`companion/index.html`) after closing any serial monitor, read diagnostics, and use **Save brightness** to persist brightness to NVS.
2. On `setup-ap` only, hold Button B for `~1.6 s` to start or stop the ephemeral WPA2 Watch Hotspot (`192.168.4.1`), read the one-time Setup Key from USB serial, and enter it in the second client's browser; if the session expires (`503`) or rejects a key, clear live readings and reconnect cleanly.

For browser checks, use Node.js 22 or later and an installed compatible version of Chrome or Chromium.

```powershell
npm --prefix "03. Testing/companion" ci
python tools/project.py verify --native-only --module setup
```

**Source lineage.** Bear Watch `companion/quick-reference.html`, `tools/embed_companion.py` and `tests/companion/browser.mjs` demonstrated a single HTML source, embedded distribution and simulated browser transports. Casio `quick-reference.html` and `src/hw/device_portal.cpp` demonstrated matching replies to requests and gating hotspot access. The template's command set covers brightness and power status.
