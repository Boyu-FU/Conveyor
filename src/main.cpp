#include <Arduino.h>

#include "config.h"
#include "config_store.h"
#include "tasks.h"

void setup() {
    Serial.begin(115200);
    pinMode(conveyor_config::kOnboardLedPin, OUTPUT);

    conveyor::FirmwareConfig config;
    if (!LoadConfig(&config)) {
        // 配置缺失或非法：2 Hz 闪烁（250 ms 翻转一次），不进入正常任务。
        for (;;) {
            digitalWrite(conveyor_config::kOnboardLedPin,
                         !digitalRead(conveyor_config::kOnboardLedPin));
            vTaskDelay(pdMS_TO_TICKS(250));
        }
    }

    conveyor_bootstrap::CreateBootstrapTasks();
    // 所有业务都在 FreeRTOS 任务中；删除 Arduino loop 任务，避免两套调度逻辑并存。
    vTaskDelete(nullptr);
}

void loop() {
    // setup() 已删除当前任务，正常情况下不会执行到这里。
}
