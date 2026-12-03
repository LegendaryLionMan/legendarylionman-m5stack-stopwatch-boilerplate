#include <limits>
#include <unity.h>

#include "stopwatch.h"

void setUp() {}
void tearDown() {}

void pause_and_resume_exclude_idle_time() {
    Stopwatch stopwatch;
    stopwatch.toggle(10);
    stopwatch.toggle(30);
    stopwatch.update(90);
    TEST_ASSERT_FALSE(stopwatch.running());
    TEST_ASSERT_EQUAL_UINT64(20, stopwatch.elapsed_ms());
    stopwatch.toggle(100);
    stopwatch.update(125);
    TEST_ASSERT_TRUE(stopwatch.running());
    TEST_ASSERT_EQUAL_UINT64(45, stopwatch.elapsed_ms());
}

void reset_preserves_the_running_state() {
    Stopwatch stopwatch;
    stopwatch.toggle(0);
    stopwatch.reset(100);
    stopwatch.update(125);
    TEST_ASSERT_TRUE(stopwatch.running());
    TEST_ASSERT_EQUAL_UINT64(25, stopwatch.elapsed_ms());
    stopwatch.toggle(130);
    stopwatch.reset(150);
    stopwatch.update(200);
    TEST_ASSERT_FALSE(stopwatch.running());
    TEST_ASSERT_EQUAL_UINT64(0, stopwatch.elapsed_ms());
}

void time_survives_tick_rollover_and_exceeds_32_bits() {
    constexpr auto maximum = std::numeric_limits<std::uint32_t>::max();
    Stopwatch stopwatch;
    stopwatch.toggle(maximum - 4);
    stopwatch.update(5);
    TEST_ASSERT_EQUAL_UINT64(10, stopwatch.elapsed_ms());
    stopwatch.update(maximum);
    TEST_ASSERT_EQUAL_UINT64(static_cast<std::uint64_t>(maximum) + 5,
                             stopwatch.elapsed_ms());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(pause_and_resume_exclude_idle_time);
    RUN_TEST(reset_preserves_the_running_state);
    RUN_TEST(time_survives_tick_rollover_and_exceeds_32_bits);
    return UNITY_END();
}
