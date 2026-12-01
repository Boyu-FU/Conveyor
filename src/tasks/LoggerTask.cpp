#include "tasks.h"

namespace conveyor_bootstrap {

void LoggerTask(void* /*parameter*/) {
    LogEntry entry;
    for (;;) {
        if (xQueueReceive(xQueueLog, &entry, portMAX_DELAY) == pdTRUE) {
            // 串口是共享资源，用 mutex 保护，避免多任务输出交错。
            if (xSemaphoreTake(xSerialMutex, portMAX_DELAY) == pdTRUE) {
                Serial.println(entry.message);
                xSemaphoreGive(xSerialMutex);
            }
        }
    }
}

}  // namespace conveyor_bootstrap
