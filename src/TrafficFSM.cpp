#include "TrafficFSM.h"

namespace conveyor_bootstrap {

TrafficState process_event(TrafficState current, TrafficEvent event) {
    // FAULT 是全局事件：任何状态都必须进入 ERROR。
    if (event == TRAFFIC_FAULT) {
        return TRAFFIC_ERROR;
    }

    // RESET 只允许把 ERROR 恢复到 RED。
    if (event == TRAFFIC_RESET) {
        return current == TRAFFIC_ERROR ? TRAFFIC_RED : current;
    }

    // 正常计时循环：RED -> GREEN -> YELLOW -> RED。
    switch (current) {
        case TRAFFIC_RED:
            return TRAFFIC_GREEN;
        case TRAFFIC_GREEN:
            return TRAFFIC_YELLOW;
        case TRAFFIC_YELLOW:
            return TRAFFIC_RED;
        case TRAFFIC_ERROR:
        default:
            return TRAFFIC_ERROR;
    }
}

const char* ToString(TrafficState state) {
    switch (state) {
        case TRAFFIC_RED:
            return "RED";
        case TRAFFIC_GREEN:
            return "GREEN";
        case TRAFFIC_YELLOW:
            return "YELLOW";
        case TRAFFIC_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN_STATE";
    }
}

const char* ToString(TrafficEvent event) {
    switch (event) {
        case TRAFFIC_TIMER_TICK:
            return "TIMER_TICK";
        case TRAFFIC_FAULT:
            return "FAULT";
        case TRAFFIC_RESET:
            return "RESET";
        default:
            return "UNKNOWN_EVENT";
    }
}

}  // namespace conveyor_bootstrap
