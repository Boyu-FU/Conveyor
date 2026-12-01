#include "tasks.h"

#include <stdio.h>

#include "config_store.h"
#include "wms_http_client.h"

namespace conveyor_bootstrap {

void WmsHttpClientTask(void* /*parameter*/) {
    const TickType_t retry_ticks = pdMS_TO_TICKS(10000);
    for (;;) {
        conveyor::FirmwareConfig config;
        if (LoadConfig(&config)) {
            const WmsHttpResult result = GetProducts(
                config.api_url, config.api_token, config.http_timeout_ms);
            char line[160];
            snprintf(line, sizeof(line), "WMS GET products -> %d, timeout=%d",
                     result.status_code, result.timeout ? 1 : 0);
            Log_Enqueue(line);
        } else {
            Log_Enqueue("WMS skip: invalid config");
        }
        // 网络等待由 HTTPClient 超时参数和事件状态机控制，不在高优先级任务里死等。
        vTaskDelay(retry_ticks);
    }
}

}  // namespace conveyor_bootstrap
