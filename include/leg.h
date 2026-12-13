#ifndef LEG_H
#define LEG_H

#include <Adafruit_PWMServoDriver.h>
#include "config.h"

class Leg {
public:
    Leg(uint8_t hipPin, uint8_t kneePin, bool hipInverted = false);
    
    void setPosition(int hipAngle, int kneeAngle, Adafruit_PWMServoDriver* pwm, bool smooth = false);
    void moveHip(int angle, Adafruit_PWMServoDriver* pwm, bool smooth = false);
    void moveKnee(int angle, Adafruit_PWMServoDriver* pwm, bool smooth = false);
    void lift(Adafruit_PWMServoDriver* pwm);
    void rest(Adafruit_PWMServoDriver* pwm);
    
    // Get actual angle considering invert flag
    int getForwardAngle() const;
    int getBackwardAngle() const;
    
    uint8_t hipPin;
    uint8_t kneePin;
    bool hipInverted;
    int currentHipAngle;
    int currentKneeAngle;
    
private:
    int pulseWidth(int angle);
};

#endif // LEG_H