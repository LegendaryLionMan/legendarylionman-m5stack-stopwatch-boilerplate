# Implementation

- `firmware/include/stopwatch.h` and `firmware/src/stopwatch.cpp` contain the portable timekeeping API and state. Callers supply an unsigned 32-bit millisecond tick. Update at least once per tick rollover while running.
- `firmware/src/main_esp32.cpp` owns the M5IOE1 setup, M5Unified, buttons, M5GFX drawing, and startup diagnostics. Device dimensions come from M5GFX.
- `firmware/src/main_native.cpp` runs a deterministic console demonstration on the same core. Tests live under [Testing](../03.%20Testing/TESTING.md).
- Build environments and versions live in the root `platformio.ini`. Add platform-neutral modules alongside the timer and introduce a platform adapter when a second consumer needs the same hardware contract.

See [optional profiles and provenance](MODULES.md) for the LVGL display, power and companion modules.
