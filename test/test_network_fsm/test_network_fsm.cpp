#include <unity.h>

#include "NetworkFsm.h"

void setUp(void) {}
void tearDown(void) {}

static void test_three_retries_then_failed(void) {
    conveyor::NetworkFsm fsm = {};
    conveyor::NetworkFsm_Reset(&fsm, 0);
    TEST_ASSERT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_CONNECT_REQUEST,
                                                  0)
                         .state == conveyor::NET_CONNECTING);
    TEST_ASSERT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                                  4999)
                         .state == conveyor::NET_CONNECTING);
    TEST_ASSERT_TRUE(conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                                  5000)
                         .state == conveyor::NET_TIMEOUT);

    auto snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                                  5001);
    TEST_ASSERT_TRUE(snapshot.state == conveyor::NET_RETRYING);
    TEST_ASSERT_EQUAL_UINT8(1, snapshot.retry_count);

    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5002);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 10002);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             10003);
    TEST_ASSERT_TRUE(snapshot.state == conveyor::NET_RETRYING);
    TEST_ASSERT_EQUAL_UINT8(2, snapshot.retry_count);

    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 10004);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 15004);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK,
                                             15005);
    TEST_ASSERT_TRUE(snapshot.state == conveyor::NET_FAILED);
    TEST_ASSERT_EQUAL_UINT8(3, snapshot.retry_count);

    TEST_ASSERT_TRUE(conveyor::NetworkFsm_Process(&fsm,
                                                   conveyor::NET_CONNECT_REQUEST,
                                                   16000)
                         .state == conveyor::NET_FAILED);
    snapshot = conveyor::NetworkFsm_Process(&fsm, conveyor::NET_RESET, 16001);
    TEST_ASSERT_TRUE(snapshot.state == conveyor::NET_DISCONNECTED);
    TEST_ASSERT_EQUAL_UINT8(0, snapshot.retry_count);
}

static void test_link_up_clears_retries(void) {
    conveyor::NetworkFsm fsm = {};
    conveyor::NetworkFsm_Reset(&fsm, 0);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_CONNECT_REQUEST, 0);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5000);
    conveyor::NetworkFsm_Process(&fsm, conveyor::NET_TIMER_TICK, 5001);
    const auto snapshot =
        conveyor::NetworkFsm_Process(&fsm, conveyor::NET_LINK_UP, 5002);
    TEST_ASSERT_TRUE(snapshot.state == conveyor::NET_CONNECTED);
    TEST_ASSERT_EQUAL_UINT8(0, snapshot.retry_count);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_three_retries_then_failed);
    RUN_TEST(test_link_up_clears_retries);
    return UNITY_END();
}
