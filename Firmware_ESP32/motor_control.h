/**************************************DoNhatThanh-Max******************************************************************/
#pragma once

#include <Arduino.h>
#include <math.h>
#include "config.h"

inline void setOneMotor(FastAccelStepper *stepper, float speedHz) {
    speedHz = constrain(speedHz, -MAX_SPEED_HZ, MAX_SPEED_HZ);
    if (INVERT_MOTORS) speedHz = -speedHz;

    uint32_t absSpeed = (uint32_t)fabs(speedHz);
    if (absSpeed < 15) {
        stepper->stopMove();
        return;
    }

    stepper->setSpeedInHz(absSpeed);
    if (speedHz > 0) stepper->runForward();
    else             stepper->runBackward();
}

inline void setMotorSpeeds(float leftHz, float rightHz) {
    setOneMotor(stepperLeft, leftHz);
    setOneMotor(stepperRight, rightHz);
}

inline float approach(float current, float target, float maxStep) {
    float diff = target - current;
    if (diff > maxStep) return current + maxStep;
    if (diff < -maxStep) return current - maxStep;
    return target;
}