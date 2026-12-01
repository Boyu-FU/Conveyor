#pragma once

#include <stddef.h>
#include <stdint.h>

// 全局命名常量：避免在业务逻辑中散落 magic number。
namespace conveyor_config {

constexpr const char* kFirmwareVersion = "1.0.0";

// 板级常量：当前按常见 ESP32 DevKit v1 的板载 LED GPIO2 配置；
// 换板时只改这里，不改业务逻辑。
constexpr int kOnboardLedPin = 2;
constexpr int kOnboardLedActiveLevel = 1;

// Bootstrap LED + 开关练习引脚；换板时只改这里。
constexpr int kLed1Pin = 25;
constexpr int kLed2Pin = 26;
constexpr int kSwitch1Pin = 18;
constexpr int kSwitch2Pin = 19;
constexpr uint32_t kLed1PeriodMs = 200;
constexpr uint32_t kLed2PeriodMs = 500;

// 电机驱动示例引脚。
constexpr int kMotorPinA = 27;
constexpr int kMotorPinB = 14;
constexpr int kMotorPwmPin = 12;
constexpr uint32_t kMotorPwmFrequencyHz = 1000;
constexpr uint8_t kMotorPwmResolutionBits = 8;

// HTTP 服务常量。
constexpr uint16_t kHttpServerPort = 80;
constexpr size_t kHttpMaxRequestBody = 512;

// 业务周期与超时。
constexpr uint32_t kNfcPollPeriodMs = 500;
constexpr uint32_t kDebounceMs = 50;
constexpr uint32_t kHttpTimeoutMs = 5000;
constexpr uint32_t kWifiConnectTimeoutMs = 10000;
constexpr uint32_t kExitTimeoutMs = 3000;
constexpr uint8_t kMaxWmsRetryCount = 3;

// 配置范围校验。
constexpr uint8_t kMinBeltSpeedPercent = 1;
constexpr uint8_t kMaxBeltSpeedPercent = 100;
constexpr uint32_t kMinTimeoutMs = 100;
constexpr uint32_t kMaxTimeoutMs = 60000;
constexpr uint32_t kMinNfcPollMs = 50;
constexpr uint32_t kMaxNfcPollMs = 5000;

// 队列长度全部命名化，便于主机测试和 FreeRTOS 端复用。
constexpr size_t kInputQueueLength = 16;
constexpr size_t kNfcQueueLength = 4;
constexpr size_t kWmsResultQueueLength = 4;
constexpr size_t kMotorCommandQueueLength = 8;
constexpr size_t kLogQueueLength = 32;

// 任务栈大小：起始值，最终需用 uxTaskGetStackHighWaterMark() 实测调整。
constexpr uint32_t kConveyorFsmTaskStack = 8192;
constexpr uint32_t kInputTaskStack = 4096;
constexpr uint32_t kNfcTaskStack = 4096;
constexpr uint32_t kMotorTaskStack = 4096;
constexpr uint32_t kWmsTaskStack = 8192;
constexpr uint32_t kConfigHttpTaskStack = 6144;
constexpr uint32_t kLoggerTaskStack = 4096;
constexpr uint32_t kHealthTaskStack = 4096;

// 产品引用固定 15 字符 + 1 个结尾零。
constexpr size_t kProductRefCapacity = 16;

}  // namespace conveyor_config
