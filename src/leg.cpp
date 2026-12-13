#include "leg.h"

// ============ Leg Class Implementation ============

Leg::Leg(uint8_t hipPin, uint8_t kneePin, bool hipInverted)
    : hipPin(hipPin), kneePin(kneePin), hipInverted(hipInverted),
      currentHipAngle(REST_HIP_ANGLE), currentKneeAngle(REST_KNEE_ANGLE) {}

int Leg::pulseWidth(int angle) {
    int pulse_wide, analog_value;
    angle = hipInverted ? (180 - angle) : angle;
    pulse_wide = map(angle, 0, 180, MIN_PULSE_WIDTH, MAX_PULSE_WIDTH);
    analog_value = int(float(pulse_wide) / 1000000 * FREQUENCY * 4096);
    return analog_value;
}

void Leg::moveHip(int angle, Adafruit_PWMServoDriver* pwm, bool smooth) {
    if (smooth) {
        int startAngle = currentHipAngle;
        int steps = 10;
        int delayMs = 50;
        
        for (int i = 1; i <= steps; i++) {
            int currentAngle = startAngle + (angle - startAngle) * i / steps;
            pwm->setPWM(hipPin, 0, pulseWidth(currentAngle));
            delay(delayMs);
        }
    } else {
        pwm->setPWM(hipPin, 0, pulseWidth(angle));
    }
    currentHipAngle = angle;
}

void Leg::moveKnee(int angle, Adafruit_PWMServoDriver* pwm, bool smooth) {
    if (smooth) {
        int startAngle = currentKneeAngle;
        int steps = 10;
        int delayMs = 50;
        
        for (int i = 1; i <= steps; i++) {
            int currentAngle = startAngle + (angle - startAngle) * i / steps;
            pwm->setPWM(kneePin, 0, pulseWidth(currentAngle));
            delay(delayMs);
        }
    } else {
        pwm->setPWM(kneePin, 0, pulseWidth(angle));
    }
    currentKneeAngle = angle;
}

void Leg::setPosition(int hipAngle, int kneeAngle, Adafruit_PWMServoDriver* pwm, bool smooth) {
    moveHip(hipAngle, pwm, smooth);
    moveKnee(kneeAngle, pwm, smooth);
}

void Leg::lift(Adafruit_PWMServoDriver* pwm) {
    moveKnee(LIFT_KNEE_ANGLE, pwm, false);
}

void Leg::rest(Adafruit_PWMServoDriver* pwm) {
    setPosition(REST_HIP_ANGLE, REST_KNEE_ANGLE, pwm, false);
}


