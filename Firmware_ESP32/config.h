/**************************************DoNhatThanh-Max******************************************************************/

#pragma once

#include <Arduino.h>
#include <MD_MAX72xx.h>
#include <WebSocketMCP.h>
#include "FastAccelStepper.h"

// Giá trị mặc định (sẽ bị ghi đè nếu có file secrets.h cùng thư mục)
static const char *WIFI_SSID    = "YOUR_WIFI_SSID";
static const char *WIFI_PASS    = "YOUR_WIFI_PASSWORD";
static const char *MCP_ENDPOINT = "wss://api.xiaozhi.me/mcp/?token=YOUR_MCP_TOKEN";

#if defined(__has_include)
  #if __has_include("secrets.h")
    #include "secrets.h"
  #endif
#endif

// Chân điều khiển
#define DIR_PIN_1   15
#define STEP_PIN_1  2
#define DIR_PIN_2   0
#define STEP_PIN_2  4

#define SDA_PIN     21
#define SCL_PIN     22
#define MPU_ADDR    0x68

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES   2
#define LED_DIN_PIN   23
#define LED_CLK_PIN   18
#define LED_CS_PIN    17

static const bool INVERT_MOTORS = false;
static const bool SWAP_EYES = false;

static const float MAX_SPEED_HZ = 12000.0f;
static const uint32_t MAX_ACCEL = 65000;
static const float FALL_ANGLE_LIMIT = 30.0f;

static const float DRIVE_SIGN = 1.0f;
static const float TURN_SIGN = 1.0f;

static const float LEAN_RAMP_DEG_PER_S = 4.0f;
static const float TURN_RAMP_HZ_PER_S = 2000.0f;
static const uint32_t DEFAULT_MOVE_MS = 2500;
static const uint32_t TURN_90_DEG_MS  = 700;
static const uint32_t LOOP_INTERVAL_US = 4000;

// Biến cấu hình & PID dùng chung (định nghĩa 1 lần trong esp32-balance-mcp.ino)
extern float targetAngle;
extern float Kp;
extern float Kd;
extern float Ki;
extern float leanMaxDeg;
extern float turnSpeedHz;

// Đối tượng phần cứng / mạng dùng chung
extern MD_MAX72XX mx;
extern WebSocketMCP mcpClient;
extern FastAccelStepper *stepperLeft;
extern FastAccelStepper *stepperRight;

// Biến trạng thái thời gian thực
extern double gyroY_offset;
extern float robotAngle;
extern float gyroRate;

extern volatile bool isFallen;
extern volatile int8_t driveFwd;
extern volatile int8_t driveTurn;
extern volatile uint32_t lastDriveMs;
extern volatile uint32_t driveDurationMs;
extern volatile uint32_t happyUntilMs;