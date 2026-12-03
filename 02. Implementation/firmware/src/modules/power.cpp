#ifdef STOPWATCH_MODULE_POWER

#include "stopwatch_modules/power.h"

#include <Arduino.h>
#include <M5Unified.h>
#include <esp_heap_caps.h>

namespace stopwatch_power {
namespace {

constexpr std::uint32_t sample_interval_ms = 2000;

Snapshot latest;
bool sampled = false;
std::uint32_t last_sample_ms = 0;

int read_vbus_mv() {
    const int millivolts = M5.Power.getVBUSVoltage();
    if (millivolts > 0) return millivolts;
    if (millivolts < 0 || M5.Power.getType() != m5::Power_Class::pmic_m5pm1) return -1;

    // PM1's voltage getter also returns zero on a failed read. Check VIN presence.
    m5::M5PM1_Class::pwr_src_t sources;
    if (M5.Power.M5pm1.getPowerSource(&sources) && !(sources & m5::M5PM1_Class::vin)) {
        return 0;
    }
    return -1;
}

void report(const Snapshot& sample) {
    const char* charging = sample.charging_valid ? (sample.charging ? "yes" : "no") : "unknown";
    char line[128];
    const int length = snprintf(line, sizeof(line),
                                "[power] battery_pct=%d battery_mv=%d vbus_mv=%d charging=%s "
                                "free_dram_bytes=%u free_psram_bytes=%u\n",
                                sample.battery_percent, sample.battery_mv, sample.vbus_mv, charging,
                                static_cast<unsigned>(sample.free_dram_bytes),
                                static_cast<unsigned>(sample.free_psram_bytes));
    if (length > 0 && static_cast<std::size_t>(length) < sizeof(line) &&
        Serial.availableForWrite() >= length) {
        Serial.write(reinterpret_cast<const std::uint8_t*>(line), length);
    }
}

}  // namespace

void poll(std::uint32_t now_ms) {
    if (sampled && now_ms - last_sample_ms < sample_interval_ms) return;
    sampled = true;
    last_sample_ms = now_ms;

    const int percent = M5.Power.getBatteryLevel();
    const int battery_mv = M5.Power.getBatteryVoltage();
    const auto charge_state = M5.Power.getChargeState();
    latest.battery_percent = percent >= 0 && percent <= 100 ? percent : -1;
    latest.battery_mv = battery_mv > 0 ? battery_mv : -1;
    latest.vbus_mv = read_vbus_mv();
    latest.charging = m5::charge_states_any_charging.contains(charge_state);
    latest.free_dram_bytes = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    latest.free_psram_bytes = heap_caps_get_free_size(MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    latest.charging_valid = m5::charge_states_known.contains(charge_state);
    report(latest);
}

const Snapshot& snapshot() {
    return latest;
}

}  // namespace stopwatch_power

#endif
