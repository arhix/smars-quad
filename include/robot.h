#ifndef ROBOT_H
#define ROBOT_H

#include <Adafruit_PWMServoDriver.h>
#include <ArduinoNvs.h>
#include "config.h"


class Robot {
public:
    Robot(Adafruit_PWMServoDriver* pwmDriver);

    void init(bool load_calibration = true);
    void arm();
    void disarm();

    void setCalibration(int new_calibration[8]);
    int* loadCalibration();
    void saveCalibration(int new_calibration[8]);
    
    // Leg initialization - call this to add legs
    void addLeg(uint8_t legIndex, uint8_t hipPin, uint8_t kneePin, bool hipInverted = false);
    
    // Initialize all servos to rest position
    void initializeServos();
    
    // Leg control (by index: 0=FL_LEG, 1=FR_LEG, 2=BL_LEG, 3=BR_LEG)
    void setLegPosition(uint8_t legIndex, int hipAngle, int kneeAngle, bool smooth = false);
    
    // Movement patterns
    // void walkForward(int steps = 4, int speed = 200);
    // void walkBackward(int steps = 4, int speed = 200);
    // void turnLeft(int steps = 4, int speed = 200);
    // void turnRight(int steps = 4, int speed = 200);
    void restPosition();
    void standUp();
    void layDown();
    
    // Gait patterns (internal use)
    void tripodGait(bool forward = true, int steps = 4, int speed = 200);
    void waveGait(bool forward = true, int steps = 4, int speed = 200);
    
    // Get leg by index
    Leg* getLeg(uint8_t legIndex);
    
private:
    Adafruit_PWMServoDriver* _pwm;
    Leg* _legs[4];  // 4 legs: FL_LEG, FR_LEG, BL_LEG, BR_LEG
};

#endif // ROBOT_H