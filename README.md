<p align="center">
  <img src="04.%20Documentation/header-banner.png" alt="M5Stack StopWatch Boilerplate — Starter Firmware, LVGL 9.6 Preview & Offline Setup Companion" width="100%">
</p>

<h1 align="center">M5Stack StopWatch Boilerplate</h1>

<p align="center">
  A production-grade <strong>GitHub Template Repository</strong> for building <strong>M5Stack StopWatch C152 (ESP32-S3R8 · 468×468 AMOLED)</strong> applications — pairing a portable GNU++17 timer core, native SDL2 + LVGL 9.6 preview, power telemetry, USB Web Serial &amp; Wi-Fi hotspot setup companion, printable owner card, and manifest-driven boilerplate upgrades across every AI coding harness.
</p>

<p align="center">
  <a href="https://github.com/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate/releases/tag/v1.7.8"><img src="https://img.shields.io/badge/release-v1.7.8-f0c53c?style=for-the-badge" alt="Release v1.7.8"></a>
  <a href="https://github.com/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate/actions/workflows/verify.yml"><img src="https://img.shields.io/github/actions/workflow/status/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate/verify.yml?branch=main&label=CI%20verify&style=for-the-badge" alt="CI Verify Status"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-38bdf8?style=for-the-badge" alt="MIT License"></a>
  <img src="https://img.shields.io/badge/hardware-M5Stack%20StopWatch%20(ESP32--S3)-0f1b2e?style=for-the-badge" alt="M5Stack StopWatch ESP32-S3">
  <img src="https://img.shields.io/badge/UI-LVGL%209.6%20%2B%20M5GFX-137f8e?style=for-the-badge" alt="LVGL 9.6 and M5GFX">
  <img src="https://img.shields.io/badge/build-PlatformIO-4ade80?style=for-the-badge" alt="PlatformIO">
</p>

<p align="center">
  <a href="#visual-preview">Visual Preview</a> ·
  <a href="#quick-start">Quick Start</a> ·
  <a href="#built-with-this-boilerplate">Built with This Boilerplate</a> ·
  <a href="#boilerplate-lineage--upgrades">Boilerplate Upgrades</a> ·
  <a href="#technical-deep-dive">Technical Deep Dive</a> ·
  <a href="#versioning--releases">Releases</a>
</p>

---

<!-- screen-map:start -->
## Screen Elements Map

<p align="center">
  <img src="04.%20Documentation/screen-elements-map.png" width="100%" alt="StopWatch · Running timer with numbered features listed below">
</p>

<details>
<summary>Read the numbered screen guide</summary>

1. **Timer face** — The starter app measures elapsed time.
2. **Elapsed time** — Read minutes, seconds and tenths.
3. **Pause or resume** — Press A to pause. Press again to resume.
4. **Tenths** — The final digit counts tenths of a second.
5. **Timer state** — RUNNING counts up. PAUSED holds the reading.
6. **Reset** — Press B to zero the time. The running state stays the same.

With LVGL, tap the two on-screen buttons. With setup-ap, hold B for about 1.6 seconds to toggle the setup hotspot.

</details>
<!-- screen-map:end -->

## Visual Preview

Every repository built from this boilerplate includes deterministic circular `468×468` RGBA watch captures, a single-page printable [`quick-reference.html`](quick-reference.html), and a responsive zero-CDN [`companion/index.html`](companion/index.html) setup hub verified across mobile and desktop viewports:

| Watch Idle (`468×468` Round RGBA) | Watch Running (`468×468` Round RGBA) | Watch Paused (`468×468` Round RGBA) |
| :---: | :---: | :---: |
| <img src="qa_screenshots/01_watch_idle.png" width="210" alt="Watch Idle Dial"> | <img src="qa_screenshots/02_watch_running.png" width="210" alt="Watch Running Dial"> | <img src="qa_screenshots/03_watch_paused.png" width="210" alt="Watch Paused Dial"> |
| **IDLE**: Cold-boot `00:00.0` `PAUSED` face with `A  Start` (`#c8f690`) &amp; `B  Reset` (`#2b333a`). | **RUNNING**: Active `RUNNING` readout (`#c8f690`) with `A  Pause` toggle and `468×468` circular mask. | **PAUSED**: Held elapsed time in `PAUSED` state ready to resume (`A`) or reset (`B`). |

| Printable Quick Reference (`1120×850`) | Setup Companion · Mobile (`390×844`) | Setup Companion · Desktop (`1280×800`) |
| :---: | :---: | :---: |
| <img src="qa_screenshots/04_quick_reference.png" width="260" alt="Printable Owner Quick Reference"> | <img src="qa_screenshots/05_companion_mobile.png" width="165" alt="Mobile Setup Companion"> | <img src="qa_screenshots/06_companion_desktop.png" width="260" alt="Desktop Setup Companion"> |
| **OWNER CARD**: Offline single-page print layout documenting button controls &amp; USB startup checks. | **MOBILE COMPANION**: `≥ 44×44 px` touch targets, `0px` overflow, live battery/VBUS/PSRAM telemetry. | **DESKTOP COMPANION**: Web Serial &amp; hotspot (`192.168.4.1`) setup with live brightness preview. |

---

## Quick Start

### Option A — GitHub "Use this template" + `project.py init` (Recommended)

Click **Use this template** on GitHub (or create with `gh`), clone your new repo, and initialize it in place:

```powershell
gh repo create m5stack-stopwatch-myapp --template LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate --public --clone
cd m5stack-stopwatch-myapp

python tools/project.py init "My Watch App"
python tools/project.py status
```

`init` sets `project-status.json` to Stage `00` with full `boilerplate` lineage, resets `03. Testing/BUG_REPORT.md`, `03. Testing/TESTING.md`, and `CHANGELOG.md` (`v0.1.0`), updates `tools/branding.json` + `README.md`, re-renders `04. Documentation/header-banner.png`, and enables `.githooks/pre-push` (pass `--skip-banner` to skip banner rendering).

### Option B — Local Clone + `project.py new`

From a committed copy of this boilerplate:

```powershell
python tools/project.py new "My Watch App" ../m5stack-stopwatch-myapp
cd ../m5stack-stopwatch-myapp
python tools/project.py status
```

On the source boilerplate itself, `python tools/project.py check-generation` validates a fresh checkout generated from committed `HEAD`.

### Run Safe Local & Workflow Commands

Choose only the command group matching what you want to touch. Offline host checks never modify GitHub settings, release versions, or a connected watch.

#### 1. Read-Only Local Checks (Safe on Any Checkout)

```powershell
# Inspect repository health, .githooks, skill parity & installed toolchains
python tools/project.py doctor --offline
python tools/project.py check
python tools/check_documentation.py
python tools/check_documentation.py --advisory
python tools/security_audit.py
python tools/security_gate.py --profile stopwatch --offline --fail-on high

# Host unit tests, owner-card print/layout check & Web Serial/hotspot companion tests
python -B -m unittest discover -s "03. Testing/host"
python tools/check_owner_card.py
node --test "03. Testing/companion/companion.test.cjs"

# Native tests & offline compilation (no device write; requires PlatformIO Core + g++ / SDL2)
python tools/project.py verify --native-only
python tools/project.py verify
python tools/project.py verify --module lvgl --capture-dir .tmp/lvgl-captures
```

#### 2. Local Generated Files & Packaging (Writes Only Under This Checkout)

```powershell
# Regenerate hero banner, OpenGraph social preview & 6-shot browser QA gallery
python tools/render_branding.py
python tools/render_branding.py --social-preview .tmp/social-preview.png
python tools/qa_capture.py --skip-dials

# Package firmware binaries + SHA256SUMS.txt locally (versions are managed by release CI on merge)
python tools/release_package.py --version vX.Y.Z --all
```

#### 3. Physical Watch Operations (Contacts USB-Attached StopWatch)

```powershell
# Acquire hardware lock before serial/flash work, and release when finished
python tools/project.py lock --hardware --owner "you" --note "C152 bench check"

# Read COM port diagnostics (no flash write)
python tools/bench_hw.py --port COM3

# Dry run OTA check (contacts watch over SW1 + esptool read_flash; no flash write)
python tools/flash_update.py --port COM3 --package m5stack-stopwatch-setup-vX.Y.Z-firmware.bin --metadata release-metadata.json --profile m5stack-stopwatch-setup --dry-run

# Data-preserving OTA update (stop if any check fails; Fresh Install via Web Flasher erases NVS 0x9000-0xDFFF)
python tools/flash_update.py --port COM3 --package m5stack-stopwatch-setup-vX.Y.Z-firmware.bin --metadata release-metadata.json --profile m5stack-stopwatch-setup

python tools/project.py unlock --hardware --owner "you"
```

#### 4. Remote GitHub Administration (Changes Live GitHub Settings)

```powershell
# Preview first, then apply branding.json metadata, Discussions, security settings, and main protection
python tools/project.py sync-github --dry-run --protect-main
python tools/project.py sync-github --protect-main
```

> [!TIP]
> Not sure which firmware to flash? Open the read-only [Offline Firmware Selector](04.%20Documentation/firmware-selector.html) first (no watch connection or flash write), then use the hosted [Owner Hub (GitHub Pages)](https://legendarylionman.github.io/legendarylionman-m5stack-stopwatch-boilerplate/) or [`companion/index.html`](companion/index.html), and read [HARDWARE-PLAYBOOK.md](04.%20Documentation/HARDWARE-PLAYBOOK.md) for verified C152 hardware patterns.

See [USER_MANUAL.md](04.%20Documentation/USER_MANUAL.md) for the full owner &amp; developer guide, [DEVELOPMENT.md](04.%20Documentation/DEVELOPMENT.md) for C152 bring-up/flashing, and [TESTING.md](03.%20Testing/TESTING.md) for hardware evidence rules.

---

## Built with This Boilerplate

Public **M5Stack StopWatch (`m5stack-stopwatch-*`)** repositories showcasing this architecture and visual standard (see [04. Documentation/PROJECTS.md](04.%20Documentation/PROJECTS.md) — private repositories are omitted unless opted in):

<table>
  <tr>
    <td width="440" align="center" valign="middle">
      <a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-casio">
        <img src="https://raw.githubusercontent.com/LegendaryLionMan/m5stack-stopwatch-casio/main/docs/header-banner.png" alt="Casio F-91W Smart Watch Face Banner" width="420">
      </a>
    </td>
    <td valign="middle">
      <p><strong><a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-casio">Casio F-91W Smart Watch Face</a></strong> — <code>adopted</code> (pre-boilerplate reference)</p>
      <p>~49 FPS retro LCD watch face with live Open-Meteo weather, 5-lap chrono, Pomodoro timer, DST-aware alarm, and Web Setup Hub.</p>
    </td>
  </tr>
  <tr>
    <td width="440" align="center" valign="middle">
      <a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-bearwatch">
        <img src="https://raw.githubusercontent.com/LegendaryLionMan/m5stack-stopwatch-bearwatch/main/docs/header-banner-trend.png" alt="Bear Watch Market Dashboard Banner" width="420">
      </a>
    </td>
    <td valign="middle">
      <p><strong><a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-bearwatch">Bear Watch (Market Dashboard)</a></strong> — <code>adopted</code> (pre-boilerplate reference)</p>
      <p>Wi-Fi stock, DAX index, and crypto dashboard with live session line/candlestick charts, movement alerts, and a Web Setup Hub.</p>
    </td>
  </tr>
  <tr>
    <td width="440" align="center" valign="middle">
      <a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-ampwatch">
        <img src="https://raw.githubusercontent.com/LegendaryLionMan/m5stack-stopwatch-ampwatch/main/04.%20Documentation/header-banner.png" alt="AMP Watch Web Radio Banner" width="420">
      </a>
    </td>
    <td valign="middle">
      <p><strong><a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-ampwatch">AMP Watch (Winamp Web Radio)</a></strong> — <code>boilerplate v1.1.0</code></p>
      <p>Winamp <code>base-2.91.wsz</code> inspired Wi-Fi MP3/AAC radio player with 46-brick bezel spectrum visualizers, DSP EQ, and <code>ES8311</code> speaker output.</p>
    </td>
  </tr>
  <tr>
    <td width="440" align="center" valign="middle">
      <a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-pixelpocketcolor">
        <img src="https://raw.githubusercontent.com/LegendaryLionMan/m5stack-stopwatch-pixelpocketcolor/main/04.%20Documentation/header-banner.png" alt="PIXELPOCKET COLOUR Virtual Pet Banner" width="420">
      </a>
    </td>
    <td valign="middle">
      <p><strong><a href="https://github.com/LegendaryLionMan/m5stack-stopwatch-pixelpocketcolor">PIXELPOCKET COLOUR (Virtual Pet)</a></strong> — <code>boilerplate v1.2.0</code></p>
      <p>Retro 8-bit virtual pet with 10 evolving species, 3 round mini-games, <code>BMI270</code> step care, burn-in-safe <code>#000000</code> AOD, dual-slot CRC NVS saves, and USB Web Serial companion.</p>
    </td>
  </tr>
</table>

---

## Boilerplate Lineage & Upgrades

Every derived project records its upstream boilerplate version and commit SHA in `project-status.json`. Check for upstream updates and apply manifest-classified patches safely on a branch without touching your app firmware or requirements:

```powershell
# Compare recorded boilerplate version against latest GitHub release
python tools/project.py version

# Inspect CHANGELOG release & upgrade notes between your version and latest
python tools/project.py upgrade --check

# Preview managed / merge / project-owned file diffs
python tools/project.py upgrade --plan

# Audit all public m5stack-stopwatch-* sibling repos at once
python tools/project.py fleet --markdown

# Mark repository or shared C152 hardware IN WORK while an agent session runs
python tools/project.py lock --owner "codex" --note "active session" --github
python tools/project.py unlock --github

# Apply updates on a new branch via 3-way merge
python tools/project.py upgrade --apply
```

Existing pre-boilerplate projects can record a starting baseline with `python tools/project.py adopt --version 1.1.0`. See [04. Documentation/BOILERPLATE-UPGRADES.md](04.%20Documentation/BOILERPLATE-UPGRADES.md) for the full contract.

---

## Technical Deep Dive

<details>
<summary><strong>1. Architecture, Lifecycle Stages (00–05) &amp; Multi-Harness Governance</strong></summary>

```mermaid
flowchart LR
  Core["Portable C++ Core<br/>(stopwatch.cpp)"] --> Adapter["C152 Board Adapter<br/>(M5IOE1 / CO5300 / M5PM1)"]
  Core --> Native["Native Tests &amp; SDL2 Replay<br/>(468×468 Round RGBA)"]
  Adapter --> Modules["Optional Modules<br/>(LVGL 9.6 · Power · Setup · AP)"]
  Modules --> Hub["Owner Hub &amp; Companion<br/>(quick-reference.html · companion/)"]
  Native --> CI["GitHub Actions<br/>(verify · release.yml · pages.yml)"]
```

| Layer | Files | Purpose |
| :--- | :--- | :--- |
| **Lifecycle (`00`–`05`)** | [`project-status.json`](project-status.json), [`REQUIREMENTS.md`](00.%20Requirements/REQUIREMENTS.md), [`PLAN.md`](01.%20Planning/PLAN.md), [`02. Implementation/`](02.%20Implementation/README.md), [`TESTING.md`](03.%20Testing/TESTING.md), [`DEVELOPMENT.md`](04.%20Documentation/DEVELOPMENT.md), [`RELEASE.md`](05.%20Go-Live/RELEASE.md) | Stage tracking, stable requirement IDs, architecture boundaries, evidence &amp; bug log, release checklist |
| **Multi-Harness Governance** | [`AGENTS.md`](AGENTS.md), [`STRUCTURE-POLICY.md`](04.%20Documentation/STRUCTURE-POLICY.md), [`CLAUDE.md`](CLAUDE.md), [`GEMINI.md`](GEMINI.md), [`.github/copilot-instructions.md`](.github/copilot-instructions.md) | Single canonical rulebook + thin harness pointers + root-tidiness allowlist (`AP1–AP6`) |
| **Branding, QA &amp; Tooling** | [`tools/project.py`](tools/project.py), [`render_branding.py`](tools/render_branding.py), [`qa_capture.py`](tools/qa_capture.py), [`build_pages_hub.py`](tools/build_pages_hub.py), [`bench_hw.py`](tools/bench_hw.py), [`release_package.py`](tools/release_package.py), [`boilerplate_upgrade.py`](tools/boilerplate_upgrade.py), [`security_audit.py`](tools/security_audit.py) | `init`/`new`/`sync-github`, `2240×720` banner + social preview, 6-shot QA, Pages ESP Web Tools flasher, COM bench, `.bin` packaging, 3-way upgrades |
| **Firmware &amp; Stack Docs** | [`02. Implementation/firmware/`](02.%20Implementation/firmware/), [`platformio.ini`](platformio.ini), [`HARDWARE-PLAYBOOK.md`](04.%20Documentation/HARDWARE-PLAYBOOK.md), [`STACK-REFERENCE.md`](04.%20Documentation/STACK-REFERENCE.md) | Portable C++ stopwatch core isolated from `M5IOE1`/`CO5300`/`M5PM1` hardware adapters, full C152 pinmap/power/partitions, and [`lvgl.io/docs/open`](https://lvgl.io/docs/open) guide |
| **Owner Card &amp; Companion** | [`quick-reference.html`](quick-reference.html), [`companion/index.html`](companion/index.html) | Casio-grade printable owner card + offline Web Serial &amp; SoftAP (`192.168.4.1`) setup companion |

#### Build Your Next Feature (Quick Router)

| Feature Goal | Synced Skill | Playbook &amp; Reference Implementations |
| :--- | :--- | :--- |
| **Circular `468×468` LVGL UI &amp; `~49 FPS` Partial Redraws** | [`stopwatch-ui-layout`](.agents/skills/stopwatch-ui-layout/SKILL.md) | [`lvgl.io/docs/open`](https://lvgl.io/docs/open) · [Playbook §2](04.%20Documentation/HARDWARE-PLAYBOOK.md#2-lvgl-96--m5gfx-performance-rules) · [casio](https://github.com/LegendaryLionMan/m5stack-stopwatch-casio) · [M5StopWatch-Flux](https://github.com/robustonian/M5StopWatch-Flux) |
| **Power Telemetry, `80/240 MHz` Scaling &amp; USB-Safe Sleep** | [`stopwatch-power-telemetry`](.agents/skills/stopwatch-power-telemetry/SKILL.md) | [Playbook §3](04.%20Documentation/HARDWARE-PLAYBOOK.md#3-cpu-scaling-zero-lag-input--usb-safe-sleep) · [M5StopWatch-PowerDemo](https://github.com/m5stack/M5StopWatch-PowerDemo) |
| **`BMI270` IMU Gestures, `M5IOE1` Haptics &amp; `ES8311` Audio** | [`stopwatch-sensors-audio`](.agents/skills/stopwatch-sensors-audio/SKILL.md) | [Playbook §4](04.%20Documentation/HARDWARE-PLAYBOOK.md#4-compute-radios-audio-es8311--usb-serial-invariants) · [ampwatch](https://github.com/LegendaryLionMan/m5stack-stopwatch-ampwatch) · [pixelpocketcolor](https://github.com/LegendaryLionMan/m5stack-stopwatch-pixelpocketcolor) · [M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) |
| **NVS Persistence, Secret Safety &amp; 3-Strike Safe Mode** | [`stopwatch-storage-safemode`](.agents/skills/stopwatch-storage-safemode/SKILL.md) | [Playbook §5](04.%20Documentation/HARDWARE-PLAYBOOK.md#5-storage-crash-guard--hardware-bench-workflow) · [casio](https://github.com/LegendaryLionMan/m5stack-stopwatch-casio) · [bearwatch](https://github.com/LegendaryLionMan/m5stack-stopwatch-bearwatch) |
| **Owner Card, SVG Screen Map &amp; Web Serial/SoftAP Hub** | [`stopwatch-quick-reference`](.agents/skills/stopwatch-quick-reference/SKILL.md) | [`quick-reference.html`](quick-reference.html) · [`companion/index.html`](companion/index.html) |

#### Synced Agent Skills (`.agents/skills/` ↔ `.github/skills/`)

See [04. Documentation/SKILLS.md](04.%20Documentation/SKILLS.md): [`stopwatch-project`](.agents/skills/stopwatch-project/SKILL.md) · [`maintain-project-docs`](.agents/skills/maintain-project-docs/SKILL.md) · [`boilerplate-upgrade`](.agents/skills/boilerplate-upgrade/SKILL.md) · [`boilerplate-contribute`](.agents/skills/boilerplate-contribute/SKILL.md) · [`stopwatch-quick-reference`](.agents/skills/stopwatch-quick-reference/SKILL.md) · [`stopwatch-device-bringup`](.agents/skills/stopwatch-device-bringup/SKILL.md) · [`stopwatch-power-telemetry`](.agents/skills/stopwatch-power-telemetry/SKILL.md) · [`stopwatch-ui-layout`](.agents/skills/stopwatch-ui-layout/SKILL.md) · [`stopwatch-sensors-audio`](.agents/skills/stopwatch-sensors-audio/SKILL.md) · [`stopwatch-storage-safemode`](.agents/skills/stopwatch-storage-safemode/SKILL.md).

</details>

<details>
<summary><strong>2. Optional Firmware Profiles &amp; Verification Matrix</strong></summary>

Choose an [optional module](02.%20Implementation/MODULES.md) when your app needs a graphical LVGL/SDL preview, power telemetry, or browser setup:

- `--module lvgl`: Shared LVGL 9.6 timer UI on C152 + SDL2 headless replay (`tools/lvgl_replay.py`, exporting `468×468` RGBA PNGs with transparent corners; uploaded by CI as `lvgl-captures`).
- `--module power`: `M5PM1` battery %, mV, USB VBUS mV, charge state, and free memory telemetry.
- `--module setup` / `--module setup-ap`: `SW1` Web Serial JSON protocol and WPA2 SoftAP captive setup portal (`192.168.4.1`), tested via `tools/check_owner_card.py` and `03. Testing/companion/companion.test.cjs`.

</details>

<details>
<summary><strong>3. Official M5Stack Sources &amp; Public StopWatch Repositories (Feature Examples)</strong></summary>

Use the **official M5Stack repositories** below as primary technical references for C152 hardware, display bring-up, and power rails, and explore the **public community repositories** to learn specific hardware/software features or spark new project ideas. Full details live in [`04. Documentation/M5STACK-ECOSYSTEM.md`](04.%20Documentation/M5STACK-ECOSYSTEM.md).

#### Official M5Stack Technical Content &amp; Hardware Docs

| Source | Why It Matters Technically |
| :--- | :--- |
| [m5stack/M5StopWatch-UserDemo](https://github.com/m5stack/M5StopWatch-UserDemo) | Official ESP-IDF 5.5.5 hardware evaluation &amp; factory demo (C152 &amp; C152-V11 touch, IMU, Audio FFT, Badge AP, FluidBox) |
| [m5stack/M5StopWatch-PowerDemo](https://github.com/m5stack/M5StopWatch-PowerDemo) | Official ESP-IDF 5.5.5 sleep &amp; power current measurements (`8.89 µA` M5PM1 L0 shutdown, `20.49 µA` L1 standby) |
| [m5stack/M5Unified](https://github.com/m5stack/M5Unified) &amp; [m5stack/M5GFX](https://github.com/m5stack/M5GFX) | Core starter dependencies for buttons, touch, power, RTC, `ES8311` audio, `BMI270` IMU &amp; `CO5300` `468×468` AMOLED |
| [m5stack/M5PM1](https://github.com/m5stack/M5PM1) &amp; [m5stack/M5IOE1](https://github.com/m5stack/M5IOE1) | PMIC telemetry/rails &amp; I/O expander panel sequencing, buttons, and vibration |
| [m5stack/uiflow-micropython](https://github.com/m5stack/uiflow-micropython) &amp; [C152 Hardware Manual](https://docs.m5stack.com/en/core/StopWatch) | Pin maps, schematics, MicroPython prototyping &amp; [Factory Restore](https://docs.m5stack.com/en/guide/stopwatch/restore_factory) |

#### Simulators, References &amp; Launchers

- **Emulation &amp; Desktop Replay**: [M5StopWatch-QEMU](https://github.com/zqqf16/M5StopWatch-QEMU) (unmodified factory FW in QEMU + web UI) · [m5stack-stopwatch-simulator](https://github.com/ochyai/m5stack-stopwatch-simulator) (macOS C++ replay &amp; golden frames)
- **Arduino/PlatformIO &amp; LLM-Ready References**: [M5StopWatch-UserDemo-Arduino](https://github.com/Moskic/M5StopWatch-UserDemo-Arduino) (MIT Arduino/PlatformIO UserDemo port) · [m5stack-stopwatch-reference](https://github.com/jacobe603/m5stack-stopwatch-reference)
- **Multi-App Hubs &amp; OTA Catalogs**: [awesome-m5stack-stopwatch](https://github.com/esphub-ai/awesome-m5stack-stopwatch) · [stopwatch-hub](https://github.com/wujin941005/stopwatch-hub) · [M5StopWatch-wararyoLauncher](https://github.com/wararyo/M5StopWatch-wararyoLauncher) · [Launcher](https://github.com/bmorcelli/Launcher)

#### Public Community Feature Examples (Learn &amp; Build From)

| Feature Area | Public Repositories |
| :--- | :--- |
| **AI Companions, Voice (`ES8311`), BLE &amp; ESP-NOW** | [vibewatch](https://github.com/GOROman/vibewatch) · [anan-iphone-use](https://github.com/ananhq/anan-iphone-use) · [hermes-watch](https://github.com/styles01/hermes-watch) · [codex-micro-stopwatch](https://github.com/digitsisyph/codex-micro-stopwatch) · [M5stopwatch-vibecoding](https://github.com/liptoxli/M5stopwatch-vibecoding) · [cc-island](https://github.com/alexjc-tech/cc-island) · [kurisu-codex-stopwatch](https://github.com/Do-fei/kurisu-codex-stopwatch) · [jax-stopwatch](https://github.com/BTCUP99/jax-stopwatch) · [meme](https://github.com/EthanM2025/meme) · [m5stack-claude-meter](https://github.com/s-iwaki-d/m5stack-claude-meter) · [hermes-gadget-sdk](https://github.com/allinnb/hermes-gadget-sdk) ([Adolanium fork](https://github.com/Adolanium/hermes-gadget-sdk)) · [dot-on-wrist](https://github.com/samyeei/dot-on-wrist) · [baize-watch](https://github.com/Zane-SI/baize-watch) · [Stopwatch-Micro (Dissipative-ATLAS)](https://github.com/Dissipative-ATLAS/Stopwatch-Micro) · [Stopwatch-Micro (xuruiray)](https://github.com/xuruiray/Stopwatch-Micro) · [esp32-muse-g2](https://github.com/s-iwaki-d/esp32-muse-g2) · [m5-stopwatch-dashboard-oss](https://github.com/Googler0825/m5-stopwatch-dashboard-oss) · [voiceink-button](https://github.com/janrod/voiceink-button) · [kiro-stopwatch](https://github.com/vokako/kiro-stopwatch) · [muse-stopwatch](https://github.com/GOROman/muse-stopwatch) · [voice-coding-badge](https://github.com/Jiaranbb/voice-coding-badge) · [M5STOPWATCH-CodexMonitor](https://github.com/omiya-bonsai/M5STOPWATCH-CodexMonitor) · [stopwatch_aiagent](https://github.com/vigorcao/stopwatch_aiagent) · [sinan-stopwatch](https://github.com/minmengxhw-cpu/sinan-stopwatch) · [red-stopwatch](https://github.com/micbou80/red-stopwatch) · [StopWatch (clu729)](https://github.com/clu729/StopWatch) |
| **60 FPS Avatars, Shaders, Fluid Physics &amp; `BMI270` IMU Games** | [m5stack-stopwatch-avatar](https://github.com/Trentct/m5stack-stopwatch-avatar) · [M5StopWatch-Flux](https://github.com/robustonian/M5StopWatch-Flux) · [SpherePongWars](https://github.com/Yuikawa-Akira/SpherePongWars) · [M5-guruguru](https://github.com/nananauno/M5-guruguru) · [STOPWATCH-FluidBox](https://github.com/omiya-bonsai/STOPWATCH-FluidBox) · [keshin2d-m5stack](https://github.com/Corvelis/keshin2d-m5stack) · [M5Stopwatch (VolosR)](https://github.com/VolosR/M5Stopwatch) · [StopWatch_Action](https://github.com/Mar-A-git/StopWatch_Action) · [StopWatch-ChronoTrace](https://github.com/oliverxing2025/StopWatch-ChronoTrace) · [PocketTuring](https://github.com/hortense667/PocketTuring) · [m5stopwatch_gravity_maze_demo](https://github.com/wzc-ok/m5stopwatch_gravity_maze_demo) · [M5StopWatch-Drops](https://github.com/NagArgon/M5StopWatch-Drops) · [M5StopwatchEarth](https://github.com/m-tkg/M5StopwatchEarth) · [Ratchet-StopWatch](https://github.com/xuruiray/Ratchet-StopWatch) |
| **BLE HID Remotes, OBD-II, Learning &amp; Utilities** | [knoedel-watch](https://github.com/yanxuceo/knoedel-watch) · [m5-stopwatch-pics](https://github.com/temosy/m5-stopwatch-pics) · [OBD-HUB-WATCH](https://github.com/cerary/OBD-HUB-WATCH) · [M5StopWatch-Kids](https://github.com/six-ddc/M5StopWatch-Kids) · [M5WatchClicker](https://github.com/3110/M5WatchClicker) · [even-r1-m5stopwatch](https://github.com/timit3-github/even-r1-m5stopwatch) · [fmo-stopwatch](https://github.com/tallboyzt/fmo-stopwatch) · [m5-stopwatch-pomodoro](https://github.com/ywang408/m5-stopwatch-pomodoro) · [M5Stack_Stopwatch_BLE_Mouse](https://github.com/xisai/M5Stack_Stopwatch_BLE_Mouse) · [m5stopwatch-ble-mouse](https://github.com/Yeq6X/m5stopwatch-ble-mouse) · [stopwatchhacks](https://github.com/ukogan/stopwatchhacks) · [pulsedial](https://github.com/aigamoid/pulsedial) · [m5stopwatch-badge](https://github.com/ShinoharaTa/m5stopwatch-badge) · [baby-feed-watch](https://github.com/chenshixin/baby-feed-watch) · [coffee-watch](https://github.com/e7h4n/coffee-watch) · [stopwatch-navi](https://github.com/Rickybit/stopwatch-navi) · [m5stopwatch-slide-switcher](https://github.com/101ta28/m5stopwatch-slide-switcher) · [LaundryDispenser](https://github.com/nananauno/LaundryDispenser) |
| **Boilerplate Reference Apps** | [m5stack-stopwatch-casio](https://github.com/LegendaryLionMan/m5stack-stopwatch-casio) · [m5stack-stopwatch-bearwatch](https://github.com/LegendaryLionMan/m5stack-stopwatch-bearwatch) · [m5stack-stopwatch-ampwatch](https://github.com/LegendaryLionMan/m5stack-stopwatch-ampwatch) · [m5stack-stopwatch-pixelpocketcolor](https://github.com/LegendaryLionMan/m5stack-stopwatch-pixelpocketcolor) |

</details>

---

## Versioning & Releases

This boilerplate follows [Semantic Versioning](https://semver.org/) (`vMAJOR.MINOR.PATCH`) via Git tags and [GitHub Releases](https://github.com/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate/releases).

- Current release: **[`v1.7.8`](https://github.com/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate/releases/tag/v1.7.8)** — see [`CHANGELOG.md`](CHANGELOG.md) (including `Upgrade notes for derived projects`).

## License

Default boilerplate license is [MIT](LICENSE). When creating a new project that uses a different license or third-party notices, explicitly state the chosen license and replace `LICENSE` before distribution.
