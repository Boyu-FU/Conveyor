#include "tasks.h"

namespace conveyor_bootstrap {

void LedTask(void* parameter) {
    const uintptr_t led_index = reinterpret_cast<uintptr_t>(parameter);
    const int pin = led_index == 0 ? conveyor_config::kLed1Pin
                                   : conveyor_config::kLed2Pin;
    const TickType_t period_ticks = pdMS_TO_TICKS(
        led_index == 0 ? conveyor_config::kLed1PeriodMs
                       : conveyor_config::kLed2PeriodMs);

    pinMode(pin, OUTPUT);
    bool enabled = true;
    bool led_on = false;

    for (;;) {
        SwitchEvent event;
        while (xQueueReceive(xQueueSwitch, &event, 0) == pdTRUE) {
            // 两个 LED 任务都收到同一份开关事件，但只响应属于自己的索引。
            if (event.switch_index == led_index && event.pressed) {
                enabled = !enabled;
            }
        }

        if (enabled) {
            led_on = !led_on;
            digitalWrite(pin, led_on ? HIGH : LOW);
        } else {
            digitalWrite(pin, LOW);
            led_on = false;
        }
        // 每个 LED 有独立周期，互不使用 delay() 互相阻塞。
        vTaskDelay(period_ticks);
    }
}

}  // namespace conveyor_bootstrap
