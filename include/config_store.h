#pragma once

#include "core/config_validation.h"

// ESP32 NVS/Preferences 适配层。主机测试只测 ValidateConfig，不调用这些函数。
bool LoadConfig(conveyor::FirmwareConfig* config);
bool SaveApiConfig(const char* api_url, const char* api_token);
