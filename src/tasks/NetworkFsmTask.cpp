#include "tasks.h"

#include <stdio.h>

namespace conveyor_bootstrap {

void NetworkFsmTask(void* /*parameter*/) {
    conveyor::NetworkFsm fsm;
    const uint32_t start_tick = static_cast<uint32_t>(xTaskGetTickCount());
    conveyor::NetworkFsm_Reset(&fsm, start_tick);

    NetEventMessage connect;
    connect.event = conveyor::NET_CONNECT_REQUEST;
    connect.tick = start_tick;
    xQueueSend(xQueueNetEvent, &connect, 0);

    for (;;) {
        NetEventMessage message;
        conveyor::NetworkFsmSnapshot snapshot;
        if (xQueueReceive(xQueueNetEvent, &message, pdMS_TO_TICKS(10)) ==
            pdTRUE) {
            snapshot = conveyor::NetworkFsm_Process(&fsm, message.event,
                                                     message.tick);
        } else {
            // 没有外部事件时也用 tick 驱动超时判断，不使用 delay()。
            snapshot = conveyor::NetworkFsm_Process(
                &fsm, conveyor::NET_TIMER_TICK,
                static_cast<uint32_t>(xTaskGetTickCount()));
        }

        char line[160];
        snprintf(line, sizeof(line), "[NET-FSM] %s(%u/3) (tick: %u)",
                 conveyor::ToString(snapshot.state),
                 static_cast<unsigned>(snapshot.retry_count),
                 static_cast<unsigned>(snapshot.connect_started_tick));
        Log_Enqueue(line);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

}  // namespace conveyor_bootstrap
