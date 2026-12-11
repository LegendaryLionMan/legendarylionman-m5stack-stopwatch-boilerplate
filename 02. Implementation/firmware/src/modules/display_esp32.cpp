#include "stopwatch_modules/display.h"
#include "stopwatch_modules/lvgl/timer_view.h"

#include <Arduino.h>
#include <M5Unified.h>
#include <algorithm>
#include <cstdint>
#include <esp_heap_caps.h>

namespace stopwatch_lvgl {
namespace {

constexpr std::uint32_t kBufferRows = 48;
TimerView view;

void flush(lv_display_t* display, const lv_area_t* area, std::uint8_t* pixels) {
    const auto width = lv_area_get_width(area);
    const auto height = lv_area_get_height(area);
    const auto stride = lv_display_get_buf_active(display)->header.stride;
    if (stride == static_cast<std::uint32_t>(width) * sizeof(std::uint16_t)) {
        M5.Display.pushImage(area->x1, area->y1, width, height,
                             reinterpret_cast<const lgfx::rgb565_t*>(pixels));
    } else {
        // LVGL can pad individual dirty rectangles to its stride alignment.
        M5.Display.startWrite();
        for (int row = 0; row < height; ++row) {
            M5.Display.pushImage(area->x1, area->y1 + row, width, 1,
                                 reinterpret_cast<const lgfx::rgb565_t*>(pixels + row * stride));
        }
        M5.Display.endWrite();
    }
    lv_display_flush_ready(display);
}

void round_area_cb(lv_event_t* event) {
    auto* display = static_cast<lv_display_t*>(lv_event_get_current_target(event));
    auto* area = static_cast<lv_area_t*>(lv_event_get_param(event));
    if (!display || !area) return;
    const int32_t max_x = lv_display_get_horizontal_resolution(display) - 1;
    const int32_t max_y = lv_display_get_vertical_resolution(display) - 1;
    area->x1 = area->x1 & ~1;
    area->y1 = area->y1 & ~1;
    area->x2 = std::min<int32_t>(area->x2 | 1, max_x);
    area->y2 = std::min<int32_t>(area->y2 | 1, max_y);
}

void read_touch(lv_indev_t*, lv_indev_data_t* data) {
    const auto& touch = M5.Touch.getDetail();
    if (touch.isPressed()) {
        data->point.x = touch.x;
        data->point.y = touch.y;
        data->state = LV_INDEV_STATE_PRESSED;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

}  // namespace

bool begin() {
    const auto width = M5.Display.width();
    const auto height = M5.Display.height();
    if (width <= 0 || height <= 0) return false;

    lv_init();
    auto* display = lv_display_create(width, height);
    if (!display) {
        Serial.println("StopWatch LVGL: could not create display");
        return false;
    }
    const auto bytes = lv_draw_buf_width_to_stride(width, LV_COLOR_FORMAT_RGB565) * kBufferRows;
    auto* buffer_a = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    auto* buffer_b = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!buffer_a || !buffer_b) {
        if (buffer_a) heap_caps_free(buffer_a);
        if (buffer_b) heap_caps_free(buffer_b);
        lv_display_delete(display);
        Serial.println("StopWatch LVGL: could not allocate PSRAM display buffers");
        return false;
    }
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(display, buffer_a, buffer_b, bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, flush);
    lv_display_add_event_cb(display, round_area_cb, LV_EVENT_INVALIDATE_AREA, nullptr);

    auto* touch = lv_indev_create();
    if (!touch) {
        lv_display_delete(display);
        heap_caps_free(buffer_a);
        heap_caps_free(buffer_b);
        Serial.println("StopWatch LVGL: could not create touch input");
        return false;
    }
    lv_indev_set_type(touch, LV_INDEV_TYPE_POINTER);
    lv_indev_set_display(touch, display);
    lv_indev_set_read_cb(touch, read_touch);

    view.create(display);
    lv_refr_now(display);
    return true;
}

void tick(std::uint32_t now_ms) {
    static std::uint32_t previous_ms = now_ms;
    lv_tick_inc(now_ms - previous_ms);
    previous_ms = now_ms;
    lv_timer_handler();
}

Actions take_actions() {
    return view.take_actions();
}

void render(std::uint64_t tenths, bool running) {
    view.render(tenths, running);
}

}  // namespace stopwatch_lvgl
