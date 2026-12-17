#if defined(STOPWATCH_MODULE_SETUP)

#include "stopwatch_modules/setup.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <M5Unified.h>
#include <Preferences.h>
#include <cstring>
#include <string_view>

#include "stopwatch_modules/power.h"

#if defined(STOPWATCH_MODULE_SETUP_AP)
#include <WiFi.h>
#include <esp_http_server.h>
#include <esp_system.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "stopwatch_companion_html.h"
#endif

namespace stopwatch_setup {
namespace {

constexpr char kPrefix[] = "SW1 ";
constexpr size_t kPrefixLength = sizeof(kPrefix) - 1;
constexpr size_t kRequestCapacity = 192;
constexpr size_t kReplyCapacity = 640;
constexpr uint8_t kDefaultBrightness = 128;
constexpr uint8_t kMinimumBrightness = 16;
constexpr size_t kReadBudget = 96;
constexpr uint32_t kLineTimeoutMs = 750;
#if defined(STOPWATCH_MODULE_SETUP_AP)
constexpr char kProfile[] = "setup-ap";
#else
constexpr char kProfile[] = "setup";
#endif

Preferences preferences;
bool settings_ready = false;
bool display_fallback = false;
uint8_t current_brightness = kDefaultBrightness;
char serial_line[kRequestCapacity + kPrefixLength + 1];
size_t serial_length = 0;
bool discard_serial_line = false;
uint32_t last_serial_byte_at = 0;

class RequestReader {
public:
    RequestReader(const char* body, size_t length) : remaining_(body, length) {}

    int read() {
        if (remaining_.empty()) return -1;
        const auto value = static_cast<unsigned char>(remaining_.front());
        remaining_.remove_prefix(1);
        return value;
    }

    size_t readBytes(char* buffer, size_t length) {
        if (length > remaining_.size()) length = remaining_.size();
        memcpy(buffer, remaining_.data(), length);
        remaining_.remove_prefix(length);
        return length;
    }

    bool only_trailing_whitespace() const {
        return remaining_.find_first_not_of(" \t\r\n") == std::string_view::npos;
    }

private:
    std::string_view remaining_;
};

void set_nullable(JsonObject data, const char* key, int value) {
    if (value < 0) {
        data[key] = nullptr;
    } else {
        data[key] = value;
    }
}

const char* handle_command(JsonObjectConst request, JsonObject data) {
    const auto command = request["cmd"].as<JsonString>();
    if (command.isNull()) return "Invalid command.";

    if (command == "settings.set") {
        if (request.size() != 3 || !request["brightness"].is<uint8_t>()) {
            return "Brightness must be a whole number from 16 to 255.";
        }
        const auto requested = request["brightness"].as<uint8_t>();
        if (requested < kMinimumBrightness) {
            return "Brightness must be a whole number from 16 to 255.";
        }
        if (!settings_ready ||
            (requested != current_brightness &&
             preferences.putUChar("brightness", requested) != sizeof(uint8_t))) {
            return "The watch could not save brightness.";
        }
        if (requested != current_brightness) {
            current_brightness = requested;
            M5.Display.setBrightness(current_brightness);
        }
        data["brightness"] = current_brightness;
        return nullptr;
    }

    if (request.size() != 2) return "Unexpected request fields.";
    if (command == "hello") {
        data["protocol"] = 1;
        data["settingsWritable"] = settings_ready;
        data["minBrightness"] = kMinimumBrightness;
        data["maxBrightness"] = UINT8_MAX;
        data["brightness"] = current_brightness;
    } else if (command == "diagnostics.get") {
        const auto& power = stopwatch_power::snapshot();
        set_nullable(data, "batteryPercent", power.battery_percent);
        set_nullable(data, "batteryMv", power.battery_mv);
        set_nullable(data, "vbusMv", power.vbus_mv);
        if (power.charging_valid) {
            data["charging"] = power.charging;
        } else {
            data["charging"] = nullptr;
        }
        data["freeDramBytes"] = power.free_dram_bytes;
        data["freePsramBytes"] = power.free_psram_bytes;
        data["panelWidth"] = M5.Display.width();
        data["panelHeight"] = M5.Display.height();
        data["psramBytes"] = static_cast<uint32_t>(ESP.getPsramSize());
        data["displayFallback"] = display_fallback;
        data["touchCapable"] = M5.Touch.isEnabled();
        data["profile"] = kProfile;
        data["boardRev"] = M5.getBoard() == m5::board_t::board_M5StopWatch ? "C152" : "unknown";
    } else {
        return "Unknown command.";
    }
    return nullptr;
}

bool make_reply(const char* body, size_t length, char (&output)[kReplyCapacity]) {
    JsonDocument incoming;
    RequestReader reader(body, length);
    const auto parse_error = deserializeJson(incoming, reader,
                                             DeserializationOption::NestingLimit(2));
    const auto request = incoming.as<JsonObjectConst>();
    if (parse_error || !reader.only_trailing_whitespace() ||
        !request["id"].is<uint32_t>() || request["id"].as<uint32_t>() == 0) {
        return false;
    }
    JsonDocument reply;
    reply["id"] = request["id"].as<uint32_t>();
    const char* error = handle_command(request, reply["data"].to<JsonObject>());
    reply["ok"] = error == nullptr;
    if (error != nullptr) {
        reply.remove("data");
        reply["error"] = error;
    }
    if (reply.overflowed() || measureJson(reply) >= sizeof(output)) return false;
    serializeJson(reply, output, sizeof(output));
    return true;
}

void poll_serial(uint32_t now_ms) {
    if (serial_length != 0 && now_ms - last_serial_byte_at >= kLineTimeoutMs) {
        serial_length = 0;
        discard_serial_line = false;
    }
    for (size_t count = 0; count < kReadBudget && Serial.available(); ++count) {
        const int byte = Serial.read();
        if (byte < 0) break;
        last_serial_byte_at = now_ms;
        if (byte == '\n') {
            if (!discard_serial_line && serial_length > kPrefixLength &&
                memcmp(serial_line, kPrefix, kPrefixLength) == 0) {
                char reply[kReplyCapacity];
                if (make_reply(serial_line + kPrefixLength, serial_length - kPrefixLength, reply)) {
                    Serial.printf("%s%s\n", kPrefix, reply);
                }
            }
            serial_length = 0;
            discard_serial_line = false;
        } else if (serial_length + 1 >= sizeof(serial_line)) {
            discard_serial_line = true;
        } else {
            serial_line[serial_length++] = static_cast<char>(byte);
        }
    }
}

#if defined(STOPWATCH_MODULE_SETUP_AP)
constexpr char kApAddress[] = "192.168.4.1";
constexpr char kApOrigin[] = "http://192.168.4.1";
constexpr uint32_t kApLifetimeMs = 5 * 60 * 1000;
constexpr uint32_t kMinimumRequestIntervalMs = 125;
constexpr uint32_t kHttpBodyTimeoutMs = 1000;
constexpr uint32_t kHttpLoopWaitMs = 500;
constexpr unsigned kSessionRequestLimit = 80;
constexpr char kJsonType[] = "application/json";

struct HttpCommand {
    uint32_t sequence;
    uint32_t queued_at;
    size_t length;
    char body[kRequestCapacity];
};

struct HttpReply {
    uint32_t sequence;
    char body[kReplyCapacity];
};

httpd_handle_t server = nullptr;
QueueHandle_t commands = nullptr;
QueueHandle_t replies = nullptr;
uint32_t hotspot_started_at = 0;
uint32_t last_request_at = 0;
unsigned requests_served = 0;
uint32_t http_sequence = 0;
char request_key[33];

void random_hex(char* output, size_t digits) {
    constexpr char hex[] = "0123456789abcdef";
    uint8_t bytes[16];
    esp_fill_random(bytes, digits / 2);
    for (size_t i = 0; i < digits / 2; ++i) {
        *output++ = hex[bytes[i] >> 4];
        *output++ = hex[bytes[i] & 15];
    }
    *output = '\0';
}

void http_headers(httpd_req_t* request) {
    httpd_resp_set_hdr(request, "Cache-Control", "no-store");
    httpd_resp_set_hdr(request, "X-Content-Type-Options", "nosniff");
    httpd_resp_set_hdr(request, "X-Frame-Options", "DENY");
    httpd_resp_set_hdr(request, "Referrer-Policy", "no-referrer");
}

esp_err_t reject_http_json(httpd_req_t* request, const char* status, const char* reason, const char* message) {
    http_headers(request);
    httpd_resp_set_status(request, status);
    httpd_resp_set_type(request, kJsonType);
    JsonDocument doc;
    doc["ok"] = false;
    doc["reason"] = reason;
    doc["error"] = message;
    char buf[192];
    const size_t n = serializeJson(doc, buf, sizeof(buf));
    httpd_resp_send(request, buf, n);
    return ESP_FAIL;  // Close the socket, including when its request body is unread.
}

esp_err_t reject_http(httpd_req_t* request, const char* status, const char* message) {
    http_headers(request);
    httpd_resp_set_status(request, status);
    httpd_resp_set_type(request, "text/plain");
    httpd_resp_sendstr(request, message);
    return ESP_FAIL;  // Close the socket, including when its request body is unread.
}

bool header_equals(httpd_req_t* request, const char* name, const char* expected) {
    char actual[40];
    return httpd_req_get_hdr_value_str(request, name, actual, sizeof(actual)) == ESP_OK &&
           strcmp(actual, expected) == 0;
}

bool authorized(httpd_req_t* request) {
    char supplied[sizeof(request_key)];
    if (httpd_req_get_hdr_value_len(request, "X-Setup-Key") != sizeof(request_key) - 1 ||
        httpd_req_get_hdr_value_str(request, "X-Setup-Key", supplied, sizeof(supplied)) != ESP_OK) {
        return false;
    }
    unsigned difference = 0;
    for (size_t i = 0; i < sizeof(request_key) - 1; ++i) {
        difference |= supplied[i] ^ request_key[i];
    }
    return difference == 0;
}

esp_err_t serve_page(httpd_req_t* request) {
    if (!header_equals(request, "Host", kApAddress)) {
        return reject_http(request, "403 Forbidden", "Open the watch address directly.");
    }
    http_headers(request);
    httpd_resp_set_type(request, "text/html; charset=utf-8");
    httpd_resp_set_hdr(request, "Content-Encoding", "gzip");
    return httpd_resp_send(request, reinterpret_cast<const char*>(kStopwatchCompanionGzip),
                           sizeof(kStopwatchCompanionGzip));
}

esp_err_t serve_command(httpd_req_t* request) {
    const uint32_t now_ms = millis();
    if (!header_equals(request, "Host", kApAddress) ||
        !header_equals(request, "Origin", kApOrigin) || !authorized(request)) {
        return reject_http_json(request, "403 Forbidden", "unauthorized", "Check the setup key and watch address.");
    }
    if (now_ms - hotspot_started_at >= kApLifetimeMs) {
        return reject_http_json(request, "503 Service Unavailable", "session_expired", "The hotspot session has ended.");
    }
    if (requests_served >= kSessionRequestLimit) {
        return reject_http_json(request, "429 Too Many Requests", "request_limit_reached",
                                "Hotspot request limit reached. Restart the hotspot.");
    }
    if (requests_served != 0 && now_ms - last_request_at < kMinimumRequestIntervalMs) {
        return reject_http_json(request, "429 Too Many Requests", "rate_limited", "Slow down and try again.");
    }
    if (!header_equals(request, "Content-Type", kJsonType)) {
        return reject_http(request, "415 Unsupported Media Type", "Expected a JSON request.");
    }
    if (request->content_len == 0 || request->content_len > kRequestCapacity) {
        return reject_http(request, "413 Content Too Large", "The request is too large.");
    }
    ++requests_served;
    last_request_at = now_ms;
    HttpCommand command{};
    command.sequence = ++http_sequence;
    while (command.length < request->content_len) {
        if (millis() - now_ms >= kHttpBodyTimeoutMs) {
            return reject_http(request, "408 Request Timeout", "The request was incomplete.");
        }
        const int read = httpd_req_recv(request, command.body + command.length,
                                       request->content_len - command.length);
        if (read == HTTPD_SOCK_ERR_TIMEOUT) {
            return reject_http(request, "408 Request Timeout", "The request was incomplete.");
        }
        if (read <= 0) return ESP_FAIL;
        command.length += static_cast<size_t>(read);
    }
    command.queued_at = millis();
    if (command.queued_at - now_ms >= kHttpBodyTimeoutMs) {
        return reject_http(request, "408 Request Timeout", "The request was incomplete.");
    }
    if (command.queued_at - hotspot_started_at >= kApLifetimeMs) {
        return reject_http_json(request, "503 Service Unavailable", "session_expired", "The hotspot session has ended.");
    }
    if (xQueueSend(commands, &command, 0) != pdTRUE) {
        return reject_http_json(request, "503 Service Unavailable", "busy", "The watch is busy.");
    }

    HttpReply reply{};
    do {
        const auto elapsed = millis() - command.queued_at;
        if (elapsed >= kHttpLoopWaitMs ||
            xQueueReceive(replies, &reply, pdMS_TO_TICKS(kHttpLoopWaitMs - elapsed)) != pdTRUE) {
            return reject_http_json(request, "503 Service Unavailable", "busy", "The watch is busy.");
        }
    } while (reply.sequence != command.sequence);
    if (reply.body[0] == '\0') {
        return reject_http(request, "400 Bad Request", "Invalid setup request.");
    }
    http_headers(request);
    httpd_resp_set_type(request, kJsonType);
    return httpd_resp_sendstr(request, reply.body);
}

void stop_hotspot() {
    WiFi.mode(WIFI_OFF);
    if (server != nullptr) {
        httpd_stop(server);
        server = nullptr;
    }
    memset(request_key, 0, sizeof(request_key));
    xQueueReset(commands);
    xQueueReset(replies);
    Serial.println("StopWatch setup hotspot stopped.");
}

void poll_hotspot() {
    if (server == nullptr) return;
    if (millis() - hotspot_started_at >= kApLifetimeMs) {
        stop_hotspot();
        return;
    }
    HttpCommand command{};
    if (xQueueReceive(commands, &command, 0) != pdTRUE ||
        millis() - command.queued_at >= kHttpLoopWaitMs) {
        return;
    }
    HttpReply reply{};
    reply.sequence = command.sequence;
    make_reply(command.body, command.length, reply.body);
    xQueueOverwrite(replies, &reply);
}
#endif

}  // namespace

void begin() {
    settings_ready = preferences.begin("stopwatch-setup", false);
    if (settings_ready) {
        const auto saved = preferences.getUChar("brightness", kDefaultBrightness);
        if (saved >= kMinimumBrightness) current_brightness = saved;
    }
    M5.Display.setBrightness(current_brightness);
#if defined(STOPWATCH_MODULE_SETUP_AP)
    commands = xQueueCreate(1, sizeof(HttpCommand));
    replies = xQueueCreate(1, sizeof(HttpReply));
#endif
}

void set_display_fallback(bool fallback) {
    display_fallback = fallback;
}

void poll(uint32_t now_ms) {
    poll_serial(now_ms);
#if defined(STOPWATCH_MODULE_SETUP_AP)
    poll_hotspot();
#endif
}

void toggle_hotspot() {
#if defined(STOPWATCH_MODULE_SETUP_AP)
    if (server != nullptr) {
        stop_hotspot();
        return;
    }
    if (commands == nullptr || replies == nullptr) {
        Serial.println("StopWatch setup hotspot is unavailable.");
        return;
    }
    WiFi.persistent(false);
    if (!WiFi.mode(WIFI_AP)) {
        Serial.println("StopWatch could not start the setup radio.");
        return;
    }
    char suffix[7];
    char ssid[24];
    char passphrase[25];
    random_hex(suffix, sizeof(suffix) - 1);
    random_hex(passphrase, sizeof(passphrase) - 1);
    random_hex(request_key, sizeof(request_key) - 1);
    snprintf(ssid, sizeof(ssid), "StopWatch-Setup-%s", suffix);
    const IPAddress address(192, 168, 4, 1);
    const bool started = WiFi.softAPConfig(address, address, IPAddress(255, 255, 255, 0)) &&
                         WiFi.softAP(ssid, passphrase, 1, false, 1);
    if (!started) {
        memset(passphrase, 0, sizeof(passphrase));
        stop_hotspot();
        return;
    }
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.max_open_sockets = 2;
    config.lru_purge_enable = true;
    config.recv_wait_timeout = 1;
    config.send_wait_timeout = 1;
    const httpd_uri_t page = {"/", HTTP_GET, serve_page, nullptr};
    const httpd_uri_t endpoint = {"/api/setup", HTTP_POST, serve_command, nullptr};
    hotspot_started_at = millis();
    requests_served = 0;
    if (httpd_start(&server, &config) != ESP_OK ||
        httpd_register_uri_handler(server, &page) != ESP_OK ||
        httpd_register_uri_handler(server, &endpoint) != ESP_OK) {
        memset(passphrase, 0, sizeof(passphrase));
        stop_hotspot();
        return;
    }
    Serial.printf("StopWatch setup hotspot for 5 minutes\nSSID: %s\nWPA2: %s\nSetup key: %s\nPage: %s/\n",
                  ssid, passphrase, request_key, kApOrigin);
    memset(passphrase, 0, sizeof(passphrase));
#endif
}

}  // namespace stopwatch_setup

#endif
