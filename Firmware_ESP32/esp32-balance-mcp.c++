/**************************************DoNhatThanh-Max******************************************************************/
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <MD_MAX72xx.h>
#include <WiFi.h>
#include <WebSocketMCP.h>
#include <ArduinoJson.h>
#include "FastAccelStepper.h"

#include "config.h"
#include "robot_eyes.h"
#include "imu_mpu6050.h"
#include "motor_control.h"
#include "xiaozhi_mcp.h"

// Định nghĩa 1 lần biến cấu hình & PID
float targetAngle = 0.1f;
float Kp = 350.0f;
float Kd = 10.0f;
float Ki = 3000.0f;
float leanMaxDeg = 1.8f;
float turnSpeedHz = 2000.0f;

// Định nghĩa 1 lần đối tượng phần cứng & mạng
MD_MAX72XX mx(HARDWARE_TYPE, LED_DIN_PIN, LED_CLK_PIN, LED_CS_PIN, MAX_DEVICES);
WebSocketMCP mcpClient;

FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper *stepperLeft = NULL;
FastAccelStepper *stepperRight = NULL;

double gyroY_offset = 0.0;
float robotAngle = -1.0f;
float gyroRate = 0.0f;

float integralError = 0.0f;
float pidOutputFiltered = 0.0f;

volatile bool isFallen = true;

volatile int8_t driveFwd = 0;
volatile int8_t driveTurn = 0;
volatile uint32_t lastDriveMs = 0;
volatile uint32_t driveDurationMs = DEFAULT_MOVE_MS;
volatile uint32_t happyUntilMs = 0;

float leanOffset = 0.0f;
float turnHz = 0.0f;

uint32_t lastLoopTime = 0;

void setup() {
    mx.begin();
    mx.control(MD_MAX72XX::INTENSITY, 4);
    mx.clear();

    engine.init();

    stepperLeft = engine.stepperConnectToPin(STEP_PIN_1);
    stepperRight = engine.stepperConnectToPin(STEP_PIN_2);

    if (stepperLeft == NULL || stepperRight == NULL) {
        while (1) {
            delay(100);
        }
    }

    stepperLeft->setDirectionPin(DIR_PIN_1, true);
    stepperRight->setDirectionPin(DIR_PIN_2, false);

    stepperLeft->setAcceleration(MAX_ACCEL);
    stepperRight->setAcceleration(MAX_ACCEL);

    setupMPU6050();

    xTaskCreatePinnedToCore(mcpTask, "MCP_Task", 8192, NULL, 1, NULL, 0);

    lastLoopTime = micros();
}

void loop() {
    uint32_t now = micros();

    if (now - lastLoopTime < LOOP_INTERVAL_US) {
        return;
    }

    float dt = (now - lastLoopTime) * 1e-6f;
    lastLoopTime = now;

    if (!readMPU6050(dt)) {
        return;
    }

    if (fabs(robotAngle - targetAngle) > FALL_ANGLE_LIMIT) {
        isFallen = true;

        integralError = 0.0f;
        pidOutputFiltered = 0.0f;
        driveFwd = 0;
        driveTurn = 0;
        leanOffset = 0.0f;
        turnHz = 0.0f;

        stepperLeft->forceStopAndNewPosition(0);
        stepperRight->forceStopAndNewPosition(0);

        return;
    }

    if (isFallen && fabs(robotAngle - targetAngle) < 3.0f) {
        isFallen = false;

        integralError = 0.0f;
        pidOutputFiltered = 0.0f;
        driveFwd = 0;
        driveTurn = 0;
        leanOffset = 0.0f;
        turnHz = 0.0f;

        stepperLeft->setCurrentPosition(0);
        stepperRight->setCurrentPosition(0);
    }

    if (isFallen) {
        return;
    }

    if (millis() - lastDriveMs > driveDurationMs) {
        driveFwd = 0;
        driveTurn = 0;
    }

    leanOffset = approach(leanOffset,
                          DRIVE_SIGN * driveFwd * leanMaxDeg,
                          LEAN_RAMP_DEG_PER_S * dt);
    turnHz = approach(turnHz,
                      TURN_SIGN * driveTurn * turnSpeedHz,
                      TURN_RAMP_HZ_PER_S * dt);

    float effectiveTarget = targetAngle + leanOffset;
    float angleError = robotAngle - effectiveTarget;

    integralError += angleError * dt;
    integralError = constrain(integralError, -3.0f, 3.0f);

    float rawPidOutput = (Kp * angleError)
                       + (Ki * integralError)
                       + (Kd * gyroRate);

    pidOutputFiltered =
        0.7f * pidOutputFiltered
        + 0.3f * rawPidOutput;

    float leftHz  = pidOutputFiltered + turnHz;
    float rightHz = pidOutputFiltered - turnHz;
    setMotorSpeeds(leftHz, rightHz);
}