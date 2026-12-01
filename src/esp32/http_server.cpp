#include "http_server.h"

#include <Arduino.h>
#include <ArduinoJson.h>
#include <WebServer.h>

#include <stdio.h>

#include "config.h"
#include "config_store.h"

namespace {

WebServer server(conveyor_config::kHttpServerPort);
const uint32_t boot_millis = millis();

void LogRequest(const char* method, const char* path) {
    Serial.printf("HTTP %s %s\n", method, path);
}

void SendJson(int status_code, const JsonDocument& document) {
    String body;
    serializeJson(document, body);
    server.send(status_code, "application/json", body);
}

void HandlePing() {
    LogRequest("GET", "/ping");
    StaticJsonDocument<128> document;
    document["status"] = "ok";
    SendJson(200, document);
}

void HandleHealth() {
    LogRequest("GET", "/health");
    StaticJsonDocument<256> document;
    document["firmware_version"] = conveyor_config::kFirmwareVersion;
    document["sha256"] = "pending_build_sha256";
    document["uptime_seconds"] = (millis() - boot_millis) / 1000;
    document["last_error"] = nullptr;
    SendJson(200, document);
}

void HandleConfig() {
    LogRequest("POST", "/config");

    StaticJsonDocument<conveyor_config::kHttpMaxRequestBody> document;
    const DeserializationError error =
        deserializeJson(document, server.arg("plain"));
    const char* api_url =
        error ? nullptr : document["api_url"].as<const char*>();
    const char* api_token =
        error ? nullptr : document["api_token"].as<const char*>();

    if (api_url == nullptr || api_token == nullptr) {
        StaticJsonDocument<128> response;
        response["error"] = "missing_field";
        response["field"] = api_url == nullptr ? "api_url" : "api_token";
        SendJson(400, response);
        return;
    }

    const bool saved = SaveApiConfig(api_url, api_token);
    StaticJsonDocument<128> response;
    if (saved) {
        response["status"] = "ok";
        response["restart_required"] = true;
        SendJson(200, response);
    } else {
        response["error"] = "save_failed";
        SendJson(500, response);
    }
}

void HandleNotFound() {
    char path[64];
    snprintf(path, sizeof(path), "%s", server.uri().c_str());
    LogRequest(server.method() == HTTP_POST ? "POST" : "GET", path);
    StaticJsonDocument<128> document;
    document["error"] = "not_found";
    SendJson(404, document);
}

}  // namespace

void StartBootstrapHttpServer() {
    server.on("/ping", HTTP_GET, HandlePing);
    server.on("/health", HTTP_GET, HandleHealth);
    server.on("/config", HTTP_POST, HandleConfig);
    server.onNotFound(HandleNotFound);
    server.begin();

    for (;;) {
        server.handleClient();
        // 让出 CPU，避免 HTTP 任务饿死其他 FreeRTOS 任务。
        vTaskDelay(1);
    }
}
