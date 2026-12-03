#pragma once

#include <cstdint>

class Stopwatch {
public:
    void toggle(std::uint32_t now);
    void reset(std::uint32_t now);
    void update(std::uint32_t now);
    bool running() const { return running_; }
    std::uint64_t elapsed_ms() const { return elapsed_ms_; }

private:
    bool running_ = false;
    std::uint32_t last_tick_ = 0;
    std::uint64_t elapsed_ms_ = 0;
};
