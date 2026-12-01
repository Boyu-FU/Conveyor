#include <unity.h>

#include <stdint.h>

#include <string>
#include <vector>

#include "config.h"
#include "nfc_parse.h"

void setUp(void) {}
void tearDown(void) {}

namespace {

struct ParseOutcome {
    conveyor_bootstrap::ParseStatus status;
    std::string ref;
};

ParseOutcome ParseText(const std::string& text) {
    char ref[conveyor_config::kProductRefCapacity] = {0};
    const auto status = conveyor_bootstrap::ParseProductRef(
        reinterpret_cast<const uint8_t*>(text.data()), text.size(), ref,
        sizeof(ref));
    ParseOutcome outcome;
    outcome.status = status;
    outcome.ref = ref;
    return outcome;
}

}  // namespace

static void test_success_with_and_without_space(void) {
    auto outcome = ParseText("REF: P042");
    TEST_ASSERT_TRUE(outcome.status == conveyor_bootstrap::PARSE_OK);
    TEST_ASSERT_EQUAL_STRING("P042", outcome.ref.c_str());

    outcome = ParseText("REF:P042");
    TEST_ASSERT_TRUE(outcome.status == conveyor_bootstrap::PARSE_OK);
    TEST_ASSERT_EQUAL_STRING("P042", outcome.ref.c_str());
}

static void test_ndef_text_record_with_language_code(void) {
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
    TEST_ASSERT_TRUE(status == conveyor_bootstrap::PARSE_OK);
    TEST_ASSERT_EQUAL_STRING("EAU", ref);
}

static void test_error_cases(void) {
    TEST_ASSERT_TRUE(ParseText("").status ==
                     conveyor_bootstrap::PARSE_NO_NDEF);
    TEST_ASSERT_TRUE(ParseText("PRODUCT P042").status ==
                     conveyor_bootstrap::PARSE_NO_REF);
    TEST_ASSERT_TRUE(ParseText("ref: P042").status ==
                     conveyor_bootstrap::PARSE_NO_REF);
    TEST_ASSERT_TRUE(ParseText("REF:").status ==
                     conveyor_bootstrap::PARSE_INVALID_FORMAT);
    TEST_ASSERT_TRUE(ParseText("REF:  P042").status ==
                     conveyor_bootstrap::PARSE_INVALID_FORMAT);
    TEST_ASSERT_TRUE(ParseText("REF: A B").status ==
                     conveyor_bootstrap::PARSE_INVALID_FORMAT);
    TEST_ASSERT_TRUE(ParseText("REF: ABCDEFGHIJKLMNOP").status ==
                     conveyor_bootstrap::PARSE_TOO_LONG);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_success_with_and_without_space);
    RUN_TEST(test_ndef_text_record_with_language_code);
    RUN_TEST(test_error_cases);
    return UNITY_END();
}
