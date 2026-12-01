#include "tasks.h"

namespace conveyor_bootstrap {
namespace {

struct DebouncedInput {
    int pin = -1;
    uint8_t index = 0;
    bool last_raw = false;
    bool stable = false;
    TickType_t last_change_tick = 0;
};

bool ReadAndDebounce(DebouncedInput& input, TickType_t now) {
    const bool raw = digitalRead(input.pin) == HIGH;
    if (raw != input.last_raw) {
        input.last_raw = raw;
        input.last_change_tick = now;
    }

    const TickType_t debounce_ticks =
        pdMS_TO_TICKS(conveyor_config::kDebounceMs);
    if ((now - input.last_change_tick) < debounce_ticks) {
        return false;
    }
    if (raw == input.stable) {
        return false;
    }
    input.stable = raw;
    return true;
}

}  // namespace

void InputTask(void* /*parameter*/) {
    DebouncedInput inputs[2];
    inputs[0].pin = conveyor_config::kSwitch1Pin;
    inputs[0].index = 0;
    inputs[1].pin = conveyor_config::kSwitch2Pin;
    inputs[1].index = 1;

    for (auto& input : inputs) {
        pinMode(input.pin, INPUT_PULLUP);
        input.last_raw = digitalRead(input.pin) == HIGH;
        input.stable = input.last_raw;
    }

    for (;;) {
        const TickType_t now = xTaskGetTickCount();
        for (auto& input : inputs) {
            if (!ReadAndDebounce(input, now)) {
                continue;
            }
            SwitchEvent event;
            event.switch_index = input.index;
            // 输入使用上拉：低电平表示被按下。
            event.pressed = !input.stable;
            xQueueSend(xQueueSwitch, &event, 0);
        }
        // 非阻塞轮询，任务主动让出 CPU。
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

}  // namespace conveyor_bootstrap
