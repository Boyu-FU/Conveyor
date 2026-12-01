#pragma once

#include <stddef.h>
#include <stdint.h>

namespace conveyor_bootstrap {

enum ParseStatus {
    PARSE_OK,
    PARSE_NO_NDEF,
    PARSE_NO_REF,
    PARSE_INVALID_FORMAT,
    PARSE_TOO_LONG,
};

// 从 NDEF text record payload 中提取 REF:XXXX / REF: XXXX。
// out_ref 至少需 16 字节；成功时写入以 '\0' 结尾的产品引用。
ParseStatus ParseProductRef(const uint8_t* payload,
                            size_t length,
                            char* out_ref,
                            size_t out_capacity);

const char* ToString(ParseStatus status);

}  // namespace conveyor_bootstrap
