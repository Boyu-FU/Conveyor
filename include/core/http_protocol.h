#pragma once

#include <stddef.h>
#include <stdint.h>

namespace conveyor {

// 固定大小快照；调用方提供输出缓冲区，核心逻辑不分配内存。
struct HealthSnapshot {
    char firmware_version[32];
    char sha256[65];
    uint32_t uptime_seconds;
    char last_package_ref[16];
    char last_error_code[32];
    char last_error_timestamp[32];
};

void BuildPingBody(char* out, size_t capacity);
void BuildHealthBody(const HealthSnapshot* snapshot, char* out, size_t capacity);
void BuildConfigOkBody(char* out, size_t capacity);
void BuildMissingFieldBody(const char* field, char* out, size_t capacity);
void BuildNotFoundBody(char* out, size_t capacity);

}  // namespace conveyor
