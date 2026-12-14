#include "ultrasonic.h"
#include "motor_servo.h"
#include "ir_sensors.h"
void avoid_obstacle() {
  obstacleTurnLeft();
  obstacleTurnRight();
}

void obstacle_check(bool &obstacle) {
  unsigned int distance = sonar.ping_cm(); // Read the distance
  // Serial.print("Distance is: ");
  
  Serial.println(distance);
  
  if (distance > 18) { // distance==0 means no obstacles detected
    //Serial.println(distance);
        //delay(10);
    //obstacle = true;
    avoid_obstacle();
    obstacle = true;
  }
  delay(10);
}