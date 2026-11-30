#include <Arduino.h>

#include "sensors.h"

namespace {
    constexpr int PIR_PIN = 0;
    volatile bool motionDetected = false;

    void IRAM_ATTR onMotion() {
        motionDetected = true;
    }
}


void initSensors() {
    pinMode(PIR_PIN, INPUT);

    attachInterrupt(
        digitalPinToInterrupt(PIR_PIN),
        onMotion,
        RISING
    );
}

bool consumeMotion() {
    noInterrupts();

    bool detected = motionDetected;
    motionDetected = false;

    interrupts();

    return detected;
}

bool isMotionActive() {
    return digitalRead(PIR_PIN) == HIGH;
}
