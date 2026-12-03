#include "stopwatch.h"

void Stopwatch::toggle(std::uint32_t now) {
    update(now);
    running_ = !running_;
}

void Stopwatch::reset(std::uint32_t now) {
    last_tick_ = now;
    elapsed_ms_ = 0;
}

void Stopwatch::update(std::uint32_t now) {
    if (running_) {
        // Unsigned subtraction handles one millis() rollover between updates.
        elapsed_ms_ += static_cast<std::uint32_t>(now - last_tick_);
    }
    last_tick_ = now;
}
