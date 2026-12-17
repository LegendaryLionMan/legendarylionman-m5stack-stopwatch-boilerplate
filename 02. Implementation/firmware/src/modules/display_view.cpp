#include "stopwatch_modules/lvgl/timer_view.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace stopwatch_lvgl {
namespace {

constexpr std::uint32_t kText = 0xf4f4ed;
constexpr std::uint32_t kMuted = 0xa4a9ad;
constexpr std::uint32_t kAccent = 0xc8f690;

void fill(lv_obj_t* obj, std::uint32_t color, int radius) {
    lv_obj_set_style_bg_color(obj, lv_color_hex(color), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(obj, radius, LV_PART_MAIN);
}

lv_obj_t* label(lv_obj_t* parent, const char* text, const lv_font_t* font,
                std::uint32_t color) {
    auto* obj = lv_label_create(parent);
    lv_obj_set_style_text_font(obj, font, LV_PART_MAIN);
    lv_obj_set_style_text_color(obj, lv_color_hex(color), LV_PART_MAIN);
    lv_label_set_text(obj, text);
    return obj;
}

lv_obj_t* button(lv_obj_t* parent, int size, int x, std::uint32_t color) {
    auto* obj = lv_button_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_PRESS_LOCK);
    lv_obj_set_size(obj, size * 29 / 100, size * 12 / 100);
    lv_obj_align(obj, LV_ALIGN_CENTER, x, size * 22 / 100);
    fill(obj, color, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x77816c), LV_STATE_PRESSED);
    return obj;
}

}  // namespace

void TimerView::create(lv_display_t* display) {
    auto* screen = lv_display_get_screen_active(display);
    const int size = std::min(lv_display_get_horizontal_resolution(display),
                              lv_display_get_vertical_resolution(display));
    lv_obj_set_scrollable(screen, false);
    fill(screen, 0x000000, 0);

    auto* face = lv_obj_create(screen);
    lv_obj_remove_style_all(face);
    lv_obj_set_scrollable(face, false);
    lv_obj_set_size(face, size - 4, size - 4);
    lv_obj_center(face);
    fill(face, 0x101418, LV_RADIUS_CIRCLE);
    lv_obj_set_style_border_color(face, lv_color_hex(0x2c343a), LV_PART_MAIN);
    lv_obj_set_style_border_width(face, 2, LV_PART_MAIN);

    auto* heading = label(face, "STOPWATCH", &lv_font_montserrat_16, kMuted);
    lv_obj_set_style_text_letter_space(heading, 3, LV_PART_MAIN);
    lv_obj_align(heading, LV_ALIGN_CENTER, 0, -size * 28 / 100);

    time_ = label(face, "00:00.0", &lv_font_montserrat_48, kText);
    lv_obj_align(time_, LV_ALIGN_CENTER, 0, -size * 7 / 100);
    status_ = label(face, "PAUSED", &lv_font_montserrat_16, kMuted);
    lv_obj_set_style_text_letter_space(status_, 2, LV_PART_MAIN);
    lv_obj_align(status_, LV_ALIGN_CENTER, 0, size * 4 / 100);

    const int button_offset = size * 16 / 100;
    toggle_ = button(face, size, -button_offset, kAccent);
    toggle_label_ = label(toggle_, "A  Start", &lv_font_montserrat_20, 0x172013);
    lv_obj_center(toggle_label_);
    lv_obj_add_event_cb(toggle_, click, LV_EVENT_CLICKED, this);

    auto* reset = button(face, size, button_offset, 0x2b333a);
    lv_obj_center(label(reset, "B  Reset", &lv_font_montserrat_20, kText));
    lv_obj_add_event_cb(reset, click, LV_EVENT_CLICKED, this);
}

void TimerView::click(lv_event_t* event) {
    auto* view = static_cast<TimerView*>(lv_event_get_user_data(event));
    if (lv_event_get_target(event) == view->toggle_) {
        view->actions_.toggle = true;
    } else {
        view->actions_.reset = true;
    }
}

Actions TimerView::take_actions() {
    const auto actions = actions_;
    actions_ = {};
    return actions;
}

void TimerView::render(std::uint64_t tenths, bool running) {
    if (tenths != last_tenths_) {
        char time[24];
        const auto seconds = tenths / 10;
        std::snprintf(time, sizeof(time), "%02llu:%02llu.%llu",
                      static_cast<unsigned long long>(seconds / 60),
                      static_cast<unsigned long long>(seconds % 60),
                      static_cast<unsigned long long>(tenths % 10));
        const auto length = std::strlen(time);
        const lv_font_t* font = &lv_font_montserrat_48;
        if (length > 12) {
            font = &lv_font_montserrat_20;
        } else if (length > 8) {
            font = &lv_font_montserrat_36;
        }
        if (font != lv_obj_get_style_text_font(time_, LV_PART_MAIN)) {
            lv_obj_set_style_text_font(time_, font, LV_PART_MAIN);
        }
        lv_label_set_text(time_, time);
        last_tenths_ = tenths;
    }
    if (running != last_running_) {
        lv_label_set_text(status_, running ? "RUNNING" : "PAUSED");
        lv_obj_set_style_text_color(status_, lv_color_hex(running ? kAccent : kMuted),
                                    LV_PART_MAIN);
        lv_label_set_text(toggle_label_, running ? "A  Pause" : "A  Start");
        last_running_ = running;
    }
}

}  // namespace stopwatch_lvgl
