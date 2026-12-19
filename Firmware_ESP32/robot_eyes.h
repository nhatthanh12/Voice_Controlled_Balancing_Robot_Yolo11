/**************************************DoNhatThanh-Max******************************************************************/
#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <MD_MAX72xx.h>
#include "config.h"

static const uint8_t EYE_CENTER[8]     = {0x3C, 0x7E, 0x66, 0x66, 0x7E, 0x7E, 0x7E, 0x3C};
static const uint8_t EYE_LOOK_LEFT[8]  = {0x3C, 0x7E, 0x4E, 0x4E, 0x7E, 0x7E, 0x7E, 0x3C};
static const uint8_t EYE_LOOK_RIGHT[8] = {0x3C, 0x7E, 0x72, 0x72, 0x7E, 0x7E, 0x7E, 0x3C};
static const uint8_t EYE_HALF_BLINK[8] = {0x00, 0x00, 0x3C, 0x7E, 0x7E, 0x7E, 0x3C, 0x00};
static const uint8_t EYE_CLOSED[8]     = {0x00, 0x00, 0x00, 0x00, 0x7E, 0x7E, 0x00, 0x00};
static const uint8_t EYE_FWD_L[8]      = {0x00, 0x38, 0x7E, 0x66, 0x7E, 0x7E, 0x3C, 0x00};
static const uint8_t EYE_FWD_R[8]      = {0x00, 0x1C, 0x7E, 0x66, 0x7E, 0x7E, 0x3C, 0x00};
static const uint8_t EYE_SURPRISED[8]  = {0x3C, 0x7E, 0xE7, 0xC3, 0xC3, 0xE7, 0x7E, 0x3C};
static const uint8_t EYE_HAPPY[8]      = {0x00, 0x3C, 0x7E, 0xE7, 0xC3, 0x81, 0x00, 0x00};
static const uint8_t EYE_DIZZY_1[8]    = {0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81};
static const uint8_t EYE_DIZZY_2[8]    = {0x18, 0x18, 0x18, 0xFF, 0xFF, 0x18, 0x18, 0x18};

inline void drawEyes(const uint8_t *leftEye, const uint8_t *rightEye) {
    uint8_t devL = SWAP_EYES ? 1 : 0;
    uint8_t devR = SWAP_EYES ? 0 : 1;

    mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
    for (uint8_t r = 0; r < 8; r++) {
        mx.setRow(devL, r, leftEye[r]);
        mx.setRow(devR, r, rightEye[r]);
    }
    mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

inline void updateRobotEyes() {
    uint32_t now = millis();

    if (WiFi.status() != WL_CONNECTED) {
        uint8_t scanStep = (now / 120) % 4;
        if (scanStep == 0)      drawEyes(EYE_LOOK_LEFT, EYE_LOOK_LEFT);
        else if (scanStep == 2) drawEyes(EYE_LOOK_RIGHT, EYE_LOOK_RIGHT);
        else                    drawEyes(EYE_CENTER, EYE_CENTER);
        return;
    }

    if (isFallen) {
        if ((now / 250) % 2 == 0) drawEyes(EYE_DIZZY_1, EYE_DIZZY_2);
        else                      drawEyes(EYE_DIZZY_2, EYE_DIZZY_1);
        return;
    }

    if (now < happyUntilMs) {
        drawEyes(EYE_HAPPY, EYE_HAPPY);
        return;
    }

    if (driveTurn < 0) { drawEyes(EYE_LOOK_LEFT, EYE_LOOK_LEFT); return; }
    if (driveTurn > 0) { drawEyes(EYE_LOOK_RIGHT, EYE_LOOK_RIGHT); return; }
    if (driveFwd > 0)  { drawEyes(EYE_FWD_L, EYE_FWD_R); return; }
    if (driveFwd < 0)  { drawEyes(EYE_SURPRISED, EYE_SURPRISED); return; }

    static uint32_t nextBlinkMs = 2000;
    static uint8_t  blinkPhase  = 0;
    static uint32_t blinkStepMs = 0;
    static uint32_t nextSaccadeMs = 3500;
    static int8_t   gazeDir       = 0;

    if (blinkPhase == 0 && now >= nextBlinkMs) {
        blinkPhase = 1;
        blinkStepMs = now;
    }

    if (blinkPhase > 0) {
        uint32_t elapsed = now - blinkStepMs;
        if (elapsed < 45)       { drawEyes(EYE_HALF_BLINK, EYE_HALF_BLINK); return; }
        else if (elapsed < 110) { drawEyes(EYE_CLOSED, EYE_CLOSED); return; }
        else if (elapsed < 155) { drawEyes(EYE_HALF_BLINK, EYE_HALF_BLINK); return; }
        else {
            blinkPhase = 0;
            nextBlinkMs = (random(0, 100) < 20) ? (now + 120) : (now + random(2200, 4800));
        }
    }

    if (now >= nextSaccadeMs) {
        if (gazeDir != 0) {
            gazeDir = 0;
            nextSaccadeMs = now + random(2000, 4500);
        } else {
            int r = random(0, 100);
            if (r < 35)      gazeDir = -1;
            else if (r < 70) gazeDir = 1;
            else             gazeDir = 2;
            nextSaccadeMs = now + random(600, 1400);
        }
    }

    if (gazeDir == -1)     drawEyes(EYE_LOOK_LEFT, EYE_LOOK_LEFT);
    else if (gazeDir == 1) drawEyes(EYE_LOOK_RIGHT, EYE_LOOK_RIGHT);
    else if (gazeDir == 2) drawEyes(EYE_HAPPY, EYE_HAPPY);
    else                   drawEyes(EYE_CENTER, EYE_CENTER);
}