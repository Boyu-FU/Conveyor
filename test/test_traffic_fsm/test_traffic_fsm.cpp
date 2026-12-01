#include <unity.h>

#include "TrafficFSM.h"

using namespace conveyor_bootstrap;

void setUp(void) {}
void tearDown(void) {}

static void test_normal_cycle(void) {
    using conveyor_bootstrap::TrafficState;
    using conveyor_bootstrap::process_event;

    TrafficState state = TRAFFIC_RED;
    state = process_event(state, TRAFFIC_TIMER_TICK);
    TEST_ASSERT_TRUE(state == TRAFFIC_GREEN);
    state = process_event(state, TRAFFIC_TIMER_TICK);
    TEST_ASSERT_TRUE(state == TRAFFIC_YELLOW);
    state = process_event(state, TRAFFIC_TIMER_TICK);
    TEST_ASSERT_TRUE(state == TRAFFIC_RED);
}

static void test_fault_and_reset(void) {
    using conveyor_bootstrap::process_event;

    TEST_ASSERT_TRUE(process_event(TRAFFIC_GREEN, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    TEST_ASSERT_TRUE(process_event(TRAFFIC_YELLOW, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    TEST_ASSERT_TRUE(process_event(TRAFFIC_ERROR, TRAFFIC_FAULT) == TRAFFIC_ERROR);
    TEST_ASSERT_TRUE(process_event(TRAFFIC_ERROR, TRAFFIC_RESET) == TRAFFIC_RED);
    TEST_ASSERT_TRUE(process_event(TRAFFIC_RED, TRAFFIC_RESET) == TRAFFIC_RED);
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    UNITY_BEGIN();
    RUN_TEST(test_normal_cycle);
    RUN_TEST(test_fault_and_reset);
    return UNITY_END();
}
