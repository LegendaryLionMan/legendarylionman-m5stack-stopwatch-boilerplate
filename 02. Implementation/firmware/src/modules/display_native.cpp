#ifndef PIO_UNIT_TESTING

#define SDL_MAIN_HANDLED
#include <SDL.h>

#include "stopwatch.h"
#include "stopwatch_modules/lvgl/timer_view.h"

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// The pinned M5GFX C152 driver exposes a 468 × 468 drawable area.
constexpr int kSize = 468;
constexpr int kToggleX = 160;
constexpr int kResetX = 308;
constexpr int kButtonY = 336;
constexpr int kBufferRows = 48;

void require_sdl(bool condition) {
    if (!condition) throw std::runtime_error(SDL_GetError());
}

class Preview {
public:
    explicit Preview(bool headless) : headless_(headless), frame_(kSize * kSize) {}
    ~Preview();

    void begin();
    void step(std::uint32_t now);
    void check(bool running, std::uint64_t elapsed_ms) const;
    void capture(const std::filesystem::path& path);
    bool open() const { return open_; }

private:
    static void flush(lv_display_t* display, const lv_area_t* area, std::uint8_t* pixels);
    static void read_pointer(lv_indev_t* indev, lv_indev_data_t* data);
    void poll_events(std::uint32_t now);
    void apply(stopwatch_lvgl::Actions actions, std::uint32_t now);
    void present();

    bool headless_;
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    SDL_Texture* texture_ = nullptr;
    lv_display_t* display_ = nullptr;
    lv_indev_t* pointer_ = nullptr;
    lv_point_t pointer_position_ = {};
    bool pointer_down_ = false;
    bool open_ = true;
    bool dirty_ = false;
    std::vector<std::uint32_t> draw_buffer_;
    std::vector<std::uint16_t> frame_;
    Stopwatch timer_;
    stopwatch_lvgl::TimerView view_;
    std::uint32_t now_ = 0;
};

Preview::~Preview() {
    if (pointer_) lv_indev_delete(pointer_);
    if (display_) lv_display_delete(display_);
    if (texture_) SDL_DestroyTexture(texture_);
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}

void Preview::begin() {
    SDL_SetMainReady();
    require_sdl(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) == 0);
    window_ = SDL_CreateWindow("M5Stack StopWatch", SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED, kSize, kSize,
                               headless_ ? SDL_WINDOW_HIDDEN : SDL_WINDOW_SHOWN);
    require_sdl(window_ != nullptr);
    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_SOFTWARE);
    require_sdl(renderer_ != nullptr);
    texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGB565,
                                 SDL_TEXTUREACCESS_STREAMING, kSize, kSize);
    require_sdl(texture_ != nullptr);

    lv_init();
    display_ = lv_display_create(kSize, kSize);
    if (!display_) throw std::runtime_error("Could not create LVGL display");
    const auto bytes = lv_draw_buf_width_to_stride(kSize, LV_COLOR_FORMAT_RGB565) * kBufferRows;
    draw_buffer_.resize(bytes / sizeof(draw_buffer_[0]));
    lv_display_set_color_format(display_, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(display_, draw_buffer_.data(), nullptr, bytes,
                           LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_user_data(display_, this);
    lv_display_set_flush_cb(display_, flush);

    pointer_ = lv_indev_create();
    if (!pointer_) throw std::runtime_error("Could not create LVGL pointer");
    lv_indev_set_type(pointer_, LV_INDEV_TYPE_POINTER);
    lv_indev_set_mode(pointer_, LV_INDEV_MODE_EVENT);
    lv_indev_set_display(pointer_, display_);
    lv_indev_set_user_data(pointer_, this);
    lv_indev_set_read_cb(pointer_, read_pointer);

    view_.create(display_);
    lv_refr_now(display_);
    present();
}

void Preview::flush(lv_display_t* display, const lv_area_t* area, std::uint8_t* pixels) {
    auto* preview = static_cast<Preview*>(lv_display_get_user_data(display));
    const auto row_bytes = lv_area_get_width(area) * sizeof(std::uint16_t);
    const auto stride = lv_display_get_buf_active(display)->header.stride;
    for (int y = area->y1; y <= area->y2; ++y) {
        auto* row = preview->frame_.data() + y * kSize + area->x1;
        std::memcpy(row, pixels + (y - area->y1) * stride, row_bytes);
    }
    preview->dirty_ = true;
    lv_display_flush_ready(display);
}

void Preview::read_pointer(lv_indev_t* indev, lv_indev_data_t* data) {
    auto* preview = static_cast<Preview*>(lv_indev_get_user_data(indev));
    data->state = preview->pointer_down_ ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
    data->point = preview->pointer_position_;
}

void Preview::poll_events(std::uint32_t now) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            open_ = false;
        } else if (event.type == SDL_MOUSEMOTION) {
            pointer_position_ = {event.motion.x, event.motion.y};
            lv_indev_read(pointer_);
        } else if ((event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP) &&
                   event.button.button == SDL_BUTTON_LEFT) {
            pointer_position_ = {event.button.x, event.button.y};
            pointer_down_ = event.type == SDL_MOUSEBUTTONDOWN;
            lv_indev_read(pointer_);
        } else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
            const auto key = event.key.keysym.sym;
            apply({key == SDLK_a || key == SDLK_SPACE, key == SDLK_b || key == SDLK_r}, now);
        }
        apply(view_.take_actions(), now);
    }
}

void Preview::apply(stopwatch_lvgl::Actions actions, std::uint32_t now) {
    if (actions.toggle) timer_.toggle(now);
    if (actions.reset) timer_.reset(now);
}

void Preview::step(std::uint32_t now) {
    lv_tick_inc(now - now_);
    now_ = now;
    poll_events(now);
    if (pointer_down_) lv_indev_read(pointer_);
    timer_.update(now);
    view_.render(timer_.elapsed_ms() / 100, timer_.running());
    lv_timer_handler();
    present();
}

void Preview::present() {
    if (!dirty_) return;
    require_sdl(SDL_UpdateTexture(texture_, nullptr, frame_.data(),
                                  kSize * sizeof(std::uint16_t)) == 0);
    require_sdl(SDL_RenderCopy(renderer_, texture_, nullptr, nullptr) == 0);
    SDL_RenderPresent(renderer_);
    dirty_ = false;
}

void Preview::check(bool running, std::uint64_t elapsed_ms) const {
    if (timer_.running() != running || timer_.elapsed_ms() != elapsed_ms) {
        throw std::runtime_error("Unexpected timer state at " + std::to_string(now_) + " ms: " +
                                 (timer_.running() ? "running at " : "paused at ") +
                                 std::to_string(timer_.elapsed_ms()) + " ms");
    }
}

void Preview::capture(const std::filesystem::path& path) {
    lv_refr_now(display_);
    present();
    std::ofstream file(path, std::ios::binary);
    for (const auto pixel : frame_) {
        file.put(static_cast<char>(pixel & 0xff));
        file.put(static_cast<char>(pixel >> 8));
    }
    file.close();
    if (!file) throw std::runtime_error("Could not write " + path.string());
}

void pointer_event(Preview& preview, std::uint32_t time, int x, int y, bool down) {
    SDL_Event event = {};
    event.type = down ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.state = down ? SDL_PRESSED : SDL_RELEASED;
    event.button.x = x;
    event.button.y = y;
    require_sdl(SDL_PushEvent(&event) == 1);
    preview.step(time);
}

void click(Preview& preview, std::uint32_t time, int x) {
    pointer_event(preview, time, x, kButtonY, true);
    pointer_event(preview, time, x, kButtonY, false);
}

void replay(Preview& preview, const std::string& scenario, const std::filesystem::path& output) {
    if (scenario == "toggle") {
        preview.check(false, 0);
        preview.capture(output / "idle.rgb565");
        pointer_event(preview, 100, kToggleX, kButtonY, true);
        preview.step(850);
        preview.check(false, 0);
        pointer_event(preview, 850, kToggleX, kButtonY, false);
        preview.check(true, 0);
        preview.step(2100);
        preview.check(true, 1250);
        preview.capture(output / "running.rgb565");
        click(preview, 2580, kToggleX);
        preview.step(3200);
        preview.check(false, 1730);
        preview.capture(output / "paused.rgb565");
        click(preview, 3350, kToggleX);
        preview.step(3750);
        preview.check(true, 2130);
        preview.capture(output / "resumed.rgb565");
    } else if (scenario == "reset") {
        click(preview, 100, kToggleX);
        preview.step(1020);
        preview.check(true, 920);
        click(preview, 1100, kResetX);
        preview.check(true, 0);
        preview.capture(output / "reset-running.rgb565");
        preview.step(1460);
        preview.check(true, 360);
        click(preview, 1540, kToggleX);
        preview.check(false, 440);
        click(preview, 2000, kResetX);
        preview.step(2300);
        preview.check(false, 0);
        preview.capture(output / "reset-paused.rgb565");
    } else {
        throw std::runtime_error("Unknown scenario " + scenario);
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const bool headless = argc == 4 && std::string(argv[1]) == "--scenario";
    if (argc != 1 && !headless) {
        std::cerr << "Usage: " << argv[0] << " [--scenario toggle|reset OUTPUT_DIRECTORY]\n";
        return 1;
    }
    try {
        Preview preview(headless);
        preview.begin();
        if (headless) {
            replay(preview, argv[2], argv[3]);
        } else {
            const auto start = SDL_GetTicks();
            while (preview.open()) {
                preview.step(SDL_GetTicks() - start);
                SDL_Delay(5);
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "StopWatch SDL preview: " << error.what() << '\n';
        return 1;
    }
}

#endif
