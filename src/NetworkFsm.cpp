#include "NetworkFsm.h"

namespace conveyor {
namespace {

void HandleTimeout(NetworkFsm* fsm, uint32_t now_tick) {
    if (fsm->state == NET_CONNECTING &&
        (now_tick - fsm->connect_started_tick) >= kNetConnectTimeoutTicks) {
        fsm->state = NET_TIMEOUT;
        return;
    }
    if (fsm->state != NET_TIMEOUT) {
        return;
    }

    ++fsm->retry_count;
    if (fsm->retry_count >= NET_MAX_RETRIES) {
        fsm->state = NET_FAILED;
    } else {
        fsm->state = NET_RETRYING;
    }
}

}  // namespace

void NetworkFsm_Reset(NetworkFsm* fsm, uint32_t now_tick) {
    if (fsm == nullptr) {
        return;
    }
    fsm->state = NET_DISCONNECTED;
    fsm->retry_count = 0;
    fsm->connect_started_tick = now_tick;
}

NetworkFsmSnapshot NetworkFsm_Process(NetworkFsm* fsm,
                                      NetEvent event,
                                      uint32_t now_tick) {
    if (fsm != nullptr) {
        switch (event) {
            case NET_CONNECT_REQUEST:
                if (fsm->state != NET_FAILED) {
                    fsm->state = NET_CONNECTING;
                    fsm->connect_started_tick = now_tick;
                }
                break;
            case NET_LINK_UP:
                fsm->state = NET_CONNECTED;
                fsm->retry_count = 0;
                break;
            case NET_LINK_DOWN:
                fsm->state = NET_DISCONNECTED;
                break;
            case NET_TIMER_TICK:
                if (fsm->state == NET_RETRYING) {
                    fsm->state = NET_CONNECTING;
                    fsm->connect_started_tick = now_tick;
                } else {
                    HandleTimeout(fsm, now_tick);
                }
                break;
            case NET_RESET:
                if (fsm->state == NET_FAILED) {
                    fsm->state = NET_DISCONNECTED;
                    fsm->retry_count = 0;
                }
                break;
            default:
                break;
        }
    }
    return NetworkFsm_Snapshot(fsm);
}

NetworkFsmSnapshot NetworkFsm_Snapshot(const NetworkFsm* fsm) {
    NetworkFsmSnapshot snapshot;
    snapshot.state = fsm == nullptr ? NET_FAILED : fsm->state;
    snapshot.retry_count = fsm == nullptr ? 0 : fsm->retry_count;
    snapshot.connect_started_tick =
        fsm == nullptr ? 0 : fsm->connect_started_tick;
    return snapshot;
}

const char* ToString(NetState state) {
    switch (state) {
        case NET_DISCONNECTED:
            return "DISCONNECTED";
        case NET_CONNECTING:
            return "CONNECTING";
        case NET_CONNECTED:
            return "CONNECTED";
        case NET_TIMEOUT:
            return "TIMEOUT";
        case NET_RETRYING:
            return "RETRYING";
        case NET_FAILED:
            return "FAILED";
        default:
            return "UNKNOWN_NET_STATE";
    }
}

const char* ToString(NetEvent event) {
    switch (event) {
        case NET_CONNECT_REQUEST:
            return "CONNECT_REQUEST";
        case NET_LINK_UP:
            return "LINK_UP";
        case NET_LINK_DOWN:
            return "LINK_DOWN";
        case NET_TIMER_TICK:
            return "TIMER_TICK";
        case NET_RESET:
            return "RESET";
        default:
            return "UNKNOWN_NET_EVENT";
    }
}

}  // namespace conveyor
