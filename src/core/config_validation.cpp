#include "core/config_validation.h"

#include <stdio.h>
#include <string.h>

#include "config.h"

namespace conveyor {

ValidationResult ValidateConfig(const FirmwareConfig* config) {
    ValidationResult result;
    result.valid = false;
    result.error_count = 0;

    if (config == nullptr) {
        snprintf(result.errors[result.error_count++], sizeof(result.errors[0]),
                 "null config");
        return result;
    }

    const auto add_error = [&result](const char* message) {
        if (result.error_count < sizeof(result.errors) / sizeof(result.errors[0])) {
            snprintf(result.errors[result.error_count++],
                     sizeof(result.errors[0]), "%s", message);
        }
    };

    if (config->wifi_ssid[0] == '\0') {
        add_error("missing field wifi_ssid");
    }
    if (config->wifi_pass[0] == '\0') {
        add_error("missing field wifi_pass");
    }
    if (config->api_url[0] == '\0') {
        add_error("missing field api_url");
    } else if (strncmp(config->api_url, "http://", 7) != 0 &&
               strncmp(config->api_url, "https://", 8) != 0) {
        add_error("api_url must start with http:// or https://");
    } else {
        const size_t scheme_length =
            strncmp(config->api_url, "https://", 8) == 0 ? 8 : 7;
        if (strlen(config->api_url) <= scheme_length) {
            add_error("api_url has no host");
        }
    }
    if (config->api_token[0] == '\0') {
        add_error("missing field api_token");
    }

    if (config->belt_speed_percent < conveyor_config::kMinBeltSpeedPercent ||
        config->belt_speed_percent > conveyor_config::kMaxBeltSpeedPercent) {
        add_error("belt_speed_percent out of range");
    }

    const auto timeout_out_of_range = [](uint32_t value) {
        return value < conveyor_config::kMinTimeoutMs ||
               value > conveyor_config::kMaxTimeoutMs;
    };
    if (timeout_out_of_range(config->http_timeout_ms)) {
        add_error("http_timeout_ms out of range");
    }
    if (timeout_out_of_range(config->exit_timeout_ms)) {
        add_error("exit_timeout_ms out of range");
    }
    if (config->nfc_poll_ms < conveyor_config::kMinNfcPollMs ||
        config->nfc_poll_ms > conveyor_config::kMaxNfcPollMs) {
        add_error("nfc_poll_ms out of range");
    }

    result.valid = result.error_count == 0;
    return result;
}

void MaskSecret(const char* secret, char* out, size_t out_capacity) {
    if (out == nullptr || out_capacity == 0) {
        return;
    }
    const size_t length = secret == nullptr ? 0 : strlen(secret);
    snprintf(out, out_capacity, "********(%u)", static_cast<unsigned>(length));
}

}  // namespace conveyor
