#pragma once

#include <cstdint>

namespace stopwatch_setup {

enum class ButtonAction { none, reset, toggle_hotspot };

class SetupButton {
public:
    ButtonAction update(bool pressed, std::uint32_t now_ms) {
        if (pressed && !was_pressed_) {
            pressed_at_ = now_ms;
            was_pressed_ = true;
        } else if (!pressed && !was_pressed_) {
            return ButtonAction::none;
        }

        const bool long_press = now_ms - pressed_at_ >= hold_ms;
        if (pressed) {
            if (long_press && !hold_handled_) {
                hold_handled_ = true;
                return ButtonAction::toggle_hotspot;
            }
            return ButtonAction::none;
        }

        was_pressed_ = false;
        const bool already_handled = hold_handled_;
        hold_handled_ = false;
        if (already_handled) return ButtonAction::none;
        return long_press ? ButtonAction::toggle_hotspot : ButtonAction::reset;
    }

private:
    static constexpr std::uint32_t hold_ms = 1600;
    std::uint32_t pressed_at_ = 0;
    bool was_pressed_ = false;
    bool hold_handled_ = false;
};

}  // namespace stopwatch_setup
