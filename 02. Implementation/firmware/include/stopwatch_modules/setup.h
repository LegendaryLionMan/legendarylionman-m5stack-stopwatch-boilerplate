#pragma once

#include <cstdint>

namespace stopwatch_setup {

void begin();
void set_display_fallback(bool fallback);
void poll(uint32_t now_ms);
void toggle_hotspot();

}  // namespace stopwatch_setup
