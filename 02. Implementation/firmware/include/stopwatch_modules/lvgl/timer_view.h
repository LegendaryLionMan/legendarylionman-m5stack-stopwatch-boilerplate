#pragma once

#include <cstdint>
#include <lvgl.h>

#include "stopwatch_modules/display.h"

namespace stopwatch_lvgl {

class TimerView {
public:
    void create(lv_display_t* display);
    Actions take_actions();
    void render(std::uint64_t tenths, bool running);

private:
    static void click(lv_event_t* event);

    lv_obj_t* time_ = nullptr;
    lv_obj_t* status_ = nullptr;
    lv_obj_t* toggle_ = nullptr;
    lv_obj_t* toggle_label_ = nullptr;
    Actions actions_;
    std::uint64_t last_tenths_ = 0;
    bool last_running_ = false;
};

}  // namespace stopwatch_lvgl
