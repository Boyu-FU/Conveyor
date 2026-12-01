#include "tasks.h"

#include <stdio.h>

namespace conveyor_bootstrap {

QueueHandle_t xQueueSwitch = nullptr;
QueueHandle_t xQueueNfcResult = nullptr;
QueueHandle_t xQueueNetEvent = nullptr;
QueueHandle_t xQueueMotorCommand = nullptr;
QueueHandle_t xQueueLog = nullptr;
SemaphoreHandle_t xSerialMutex = nullptr;

void Log_Enqueue(const char* message) {
    if (xQueueLog == nullptr || message == nullptr) {
        return;
    }
    LogEntry entry;
    snprintf(entry.message, sizeof(entry.message), "%s", message);
    // 队列满时丢弃日志但不能阻塞控制任务；这里不做静默吞错，使用 0 tick 立即返回。
    xQueueSend(xQueueLog, &entry, 0);
}

void CreateBootstrapTasks() {
    xQueueSwitch = xQueueCreate(conveyor_config::kInputQueueLength,
                                sizeof(SwitchEvent));
    xQueueNfcResult = xQueueCreate(conveyor_config::kNfcQueueLength,
                                   sizeof(NfcResultEvent));
    xQueueNetEvent = xQueueCreate(conveyor_config::kInputQueueLength,
                                  sizeof(NetEventMessage));
    xQueueMotorCommand = xQueueCreate(conveyor_config::kMotorCommandQueueLength,
                                      sizeof(MotorCommand));
    xQueueLog = xQueueCreate(conveyor_config::kLogQueueLength, sizeof(LogEntry));
    xSerialMutex = xSemaphoreCreateMutex();

    if (xQueueSwitch == nullptr || xQueueNfcResult == nullptr ||
        xQueueNetEvent == nullptr || xQueueMotorCommand == nullptr ||
        xQueueLog == nullptr || xSerialMutex == nullptr) {
        return;
    }

    // 两个 LED 独立任务：周期分别为 200 ms / 500 ms。
    xTaskCreate(LedTask, "led1", 2048, reinterpret_cast<void*>(0), 2, nullptr);
    xTaskCreate(LedTask, "led2", 2048, reinterpret_cast<void*>(1), 2, nullptr);
    xTaskCreate(InputTask, "input", conveyor_config::kInputTaskStack, nullptr, 3,
                nullptr);
    xTaskCreate(NfcReaderTask, "nfc", conveyor_config::kNfcTaskStack, nullptr, 3,
                nullptr);
    xTaskCreate(LoggerTask, "logger", conveyor_config::kLoggerTaskStack, nullptr,
                1, nullptr);
    xTaskCreate(NetworkFsmTask, "netfsm", 4096, nullptr, 2, nullptr);
    xTaskCreate(MotorTask, "motor", conveyor_config::kMotorTaskStack, nullptr, 3,
                nullptr);
    xTaskCreate(WmsHttpClientTask, "wmshttp", conveyor_config::kWmsTaskStack,
                nullptr, 2, nullptr);
    xTaskCreate(ConfigHttpTask, "cfghttp", conveyor_config::kConfigHttpTaskStack,
                nullptr, 2, nullptr);
}

}  // namespace conveyor_bootstrap
