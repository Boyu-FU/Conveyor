#pragma once

#include <stddef.h>
#include <stdint.h>

namespace conveyor {

// 固定大小配置结构：不在核心校验逻辑中使用动态容器。
struct FirmwareConfig {
    char wifi_ssid[64];
    char wifi_pass[64];
    char api_url[128];
    char api_token[64];
    uint8_t belt_speed_percent;
    uint32_t http_timeout_ms;
    uint32_t exit_timeout_ms;
    uint32_t nfc_poll_ms;
};

struct ValidationResult {
    bool valid;
    uint8_t error_count;
    char errors[8][64];
};

// 纯函数：主机端可完整测试；ESP32 端从 NVS 读取后再调用。
ValidationResult ValidateConfig(const FirmwareConfig* config);

// 日志中只显示长度，不泄露内容。
void MaskSecret(const char* secret, char* out, size_t out_capacity);

}  // namespace conveyor
