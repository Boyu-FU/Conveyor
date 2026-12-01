#pragma once

// Bootstrap 交通灯 FSM：普通 enum + 纯 C 风格转换函数。
namespace conveyor_bootstrap {

enum TrafficState {
    TRAFFIC_RED,
    TRAFFIC_GREEN,
    TRAFFIC_YELLOW,
    TRAFFIC_ERROR,
};

enum TrafficEvent {
    TRAFFIC_TIMER_TICK,
    TRAFFIC_FAULT,
    TRAFFIC_RESET,
};

TrafficState process_event(TrafficState current, TrafficEvent event);
const char* ToString(TrafficState state);
const char* ToString(TrafficEvent event);

}  // namespace conveyor_bootstrap
