#pragma once

#include <stdint.h>

namespace conveyor {

enum NetState {
    NET_DISCONNECTED,
    NET_CONNECTING,
    NET_CONNECTED,
    NET_TIMEOUT,
    NET_RETRYING,
    NET_FAILED,
};

enum NetEvent {
    NET_CONNECT_REQUEST,
    NET_LINK_UP,
    NET_LINK_DOWN,
    NET_TIMER_TICK,
    NET_RESET,
};

enum { NET_MAX_RETRIES = 3 };
constexpr uint32_t kNetConnectTimeoutTicks = 5000;

// 状态机上下文是普通 struct；所有转换通过函数显式传入。
struct NetworkFsm {
    NetState state;
    uint8_t retry_count;
    uint32_t connect_started_tick;
};

struct NetworkFsmSnapshot {
    NetState state;
    uint8_t retry_count;
    uint32_t connect_started_tick;
};

void NetworkFsm_Reset(NetworkFsm* fsm, uint32_t now_tick);
NetworkFsmSnapshot NetworkFsm_Process(NetworkFsm* fsm,
                                      NetEvent event,
                                      uint32_t now_tick);
NetworkFsmSnapshot NetworkFsm_Snapshot(const NetworkFsm* fsm);

const char* ToString(NetState state);
const char* ToString(NetEvent event);

}  // namespace conveyor
