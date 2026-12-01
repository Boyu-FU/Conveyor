#include <iostream>
#include <string>

#include "TrafficFSM.h"

using namespace conveyor_bootstrap;

namespace {

conveyor_bootstrap::TrafficEvent ParseEvent(const std::string& line) {
    using conveyor_bootstrap::TrafficEvent;
    if (line == "FAULT") {
        return TRAFFIC_FAULT;
    }
    if (line == "RESET") {
        return TRAFFIC_RESET;
    }
    return TRAFFIC_TIMER_TICK;
}

}  // namespace

// Bootstrap 要求的主机端测试驱动：
// echo -e "TIMER_TICK\nTIMER_TICK\nFAULT\nRESET" | ./traffic_fsm
int main() {
    using conveyor_bootstrap::TrafficState;
    using conveyor_bootstrap::process_event;

    TrafficState state = TRAFFIC_RED;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            continue;
        }
        const auto event = ParseEvent(line);
        const TrafficState next = process_event(state, event);
        std::cout << "[FSM] " << conveyor_bootstrap::ToString(state) << " -> "
                  << conveyor_bootstrap::ToString(next) << " on "
                  << conveyor_bootstrap::ToString(event) << std::endl;
        state = next;
    }
    return 0;
}
