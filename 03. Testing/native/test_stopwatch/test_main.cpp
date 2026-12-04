#include <limits>
#include <unity.h>

#include "stopwatch.h"
#include "stopwatch_modules/setup_button.h"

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

void setup_button_classifies_hold_when_release_crosses_the_threshold() {
    using stopwatch_setup::ButtonAction;
    stopwatch_setup::SetupButton button;
    TEST_ASSERT_TRUE(button.update(true, 10) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(true, 1609) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(false, 1610) == ButtonAction::toggle_hotspot);
    TEST_ASSERT_TRUE(button.update(false, 1611) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(true, 1700) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(false, 1750) == ButtonAction::reset);
}

void setup_button_dispatches_one_hold_through_tick_rollover() {
    using stopwatch_setup::ButtonAction;
    stopwatch_setup::SetupButton button;
    constexpr auto maximum = std::numeric_limits<std::uint32_t>::max();
    TEST_ASSERT_TRUE(button.update(true, maximum - 799) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(true, 799) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(true, 800) == ButtonAction::toggle_hotspot);
    TEST_ASSERT_TRUE(button.update(true, 2000) == ButtonAction::none);
    TEST_ASSERT_TRUE(button.update(false, 2010) == ButtonAction::none);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(pause_and_resume_exclude_idle_time);
    RUN_TEST(reset_preserves_the_running_state);
    RUN_TEST(time_survives_tick_rollover_and_exceeds_32_bits);
    RUN_TEST(setup_button_classifies_hold_when_release_crosses_the_threshold);
    RUN_TEST(setup_button_dispatches_one_hold_through_tick_rollover);
    return UNITY_END();
}
