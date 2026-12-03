#include <Arduino.h>
#include <M5Unified.h>
#include <utility/M5IOE1_Class.hpp>

#include "stopwatch.h"

namespace {

Stopwatch stopwatch;
bool ready = false;

bool prepare_panel() {
    delay(100);
    if (!m5::In_I2C.begin(I2C_NUM_0, 47, 48)) return false;

    m5::M5IOE1_Class primary(0x4F);
    m5::M5IOE1_Class alternate(0x6F);
    for (int attempt = 0; attempt < 20; ++attempt) {
        m5::M5IOE1_Class* expander = nullptr;
        if (primary.begin()) {
            expander = &primary;
        } else if (alternate.begin()) {
            expander = &alternate;
        }
        if (expander != nullptr) {
            using Expander = m5::M5IOE1_Class;
            for (const auto pin : {Expander::gpio4, Expander::gpio5, Expander::gpio8}) {
                if (!expander->setHighImpedance(pin, false) ||
                    !expander->setDirection(pin, true) ||
                    !expander->digitalWrite(pin, true)) {
                    return false;
                }
            }
            delay(50);
            return true;
        }
        delay(50);
    }
    return false;
}

void draw_timer(std::uint64_t tenths) {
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
    if (!prepare_panel()) {
        Serial.println("StopWatch startup: panel expander failed");
        return;
    }
    M5.begin(M5.config());
    auto& screen = M5.Display;
    if (M5.getBoard() != m5::board_t::board_M5StopWatch ||
        screen.width() <= 0 || screen.height() <= 0) {
        Serial.printf("StopWatch startup: unexpected board or panel (%u, %d x %d)\n",
                      static_cast<unsigned>(M5.getBoard()), screen.width(), screen.height());
        return;
    }
    screen.setBrightness(128);
    screen.fillScreen(TFT_BLACK);
    screen.setTextColor(TFT_LIGHTGREY);
    screen.setTextSize(2);
    screen.drawCentreString("A  START / PAUSE     B  RESET",
                            screen.width() / 2, screen.height() * 11 / 16);
    draw_timer(0);
    ready = true;
    Serial.printf("StopWatch ready: %d x %d, PSRAM %u bytes\n",
                  screen.width(), screen.height(), static_cast<unsigned>(ESP.getPsramSize()));
}

void loop() {
    if (ready) {
        M5.update();
        const auto now = millis();
        const bool toggled = M5.BtnA.wasPressed();
        const bool reset = M5.BtnB.wasPressed();
        if (toggled) stopwatch.toggle(now);
        if (reset) stopwatch.reset(now);
        stopwatch.update(now);

        static std::uint64_t last_tenths = 0;
        const auto tenths = stopwatch.elapsed_ms() / 100;
        if (toggled || reset || tenths != last_tenths) {
            draw_timer(tenths);
            last_tenths = tenths;
        }
    }
    delay(5);
}
