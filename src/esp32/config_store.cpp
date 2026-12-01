#include "config_store.h"

#include <Arduino.h>
#include <Preferences.h>

#include <string.h>

namespace {

constexpr const char* kNamespace = "conveyor";
constexpr const char* kKeyWifiSsid = "wifi_ssid";
constexpr const char* kKeyWifiPass = "wifi_pass";
constexpr const char* kKeyApiUrl = "api_url";
constexpr const char* kKeyApiToken = "api_token";

void CopyToString(const String& source, char* destination, size_t capacity) {
    strncpy(destination, source.c_str(), capacity - 1);
    destination[capacity - 1] = '\0';
}

}  // namespace

bool LoadConfig(conveyor::FirmwareConfig* config) {
    if (config == nullptr) {
        return false;
    }

    Preferences preferences;
    preferences.begin(kNamespace, true);

    CopyToString(preferences.getString(kKeyWifiSsid, ""), config->wifi_ssid,
                 sizeof(config->wifi_ssid));
    CopyToString(preferences.getString(kKeyWifiPass, ""), config->wifi_pass,
                 sizeof(config->wifi_pass));
    CopyToString(preferences.getString(kKeyApiUrl, ""), config->api_url,
                 sizeof(config->api_url));
    CopyToString(preferences.getString(kKeyApiToken, ""), config->api_token,
                 sizeof(config->api_token));
    preferences.end();

    char masked[32];
    conveyor::MaskSecret(config->wifi_pass, masked, sizeof(masked));
    Serial.printf("CONFIG wifi_ssid=%s\n", config->wifi_ssid);
    Serial.printf("CONFIG wifi_pass=%s\n", masked);
    Serial.printf("CONFIG api_url=%s\n", config->api_url);

    return conveyor::ValidateConfig(config).valid;
}

bool SaveApiConfig(const char* api_url, const char* api_token) {
    if (api_url == nullptr || api_token == nullptr || api_url[0] == '\0' ||
        api_token[0] == '\0') {
        return false;
    }
    Preferences preferences;
    preferences.begin(kNamespace, false);
    preferences.putString(kKeyApiUrl, api_url);
    preferences.putString(kKeyApiToken, api_token);
    preferences.end();
    return true;
}
