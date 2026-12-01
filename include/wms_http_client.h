#pragma once

#include <stddef.h>
#include <stdint.h>

namespace conveyor_bootstrap {

struct WmsHttpResult {
    int status_code;
    bool timeout;
    char body[512];
};

// 桌面端和 MCU 端共用 DOLAPIKEY + application/json 请求头约定。
WmsHttpResult GetProducts(const char* api_url,
                          const char* api_token,
                          uint32_t timeout_ms);

}  // namespace conveyor_bootstrap
