#include "bootstrap_test.h"

#include <stdint.h>
#include <string.h>

#include <string>
#include <vector>

#include "NetworkFsm.h"
#include "TrafficFSM.h"
#include "config.h"
#include "core/config_validation.h"
#include "core/http_protocol.h"
#include "nfc_parse.h"

using namespace conveyor_bootstrap;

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

struct ParseOutcome {
    conveyor_bootstrap::ParseStatus status =
        conveyor_bootstrap::PARSE_NO_NDEF;
    std::string ref;
};

ParseOutcome ParseText(const std::string& text) {
    char ref[conveyor_config::kProductRefCapacity] = {0};
    const auto status = conveyor_bootstrap::ParseProductRef(
        reinterpret_cast<const uint8_t*>(text.data()), text.size(), ref,
        sizeof(ref));
    return ParseOutcome{status, ref};
}

}  // namespace

TEST(traffic_fsm_normal_cycle) {
    using conveyor_bootstrap::TrafficState;
    using conveyor_bootstrap::process_event;

    TrafficState state = TRAFFIC_RED;
    state = process_event(state, TRAFFIC_TIMER_TICK);
    EXPECT_TRUE(state == TRAFFIC_GREEN);
    state = process_event(state, TRAFFIC_TIMER_TICK);
    EXPECT_TRUE(state == TRAFFIC_YELLOW);
    state = process_event(state, TRAFFIC_TIMER_TICK);
    EXPECT_TRUE(state == TRAFFIC_RED);
}

TEST(traffic_fsm_fault_and_reset) {
    using conveyor_bootstrap::process_event;

    EXPECT_TRUE(process_event(TRAFFIC_GREEN, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    EXPECT_TRUE(process_event(TRAFFIC_YELLOW, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    EXPECT_TRUE(process_event(TRAFFIC_ERROR, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    EXPECT_TRUE(process_event(TRAFFIC_ERROR, TRAFFIC_RESET) == TRAFFIC_RED);
    EXPECT_TRUE(process_event(TRAFFIC_RED, TRAFFIC_RESET) == TRAFFIC_RED);
}

TEST(nfc_parse_success_with_and_without_space) {
    auto outcome = ParseText("REF: P042");
    EXPECT_TRUE(outcome.status == conveyor_bootstrap::PARSE_OK);
    EXPECT_STR_EQ(outcome.ref.c_str(), "P042");

    outcome = ParseText("REF:P042");
    EXPECT_TRUE(outcome.status == conveyor_bootstrap::PARSE_OK);
    EXPECT_STR_EQ(outcome.ref.c_str(), "P042");
}

TEST(nfc_parse_ndef_text_record_with_language_code) {
    std::vector<uint8_t> payload;
    const std::string text = "REF: EAU";
    payload.push_back(0x81);
    payload.push_back('e');
    payload.push_back('n');
    for (char ch : text) {
        payload.push_back(static_cast<uint8_t>(ch));
    }

    char ref[conveyor_config::kProductRefCapacity] = {0};
    const auto status = conveyor_bootstrap::ParseProductRef(
        payload.data(), payload.size(), ref, sizeof(ref));
    EXPECT_TRUE(status == conveyor_bootstrap::PARSE_OK);
    EXPECT_STR_EQ(ref, "EAU");
}

TEST(nfc_parse_error_cases) {
    EXPECT_TRUE(ParseText("").status == conveyor_bootstrap::PARSE_NO_NDEF);
    EXPECT_TRUE(ParseText("PRODUCT P042").status ==
                conveyor_bootstrap::PARSE_NO_REF);
    EXPECT_TRUE(ParseText("ref: P042").status ==
                conveyor_bootstrap::PARSE_NO_REF);
    EXPECT_TRUE(ParseText("REF:").status ==
                conveyor_bootstrap::PARSE_INVALID_FORMAT);
    EXPECT_TRUE(ParseText("REF:  P042").status ==
                conveyor_bootstrap::PARSE_INVALID_FORMAT);
    EXPECT_TRUE(ParseText("REF: A B").status ==
                conveyor_bootstrap::PARSE_INVALID_FORMAT);
    EXPECT_TRUE(ParseText("REF: ABCDEFGHIJKLMNOP").status ==
                conveyor_bootstrap::PARSE_TOO_LONG);
}

TEST(config_validation_accepts_complete_config) {
    const conveyor::FirmwareConfig config = MakeValidConfig();
    const auto result = conveyor::ValidateConfig(&config);
    EXPECT_TRUE(result.valid);
    EXPECT_EQ(result.error_count, 0);
}

TEST(config_validation_rejects_invalid_fields) {
    auto config = MakeValidConfig();
    config.wifi_ssid[0] = '\0';
    strncpy(config.api_url, "ftp://localhost/api", sizeof(config.api_url) - 1);
    config.api_token[0] = '\0';
    config.belt_speed_percent = 0;
    config.http_timeout_ms = 50;
    config.nfc_poll_ms = 10000;

    const auto result = conveyor::ValidateConfig(&config);
    EXPECT_FALSE(result.valid);
    EXPECT_TRUE(result.error_count >= 6);
}

TEST(config_validation_masks_secrets) {
    char masked[32];
    conveyor::MaskSecret("abcd", masked, sizeof(masked));
    EXPECT_STR_EQ(masked, "********(4)");
    conveyor::MaskSecret("", masked, sizeof(masked));
    EXPECT_STR_EQ(masked, "********(0)");
}

TEST(network_fsm_three_retries_then_failed) {
    conveyor::NetworkFsm fsm = {};
    conveyor::NetworkFsm_Reset(&fsm, 0);
    EXPECT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_CONNECT_REQUEST,
                                             0)
                    .state == conveyor::NET_CONNECTING);
    EXPECT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             4999)
                    .state == conveyor::NET_CONNECTING);
    EXPECT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             5000)
                    .state == conveyor::NET_TIMEOUT);

    auto snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                                  5001);
    EXPECT_TRUE(snapshot.state == conveyor::NET_RETRYING);
    EXPECT_EQ(snapshot.retry_count, 1);

    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5002);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 10002);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             10003);
    EXPECT_TRUE(snapshot.state == conveyor::NET_RETRYING);
    EXPECT_EQ(snapshot.retry_count, 2);

    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 10004);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 15004);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             15005);
    EXPECT_TRUE(snapshot.state == conveyor::NET_FAILED);
    EXPECT_EQ(snapshot.retry_count, 3);

    EXPECT_TRUE(conveyor::NetworkFsm_Process(&fsm,
                                             conveyor::NET_CONNECT_REQUEST,
                                             16000)
                    .state == conveyor::NET_FAILED);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_RESET, 16001);
    EXPECT_TRUE(snapshot.state == conveyor::NET_DISCONNECTED);
    EXPECT_EQ(snapshot.retry_count, 0);
}

TEST(network_fsm_link_up_clears_retries) {
    conveyor::NetworkFsm fsm = {};
    conveyor::NetworkFsm_Reset(&fsm, 0);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_CONNECT_REQUEST, 0);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5000);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5001);
    const auto snapshot =
        conveyor::NetworkFsm_Process(&fsm, conveyor::NET_LINK_UP, 5002);
    EXPECT_TRUE(snapshot.state == conveyor::NET_CONNECTED);
    EXPECT_EQ(snapshot.retry_count, 0);
}

TEST(http_protocol_contract) {
    conveyor::HealthSnapshot health = {};
    strncpy(health.firmware_version, "0.9.0",
            sizeof(health.firmware_version) - 1);
    strncpy(health.sha256, "abc", sizeof(health.sha256) - 1);
    health.uptime_seconds = 732;

    char body[512];
    conveyor::BuildPingBody(body, sizeof(body));
    EXPECT_STR_EQ(body, "{\"status\":\"ok\"}");

    conveyor::BuildHealthBody(&health, body, sizeof(body));
    EXPECT_STR_EQ(body,
                  "{\"firmware_version\":\"0.9.0\",\"sha256\":\"abc\","
                  "\"uptime_seconds\":732,\"last_package_ref\":null,"
                  "\"last_error_code\":null,\"last_error_timestamp\":null}");

    conveyor::BuildConfigOkBody(body, sizeof(body));
    EXPECT_STR_EQ(body, "{\"status\":\"ok\",\"restart_required\":true}");
    conveyor::BuildMissingFieldBody("api_url", body, sizeof(body));
    EXPECT_STR_EQ(body, "{\"error\":\"missing_field\",\"field\":\"api_url\"}");
    conveyor::BuildNotFoundBody(body, sizeof(body));
    EXPECT_STR_EQ(body, "{\"error\":\"not_found\"}");
}

int main() {
    return bootstrap_test::RunAll();
}
