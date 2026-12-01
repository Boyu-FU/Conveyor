#include <unity.h>

#include <string.h>

#include "core/config_validation.h"

void setUp(void) {}
void tearDown(void) {}

namespace {

conveyor::FirmwareConfig MakeValidConfig() {
    conveyor::FirmwareConfig config = {};
    strncpy(config.wifi_ssid, "MyNetwork", sizeof(config.wifi_ssid) - 1);
    strncpy(config.wifi_pass, "secret", sizeof(config.wifi_pass) - 1);
    strncpy(config.api_url, "http://localhost/api/index.php",
            sizeof(config.api_url) - 1);
    strncpy(config.api_token, "token", sizeof(config.api_token) - 1);
    config.belt_speed_percent = 50;
    config.http_timeout_ms = 5000;
    config.exit_timeout_ms = 3000;
    config.nfc_poll_ms = 500;
    return config;
}

}  // namespace

static void test_accepts_complete_config(void) {
    const conveyor::FirmwareConfig config = MakeValidConfig();
    const auto result = conveyor::ValidateConfig(&config);
    TEST_ASSERT_TRUE(result.valid);
    TEST_ASSERT_EQUAL_UINT8(0, result.error_count);
}

static void test_rejects_invalid_fields(void) {
    auto config = MakeValidConfig();
    config.wifi_ssid[0] = '\0';
    strncpy(config.api_url, "ftp://localhost/api", sizeof(config.api_url) - 1);
    config.api_token[0] = '\0';
    config.belt_speed_percent = 0;
    config.http_timeout_ms = 50;
    config.nfc_poll_ms = 10000;

    const auto result = conveyor::ValidateConfig(&config);
    TEST_ASSERT_FALSE(result.valid);
    TEST_ASSERT_TRUE(result.error_count >= 6);
}

static void test_masks_secrets(void) {
    char masked[32];
    conveyor::MaskSecret("abcd", masked, sizeof(masked));
    TEST_ASSERT_EQUAL_STRING("********(4)", masked);
    conveyor::MaskSecret("", masked, sizeof(masked));
    TEST_ASSERT_EQUAL_STRING("********(0)", masked);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_accepts_complete_config);
    RUN_TEST(test_rejects_invalid_fields);
    RUN_TEST(test_masks_secrets);
    return UNITY_END();
}
