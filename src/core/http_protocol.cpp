#include "core/http_protocol.h"

#include <stdio.h>

namespace conveyor {
namespace {

void JsonString(const char* value, char* out, size_t capacity) {
    if (out == nullptr || capacity == 0) {
        return;
    }
    size_t cursor = 0;
    out[cursor++] = '"';
    if (value != nullptr) {
        for (size_t i = 0; value[i] != '\0' && cursor + 2 < capacity; ++i) {
            char ch = value[i];
            if (ch == '"' || ch == '\\') {
                out[cursor++] = '\\';
            }
            out[cursor++] = ch;
        }
    }
    out[cursor++] = '"';
    out[cursor < capacity ? cursor : capacity - 1] = '\0';
}

void JsonStringOrNull(const char* value, char* out, size_t capacity) {
    if (value == nullptr || value[0] == '\0') {
        snprintf(out, capacity, "null");
    } else {
        JsonString(value, out, capacity);
    }
}

}  // namespace

void BuildPingBody(char* out, size_t capacity) {
    snprintf(out, capacity, "{\"status\":\"ok\"}");
}

void BuildHealthBody(const HealthSnapshot* snapshot, char* out, size_t capacity) {
    if (snapshot == nullptr) {
        snprintf(out, capacity, "{}");
        return;
    }
    char firmware[80];
    char sha[160];
    char package[64];
    char error[80];
    char timestamp[80];
    JsonString(snapshot->firmware_version, firmware, sizeof(firmware));
    JsonString(snapshot->sha256, sha, sizeof(sha));
    JsonStringOrNull(snapshot->last_package_ref, package, sizeof(package));
    JsonStringOrNull(snapshot->last_error_code, error, sizeof(error));
    JsonStringOrNull(snapshot->last_error_timestamp, timestamp,
                     sizeof(timestamp));

    snprintf(out, capacity,
             "{\"firmware_version\":%s,\"sha256\":%s,"
             "\"uptime_seconds\":%u,\"last_package_ref\":%s,"
             "\"last_error_code\":%s,\"last_error_timestamp\":%s}",
             firmware, sha, static_cast<unsigned>(snapshot->uptime_seconds),
             package, error, timestamp);
}

void BuildConfigOkBody(char* out, size_t capacity) {
    snprintf(out, capacity, "{\"status\":\"ok\",\"restart_required\":true}");
}

void BuildMissingFieldBody(const char* field, char* out, size_t capacity) {
    char escaped[96];
    JsonString(field, escaped, sizeof(escaped));
    snprintf(out, capacity, "{\"error\":\"missing_field\",\"field\":%s}",
             escaped);
}

void BuildNotFoundBody(char* out, size_t capacity) {
    snprintf(out, capacity, "{\"error\":\"not_found\"}");
}

}  // namespace conveyor
