# Development setup

## Build and flash

Use the root `platformio.ini` to build. The ESP32 target uses the StopWatch’s 16 MB flash and OPI PSRAM setup. Connect the intended watch by USB, list ports with `pio device list`, and replace `COMx` with the selected port after verifying the device.

```powershell
pio run -e m5stack-stopwatch -t upload --upload-port COMx
pio device monitor -p COMx -b 115200
```

The watch starts at zero. Button A starts or pauses, and B resets. Firmware logs the detected geometry and PSRAM once during startup. A serial monitor attached after boot may need a reset to see the startup message. Close it before the next upload. For recovery on the C152, use the [M5Stack download-mode procedure](https://docs.m5stack.com/en/core/StopWatch).

Use the normal PlatformIO upload command for the firmware and its generated bootloader. With the pinned ESP32 toolchain, the C152 build uses QIO flash with OPI PSRAM and PlatformIO uploads the bootloader in DIO mode. Forcing QIO into that bootloader header caused watchdog resets during qualification. After upload, capture the `StopWatch ready` line as well as the flash verification result.

Use the same upload command with the environment you chose from [Optional StopWatch modules](../02.%20Implementation/MODULES.md). For a physical qualification run, use the actual firmware built from a fresh generated project and record the board revision and selected environment. Keep host test results and physical results in the test log.

## Board bring-up

The C152 vendor documentation lists the internal I²C bus on GPIO47/48, M5IOE1 on `0x4F`, and the CO5300 panel. The starter follows the prior local bring-up sequence with a bounded primary/alternate expander probe, then drives M5IOE1 G4 for touch reset, G5 for OLED reset, and G8 for the OLED power rail before `M5.begin()`. Charge state comes from G2 on the separate M5PM1 chip. Review the GPIO mapping and board identification before reusing this adapter on another model or revision. [M5Stack C152 hardware reference](https://docs.m5stack.com/en/core/StopWatch)

The product page lists a 466×466 panel. Some sibling apps use a 468×468 simulator. The starter queries the actual driver width and height and logs them at boot. Confirm reported dimensions and visible safe area during the hardware test.

If the panel is dark, capture startup over USB and distinguish expander failure, unexpected board, and a recognized panel with no visible output. If a future build uses LVGL, verify its buffer stride and allocation as well as its flush callback. Validate power and wake paths on USB and battery separately. The Casio and Radio checkouts document USB serial disappearing when ESP32 light sleep is entered while VBUS is present.

```mermaid
flowchart TD
  Plug["Connect watch via USB-C data cable"] --> Port{"Serial port visible<br/>(pio device list)?"}
  Port -- "No" --> Hold["Hold Power ~2 s until green LED lights up,<br/>release, then recheck port"]
  Hold --> Port2{"Port visible now?"}
  Port2 -- "No" --> FailCable["Check USB data cable / host driver and stop"]
  Port2 -- "Yes" --> Mon
  Port -- "Yes" --> Mon["Close browser companion & open<br/>pio device monitor -p COMx -b 115200"]
  Mon --> Log{"See StopWatch ready + 468x468 + PSRAM?"}
  Log -- "No (I2C/panel error)" --> Exp["Check M5IOE1 (0x4F) G4/G5/G8 sequencing<br/>before M5.begin()"]
  Log -- "Yes" --> Face{"Display visible on glass?"}
  Face -- "Yes" --> Done["USB & display bring-up verified"]
  Face -- "No (black screen)" --> Stride["Inspect CO5300 flush alignment & PSRAM buffer init"]
```

**Written USB bring-up & recovery sequence:**
1. Connect with a USB-C data cable and run `pio device list`; if no port appears, hold Power `~2 s` until the internal green LED lights up, release, and recheck.
2. Close any browser companion tab holding Web Serial, then run `pio device monitor -p COMx -b 115200` (reset the watch once if attached after boot).
3. If `StopWatch ready` (`468×468`, `~8 MB` PSRAM) is missing, diagnose `M5IOE1` (`0x4F`) rail/reset sequencing (`G4`, `G5`, `G8`); if logs pass but the screen stays dark, inspect `CO5300` flush alignment and PSRAM buffer initialization.

## Maintainer notes

Use the [C152 Hardware & Optimization Playbook](HARDWARE-PLAYBOOK.md) for verified LVGL 9.6 performance rules (`49.3 FPS` baseline, OPI PSRAM buffers, even `CO5300` multi-rect invalidation), `80/240 MHz` CPU scaling, `ES8311` speaker channel isolation, `HWCDC` 1 KB serial buffering, and 3-strike Safe Mode, and use the [M5Stack ecosystem map](M5STACK-ECOSYSTEM.md) for official tools (`M5StopWatch-UserDemo`, `M5StopWatch-PowerDemo`) and community feature examples.

Run `python tools/bench_hw.py --port COMx` for USB serial diagnostics and A/B `BENCH` JSON comparisons, and `python tools/release_package.py --version vX.Y.Z --all` to package merged flashable `.bin` firmware bundles + `SHA256SUMS.txt`.

Keep secrets in ignored local configuration or in the platform’s credential store. Commit only blank or synthetic sample values. Use GitHub’s CI logs for checkout, compiler, and build evidence. Append flashed-device and wearer results to the test log.
