#ifndef config_h
#define config_h

#define SSID        "Pancake"
#define PASSWORD    "bregantina666"
#define HOSTNAME    "spider"

// Servo pulse width constants
#define MIN_PULSE_WIDTH 650
#define MAX_PULSE_WIDTH 2350
#define DEFAULT_PULSE_WIDTH 1500
#define FREQUENCY 50

// Leg index constants
#define FL_LEG 0  // Front-Left
#define FR_LEG 1  // Front-Right
#define BL_LEG 2  // Back-Left
#define BR_LEG 3  // Back-Right

// Default/rest positions (in degrees)
#define REST_HIP_ANGLE 90
#define REST_KNEE_ANGLE 90
#define LIFT_KNEE_ANGLE 45

// Hip movement angles (will be reversed if leg is inverted)
#define FORWARD_ANGLE 50
#define BACKWARD_ANGLE 0


#endif