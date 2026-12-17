#include <Arduino.h>
#include <M5Unified.h>
#include <esp_system.h>
#include <utility/M5IOE1_Class.hpp>

#include "stopwatch.h"

#ifdef STOPWATCH_MODULE_LVGL
#include "stopwatch_modules/display.h"
#endif
#ifdef STOPWATCH_MODULE_POWER
#include "stopwatch_modules/power.h"
#endif
#ifdef STOPWATCH_MODULE_SETUP
#include "stopwatch_modules/setup.h"
#endif
#ifdef STOPWATCH_MODULE_SETUP_AP
#include "stopwatch_modules/setup_button.h"
#endif

namespace {

Stopwatch stopwatch;
bool ready = false;
#ifdef STOPWATCH_MODULE_LVGL
bool lvgl_ready = false;
#endif

bool prepare_panel() {
    constexpr int sda_pin = 47;
    constexpr int scl_pin = 48;
    constexpr unsigned primary_address = m5::M5IOE1_Class::DEFAULT_ADDRESS;
    constexpr unsigned alternate_address = 0x6F;
    constexpr unsigned probe_attempts = 20;

    delay(100);
    if (!m5::In_I2C.begin(I2C_NUM_0, sda_pin, scl_pin)) {
        Serial.printf("StopWatch startup: I2C0 initialization failed (SDA %d, SCL %d)\n",
                      sda_pin, scl_pin);
        return false;
    }
    Serial.printf("StopWatch startup: I2C0 initialized (SDA %d, SCL %d)\n", sda_pin, scl_pin);

    m5::M5IOE1_Class primary(primary_address);
    m5::M5IOE1_Class alternate(alternate_address);
    for (unsigned attempt = 1; attempt <= probe_attempts; ++attempt) {
        m5::M5IOE1_Class* expander = nullptr;
        unsigned address = primary_address;
        if (primary.begin()) {
            expander = &primary;
        } else if (alternate.begin()) {
            expander = &alternate;
            address = alternate_address;
        }
        if (expander != nullptr) {
            Serial.printf("StopWatch startup: M5IOE1 at 0x%02X on attempt %u\n", address, attempt);
            using Expander = m5::M5IOE1_Class;
            for (const auto pin : {Expander::gpio4, Expander::gpio5, Expander::gpio8}) {
                if (!expander->setHighImpedance(pin, false) ||
                    !expander->setDirection(pin, true) ||
                    !expander->digitalWrite(pin, true)) {
                    Serial.printf("StopWatch startup: panel setup failed at M5IOE1 GPIO%u\n",
                                  static_cast<unsigned>(pin) + 1);
                    return false;
                }
            }
            delay(50);
            Serial.println("StopWatch startup: panel control pins configured");
            return true;
        }
        delay(50);
    }
    Serial.printf("StopWatch startup: no M5IOE1 at 0x%02X or 0x%02X after %u attempts\n",
                  primary_address, alternate_address, probe_attempts);
    return false;
}

void draw_timer(std::uint64_t tenths) {
#ifdef STOPWATCH_MODULE_LVGL
    if (lvgl_ready) {
        stopwatch_lvgl::render(tenths, stopwatch.running());
        return;
    }
#endif
    auto& screen = M5.Display;
    const int width = screen.width();
    const int height = screen.height();
    char time[24];
    const auto seconds = tenths / 10;
    snprintf(time, sizeof(time), "%02llu:%02llu.%llu",
             static_cast<unsigned long long>(seconds / 60),
             static_cast<unsigned long long>(seconds % 60),
             static_cast<unsigned long long>(tenths % 10));

    screen.startWrite();
    screen.fillRect(width / 8, height * 3 / 8, width * 3 / 4, height / 4, TFT_BLACK);
    screen.setTextColor(TFT_WHITE);
    screen.setTextSize(5);
    while (screen.getTextSizeX() > 1 && screen.textWidth(time) > width * 3 / 4) {
        screen.setTextSize(screen.getTextSizeX() - 1);
    }
    screen.drawCentreString(time, width / 2, height * 7 / 16);
    screen.setTextSize(2);
    screen.setTextColor(stopwatch.running() ? TFT_GREEN : TFT_LIGHTGREY);
    screen.drawCentreString(stopwatch.running() ? "RUNNING" : "PAUSED",
                            width / 2, height * 9 / 16);
    screen.endWrite();
}

}  // namespace

void setup() {
    Serial.begin(115200);
    Serial.printf("StopWatch startup: C152 target, reset reason %u\n",
                  static_cast<unsigned>(esp_reset_reason()));
    if (!prepare_panel()) return;
    M5.begin(M5.config());
    auto& screen = M5.Display;
    const auto board = M5.getBoard();
    const int width = screen.width();
    const int height = screen.height();
    const auto psram_bytes = static_cast<unsigned>(ESP.getPsramSize());
    Serial.printf("StopWatch startup: board %u, panel %d x %d, PSRAM %u bytes\n",
                  static_cast<unsigned>(board), width, height, psram_bytes);
    if (board != m5::board_t::board_M5StopWatch || width <= 0 || height <= 0) {
        Serial.println("StopWatch startup: unexpected board or panel");
        return;
    }
#ifdef STOPWATCH_MODULE_SETUP
    stopwatch_setup::begin();
#else
    screen.setBrightness(128);
#endif
#ifdef STOPWATCH_MODULE_POWER
    stopwatch_power::poll(millis());
#endif
#ifdef STOPWATCH_MODULE_LVGL
    lvgl_ready = stopwatch_lvgl::begin();
#ifdef STOPWATCH_MODULE_SETUP
    stopwatch_setup::set_display_fallback(!lvgl_ready);
#endif
    if (lvgl_ready) {
        Serial.println("StopWatch startup: first timer frame submitted via LVGL");
    } else {
        Serial.println("StopWatch startup: LVGL initialization failed, using M5GFX");
    }
    if (!lvgl_ready)
#endif
    {
        screen.fillScreen(TFT_BLACK);
        screen.setTextColor(TFT_LIGHTGREY);
        screen.setTextSize(2);
        screen.drawCentreString("A  START / PAUSE     B  RESET", width / 2, height * 11 / 16);
        draw_timer(0);
        Serial.println("StopWatch startup: first timer frame submitted via M5GFX");
    }
    ready = true;
    Serial.printf("StopWatch ready: %d x %d, PSRAM %u bytes\n",
                  width, height, psram_bytes);
}

void loop() {
    if (ready) {
        M5.update();
        const auto now = millis();
        bool toggled = M5.BtnA.wasPressed();
#ifdef STOPWATCH_MODULE_SETUP_AP
        static stopwatch_setup::SetupButton setup_button;
        const auto action = setup_button.update(M5.BtnB.isPressed(), M5.BtnB.getUpdateMsec());
        if (action == stopwatch_setup::ButtonAction::toggle_hotspot) {
            stopwatch_setup::toggle_hotspot();
        }
        bool reset = action == stopwatch_setup::ButtonAction::reset;
#else
        bool reset = M5.BtnB.wasPressed();
#endif
#ifdef STOPWATCH_MODULE_LVGL
        if (lvgl_ready) {
            stopwatch_lvgl::tick(now);
            const auto actions = stopwatch_lvgl::take_actions();
            toggled = toggled || actions.toggle;
            reset = reset || actions.reset;
        }
#endif
        if (toggled) stopwatch.toggle(now);
        if (reset) stopwatch.reset(now);
        stopwatch.update(now);

        static std::uint64_t last_tenths = 0;
        const auto tenths = stopwatch.elapsed_ms() / 100;
        if (toggled || reset || tenths != last_tenths) {
            draw_timer(tenths);
            last_tenths = tenths;
        }
#ifdef STOPWATCH_MODULE_POWER
        stopwatch_power::poll(now);
#endif
#ifdef STOPWATCH_MODULE_SETUP
        stopwatch_setup::poll(now);
#endif
    }
    delay(5);
}
