#pragma once

#if defined(ARDUINO)

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>

#include "NetworkFsm.h"
#include "config.h"

namespace conveyor_bootstrap {

struct SwitchEvent {
    uint8_t switch_index = 0;
    bool pressed = false;
};

struct NfcResultEvent {
    char ref[conveyor_config::kProductRefCapacity] = {0};
};

struct NetEventMessage {
    conveyor::NetEvent event = conveyor::NET_TIMER_TICK;
    uint32_t tick = 0;
};

struct LogEntry {
    char message[128] = {0};
};

enum MotorCommandType {
    MOTOR_STOP,
    MOTOR_RUN_FORWARD,
    MOTOR_SET_SPEED,
};

struct MotorCommand {
    MotorCommandType type = MOTOR_STOP;
    uint8_t speed_percent = 50;
};

extern QueueHandle_t xQueueSwitch;
extern QueueHandle_t xQueueNfcResult;
extern QueueHandle_t xQueueNetEvent;
extern QueueHandle_t xQueueMotorCommand;
extern QueueHandle_t xQueueLog;
extern SemaphoreHandle_t xSerialMutex;

void CreateBootstrapTasks();

void LedTask(void* parameter);
void InputTask(void* parameter);
void NfcReaderTask(void* parameter);
void LoggerTask(void* parameter);
void NetworkFsmTask(void* parameter);
void MotorTask(void* parameter);
void WmsHttpClientTask(void* parameter);
void ConfigHttpTask(void* parameter);

// 统一日志入口：所有任务通过队列发送，避免多任务同时写 Serial。
void Log_Enqueue(const char* message);

}  // namespace conveyor_bootstrap

#endif  // defined(ARDUINO)
