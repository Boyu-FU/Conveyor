#include <unity.h>

#include <string.h>

#include "core/http_protocol.h"

void setUp(void) {}
void tearDown(void) {}

static void test_response_contract(void) {
    conveyor::HealthSnapshot health = {};
    strncpy(health.firmware_version, "0.9.0",
            sizeof(health.firmware_version) - 1);
    strncpy(health.sha256, "abc", sizeof(health.sha256) - 1);
    health.uptime_seconds = 732;

    char body[512];
    conveyor::BuildPingBody(body, sizeof(body));
    TEST_ASSERT_EQUAL_STRING("{\"status\":\"ok\"}", body);

    conveyor::BuildHealthBody(&health, body, sizeof(body));
    TEST_ASSERT_EQUAL_STRING(
        "{\"firmware_version\":\"0.9.0\",\"sha256\":\"abc\","
        "\"uptime_seconds\":732,\"last_package_ref\":null,"
        "\"last_error_code\":null,\"last_error_timestamp\":null}",
        body);

    conveyor::BuildConfigOkBody(body, sizeof(body));
    TEST_ASSERT_EQUAL_STRING("{\"status\":\"ok\",\"restart_required\":true}",
                             body);
    conveyor::BuildMissingFieldBody("api_url", body, sizeof(body));
    TEST_ASSERT_EQUAL_STRING(
        "{\"error\":\"missing_field\",\"field\":\"api_url\"}", body);
    conveyor::BuildNotFoundBody(body, sizeof(body));
    TEST_ASSERT_EQUAL_STRING("{\"error\":\"not_found\"}", body);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_response_contract);
    return UNITY_END();
}
