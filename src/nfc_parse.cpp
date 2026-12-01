#include "nfc_parse.h"

namespace conveyor_bootstrap {
namespace {

bool IsAllowedRefChar(unsigned char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
}

bool IsTrailingDelimiter(unsigned char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == ',' || ch == ';';
}

// NDEF text record 的首字节高位置位时，低 4 位表示语言码长度。
// 跳过状态码和语言码后再解析文本，兼容直接传入 UTF-8 文本的情况。
bool GetTextPayload(const uint8_t* payload,
                    size_t length,
                    const uint8_t** text,
                    size_t* text_length) {
    if (payload == nullptr || length == 0) {
        return false;
    }

    if ((payload[0] & 0x80u) != 0) {
        const size_t language_length = static_cast<size_t>(payload[0] & 0x0Fu);
        if (language_length + 1 >= length) {
            *text = payload;
            *text_length = length;
            return true;
        }
        *text = payload + 1 + language_length;
        *text_length = length - (1 + language_length);
        return true;
    }

    *text = payload;
    *text_length = length;
    return true;
}

size_t FindMarker(const char* text, size_t length) {
    // 固定窗口扫描，避免构造 std::string 产生动态内存分配。
    for (size_t i = 0; i + 4 <= length; ++i) {
        if (text[i] == 'R' && text[i + 1] == 'E' && text[i + 2] == 'F' &&
            text[i + 3] == ':') {
            return i;
        }
    }
    return length;
}

}  // namespace

ParseStatus ParseProductRef(const uint8_t* payload,
                            size_t length,
                            char* out_ref,
                            size_t out_capacity) {
    if (out_ref == nullptr || out_capacity < 2) {
        return PARSE_INVALID_FORMAT;
    }
    out_ref[0] = '\0';

    const uint8_t* text_bytes = nullptr;
    size_t text_length = 0;
    if (!GetTextPayload(payload, length, &text_bytes, &text_length) ||
        text_length == 0) {
        return PARSE_NO_NDEF;
    }

    const char* record = reinterpret_cast<const char*>(text_bytes);
    const size_t marker = FindMarker(record, text_length);
    if (marker == text_length) {
        return PARSE_NO_REF;
    }

    size_t cursor = marker + 4;
    // 官方格式是 REF: XXXX；这里兼容 0 或 1 个空格，但拒绝 2 个及以上空格。
    if (cursor < text_length && record[cursor] == ' ') {
        ++cursor;
    }
    if (cursor < text_length && record[cursor] == ' ') {
        return PARSE_INVALID_FORMAT;
    }

    const size_t value_start = cursor;
    while (cursor < text_length &&
           IsAllowedRefChar(static_cast<unsigned char>(record[cursor]))) {
        ++cursor;
    }

    const size_t value_length = cursor - value_start;
    if (value_length == 0) {
        return PARSE_INVALID_FORMAT;
    }
    // 尾部只允许空白/逗号/分号；出现第二个字段（如 REF: A B）必须报错。
    for (size_t i = cursor; i < text_length; ++i) {
        if (!IsTrailingDelimiter(static_cast<unsigned char>(record[i]))) {
            return PARSE_INVALID_FORMAT;
        }
    }
    if (value_length >= out_capacity) {
        return PARSE_TOO_LONG;
    }

    for (size_t i = 0; i < value_length; ++i) {
        out_ref[i] = record[value_start + i];
    }
    out_ref[value_length] = '\0';
    return PARSE_OK;
}

const char* ToString(ParseStatus status) {
    switch (status) {
        case PARSE_OK:
            return "ok";
        case PARSE_NO_NDEF:
            return "no_ndef";
        case PARSE_NO_REF:
            return "no_ref";
        case PARSE_INVALID_FORMAT:
            return "invalid_format";
        case PARSE_TOO_LONG:
            return "too_long";
        default:
            return "unknown";
    }
}

}  // namespace conveyor_bootstrap
