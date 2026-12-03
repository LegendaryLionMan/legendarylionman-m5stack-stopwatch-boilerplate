#pragma once

#include <cstdint>

namespace stopwatch_power {

// A negative measurement is unavailable. Zero VBUS is a confirmed inactive input.
struct Snapshot {
    int battery_percent = -1;
    int battery_mv = -1;
    int vbus_mv = -1;
    bool charging = false;
    std::uint32_t free_dram_bytes = 0;
    std::uint32_t free_psram_bytes = 0;
    bool charging_valid = false;
};

void poll(std::uint32_t now_ms);
const Snapshot& snapshot();

}  // namespace stopwatch_power
