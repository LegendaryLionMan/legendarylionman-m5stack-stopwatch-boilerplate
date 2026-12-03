#pragma once

#include <cstdint>

namespace stopwatch_setup {

void begin();
void poll(uint32_t now_ms);
void toggle_hotspot();

}  // namespace stopwatch_setup
