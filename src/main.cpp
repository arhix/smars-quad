#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include "robot.h"

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
Robot robot(&pwm);

void setup()
{
  Serial.begin(9600);
  pwm.begin();
  pwm.setPWMFreq(FREQUENCY);
  yield();
  delay(1000);

  // Initialize legs with their servo pins and invert flags
  // FL_LEG (Front-Left): pins 0, 1, not inverted
  robot.addLeg(FL_LEG, 0, 1, true);
  
  // FR_LEG (Front-Right): pins 2, 3, inverted
  robot.addLeg(FR_LEG, 2, 3, false);

  // BL_LEG (Back-Left): pins 4, 5, inverted
  robot.addLeg(BL_LEG, 4, 5, false);
  
  // BR_LEG (Back-Right): pins 6, 7, not inverted
  robot.addLeg(BR_LEG, 6, 7, true);

  robot.setLegPosition(FL_LEG, 90, 90, false);
  robot.setLegPosition(FR_LEG, 90, 90);
  robot.setLegPosition(BL_LEG, 90, 90);
  robot.setLegPosition(BR_LEG, 90, 90);

  // robot.initializeServos();
  Serial.println("Quadruped robot initialized!");
  delay(2000);
}

void loop()
{
  // move FL_LEG hip from 0 to 180 and back
  for (int angle = 0; angle <= 180; angle += 5) {
    robot.setLegPosition(FL_LEG, angle, 90, false);
    delay(100);
  }
  for (int angle = 180; angle >= 0; angle -= 5) {
    robot.setLegPosition(FL_LEG, angle, 90, false);
    delay(100);
  }

  // Serial.println("Walking forward...");
  // robot.walkForward(2, 200);
  // delay(1000);

  // Serial.println("Walking backward...");
  // robot.walkBackward(2, 200);
  // delay(1000);

  // Serial.println("Turning left...");
  // robot.turnLeft(1, 200);
  // delay(1000);

  // Serial.println("Turning right...");
  // robot.turnRight(1, 200);
  // delay(1000);

  // Return to rest
  // robot.restPosition();
  // delay(3000);
// }
  // delay(3000);
}