#pragma once

#include <cstdint>

namespace stopwatch_lvgl {

struct Actions {
    bool toggle = false;
    bool reset = false;
};

bool begin();
void tick(std::uint32_t now_ms);
Actions take_actions();
void render(std::uint64_t tenths, bool running);

}  // namespace stopwatch_lvgl
