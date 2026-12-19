/**************************************DoNhatThanh-Max******************************************************************/
#pragma once

#include <Arduino.h>
#include <Wire.h>
#include "config.h"

inline void writeMPURegister(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

inline void setupMPU6050() {
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(400000);

    writeMPURegister(0x6B, 0x00);
    delay(50);
    writeMPURegister(0x1A, 0x04);
    writeMPURegister(0x1B, 0x08);
    writeMPURegister(0x1C, 0x00);

    long sumGyroY = 0;
    int validSamples = 0;

    for (int i = 0; i < 500; i++) {
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x45);
        Wire.endTransmission(false);
        Wire.requestFrom((uint16_t)MPU_ADDR, (uint8_t)2, true);

        if (Wire.available() >= 2) {
            int16_t rawGyY = (Wire.read() << 8) | Wire.read();
            sumGyroY += rawGyY;
            validSamples++;
        }
        delay(2);
    }

    if (validSamples > 0) {
        gyroY_offset = (double)sumGyroY / validSamples;
    }

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom((uint16_t)MPU_ADDR, (uint8_t)6, true);

    if (Wire.available() >= 6) {
        int16_t ax = (Wire.read() << 8) | Wire.read();
        Wire.read(); Wire.read();
        int16_t az = (Wire.read() << 8) | Wire.read();
        robotAngle = atan2((double)ax, (double)az) * 180.0 / PI;
    }
}

inline bool readMPU6050(float dt) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    if (Wire.endTransmission(false) != 0) return false;

    Wire.requestFrom((uint16_t)MPU_ADDR, (uint8_t)14, true);
    if (Wire.available() < 14) return false;

    int16_t rawAccX = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read();
    int16_t rawAccZ = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read(); Wire.read(); Wire.read();
    int16_t rawGyroY = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read();

    float accelAngle = atan2((double)rawAccX, (double)rawAccZ) * 180.0 / PI;
    gyroRate = -((double)rawGyroY - gyroY_offset) / 65.5f;
    robotAngle = 0.996f * (robotAngle + gyroRate * dt) + 0.004f * accelAngle;

    return true;
}