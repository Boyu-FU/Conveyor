#pragma once

#include <stddef.h>
#include <stdint.h>

namespace conveyor_bootstrap {

// 通过 PN532 读取标签 UID；无标签时返回 false。
bool ReadNfcUid(uint8_t* uid, uint8_t* uid_length, uint32_t timeout_ms);

// 十六进制冒号串写入调用方缓冲区，例如 04:A3:B2:C1。
void FormatUidHex(const uint8_t* uid,
                  uint8_t uid_length,
                  char* out,
                  size_t out_capacity);

// NDEF text record 文本写入调用方缓冲区；无硬件构建可用编译宏注入假文本。
bool ReadNfcTagText(char* out, size_t out_capacity);

}  // namespace conveyor_bootstrap
