#include "robot.h"

Robot::Robot(Adafruit_PWMServoDriver* pwmDriver) : _pwm(pwmDriver) {
    // Initialize all leg pointers to null
    for (int i = 0; i < 4; i++) {
        _legs[i] = nullptr;
    }
}

void Robot::init(bool load_calibration){
    if(load_calibration){
        loadCalibration();
    }

    // Set reverse movement
    for (int i=0; i<4; i++) reverse[i] = false;

    // Init an oscillator for each servo
    for(int i=0; i<4; i++){
        oscillator[i].start();
        ledcSetup(i, 50, 16);
        ledcAttachPin(board_pins[i], i);
    }
    
    arm();
}

void Robot::arm(){
    _armed = true;
}

void Robot::disarm(){
    _armed = false;
    for (int i=0; i<8; i++){
        ledcWrite(i, 0);
        _servo_position[i] = -1.0;
    }
}

void Robot::setCalibration(int new_calibration[8]){
    for(int i=0; i<8; i++) calibration[i] = new_calibration[i];
}

int* Robot::loadCalibration(){
    if (NVS.begin()){
        for (int i = 0; i < 8; i++){
            calibration[i] = NVS.getInt("servo" + String(i), 0);
        }
        return calibration;
    }
    else{
        return nullptr;
    }
}

void Robot::saveCalibration(int new_calibration[8]){
    if (NVS.begin()){
        for (int i = 0; i < 8; i++){
            NVS.setInt("servo" + String(i), calibration[i]);
        }
    }
}

void Robot::addLeg(uint8_t legIndex, uint8_t hipPin, uint8_t kneePin, bool hipInverted) {
    if (legIndex < 4) {
        if (_legs[legIndex] != nullptr) {
            delete _legs[legIndex];
        }
        _legs[legIndex] = new Leg(hipPin, kneePin, hipInverted);
    }
}

Leg* Robot::getLeg(uint8_t legIndex) {
    if (legIndex < 4) {
        return _legs[legIndex];
    }
    return nullptr;
}

void Robot::setLegPosition(uint8_t legIndex, int hipAngle, int kneeAngle, bool smooth) {
    if (legIndex < 4 && _legs[legIndex] != nullptr) {
        _legs[legIndex]->setPosition(hipAngle, kneeAngle, _pwm, smooth);
    }
}

void Robot::initializeServos() {
    restPosition();
    Serial.println("Servos initialized to rest position");
}

void Robot::restPosition() {
    for (int i = 0; i < 4; i++) {
        if (_legs[i] != nullptr) {
            _legs[i]->setPosition(REST_HIP_ANGLE, REST_KNEE_ANGLE, _pwm, true);
        }
    }
}

void Robot::standUp() {
    for (int i = 0; i < 4; i++) {
        if (_legs[i] != nullptr) {
            _legs[i]->moveKnee(130, _pwm, true);
        }
    }
    delay(500);
}

void Robot::layDown() {
    for (int i = 0; i < 4; i++) {
        if (_legs[i] != nullptr) {
            _legs[i]->moveKnee(45, _pwm, true);
        }
    }
    delay(500);
}

#endif // ROBOT_H