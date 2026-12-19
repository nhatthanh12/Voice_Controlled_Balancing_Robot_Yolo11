/**************************************DoNhatThanh-Max******************************************************************/
#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketMCP.h>
#include <ArduinoJson.h>
#include "config.h"
#include "robot_eyes.h"

inline void registerMcpTools() {
    const char *toolSchema =
        "{\n"
        "  \"type\": \"object\",\n"
        "  \"properties\": {\n"
        "    \"state\": {\n"
        "      \"type\": \"string\",\n"
        "      \"enum\": [\"forward\", \"backward\", \"turn_left\", \"turn_right\", \"stop\"],\n"
        "      \"description\": \"Hành động: forward (tiến), backward (lùi), turn_left (quay trái), turn_right (quay phải), stop (dừng lại)\"\n"
        "    },\n"
        "    \"angle_deg\": {\n"
        "      \"type\": \"integer\",\n"
        "      \"default\": 90,\n"
        "      \"description\": \"Góc quay tính bằng độ khi quay trái hoặc quay phải\"\n"
        "    },\n"
        "    \"duration_ms\": {\n"
        "      \"type\": \"integer\",\n"
        "      \"default\": 2500,\n"
        "      \"description\": \"Thời gian tiến hoặc lùi tính bằng mili-giây\"\n"
        "    }\n"
        "  },\n"
        "  \"required\": [\"state\"]\n"
        "}";

    mcpClient.registerTool(
        "robot_move_control",
        "Điều khiển xe robot 2 bánh tự cân bằng: tiến lên, lùi lại, quay trái, quay phải hoặc dừng lại.",
        toolSchema,
        [](const String& params) -> String {
            JsonDocument doc;
            if (deserializeJson(doc, params)) {
                return "{\"success\":false,\"error\":\"Invalid JSON\"}";
            }

            String state   = doc["state"] | "stop";
            int angleDeg   = constrain((int)(doc["angle_deg"] | 90), 15, 360);
            int durationMs = constrain((int)(doc["duration_ms"] | DEFAULT_MOVE_MS), 500, 8000);

            if (state == "forward") {
                driveFwd = 1;
                driveTurn = 0;
                driveDurationMs = (uint32_t)durationMs;
            } else if (state == "backward") {
                driveFwd = -1;
                driveTurn = 0;
                driveDurationMs = (uint32_t)durationMs;
            } else if (state == "turn_left") {
                driveFwd = 0;
                driveTurn = -1;
                driveDurationMs = (uint32_t)((angleDeg / 90.0f) * TURN_90_DEG_MS);
            } else if (state == "turn_right") {
                driveFwd = 0;
                driveTurn = 1;
                driveDurationMs = (uint32_t)((angleDeg / 90.0f) * TURN_90_DEG_MS);
            } else {
                driveFwd = 0;
                driveTurn = 0;
                driveDurationMs = 0;
            }

            lastDriveMs = millis();
            happyUntilMs = millis() + 600;
            return "{\"success\":true,\"state\":\"" + state + "\"}";
        }
    );
}

inline void onMcpConnectionStatus(bool connected) {
    if (connected) {
        registerMcpTools();
        happyUntilMs = millis() + 1500;
    }
}

inline void mcpTask(void *parameter) {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.begin(WIFI_SSID, WIFI_PASS);

    while (WiFi.status() != WL_CONNECTED) {
        updateRobotEyes();
        vTaskDelay(pdMS_TO_TICKS(40));
    }

    mcpClient.begin(MCP_ENDPOINT, onMcpConnectionStatus);

    uint32_t lastEyeFrameMs = 0;

    for (;;) {
        if (WiFi.status() == WL_CONNECTED) {
            mcpClient.loop();
        }

        if (millis() - lastEyeFrameMs >= 40) {
            lastEyeFrameMs = millis();
            updateRobotEyes();
        }

        vTaskDelay(pdMS_TO_TICKS(15));
    }
}