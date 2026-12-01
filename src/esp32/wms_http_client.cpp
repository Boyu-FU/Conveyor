#include "wms_http_client.h"

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClient.h>

#include <string.h>

namespace conveyor_bootstrap {

WmsHttpResult GetProducts(const char* api_url,
                          const char* api_token,
                          uint32_t timeout_ms) {
    WmsHttpResult result;
    result.status_code = 0;
    result.timeout = false;
    result.body[0] = '\0';

    if (api_url == nullptr || api_token == nullptr || api_url[0] == '\0' ||
        api_token[0] == '\0') {
        result.timeout = true;
        return result;
    }

    WiFiClient client;
    HTTPClient http;
    http.setTimeout(timeout_ms);
    http.begin(client, api_url);
    http.addHeader("DOLAPIKEY", api_token);
    http.addHeader("Content-Type", "application/json");

    // 等待响应由 HTTPClient 的 timeout 控制；不使用 delay() 轮询。
    result.status_code = http.GET();
    result.timeout = result.status_code < 0;
    const String payload = http.getString();
    strncpy(result.body, payload.c_str(), sizeof(result.body) - 1);
    result.body[sizeof(result.body) - 1] = '\0';
    http.end();
    return result;
}

}  // namespace conveyor_bootstrap
