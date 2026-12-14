#include "ir_sensors.h"
#include "motor_servo.h"

void follow_line(bool &stop_the_car, bool& obstacle) {
  // If both outer sensors detect BLACK line, move forward
  if (digitalRead(ir_left) == HIGH && digitalRead(ir_mid) == LOW && digitalRead(ir_right) == HIGH) {
    Serial.println("Car is moving forward");
    move_forward();
  }
  // If left sensor detects BLACK, right sensor detects WHITE, turn right
  else if (digitalRead(ir_left) == HIGH && digitalRead(ir_mid) == HIGH && digitalRead(ir_right) == LOW) {
    Serial.println("Car is turning right");
    //move_forward();
    if(!obstacle) turn_right();
    else turn_left();
    obstacle = false;
  }
  // If left sensor detects WHITE, right sensor detects BLACK, turn left
  else if (digitalRead(ir_left) == LOW && digitalRead(ir_mid) == HIGH && digitalRead(ir_right) == HIGH) {
    Serial.println("Car is turning left");
    //move_forward();
    turn_left();
  }
  // If both outer sensors detect WHITE, car stops
  else if (digitalRead(ir_left) == LOW && digitalRead(ir_mid) == LOW && digitalRead(ir_right) == LOW) {
    Serial.println("Reach the end of the race track");
    stop();
    stop_the_car = true;
  }
}  // else move_forward();
   // else if (digitalRead(ir_left)==LOW && digitalRead(ir_mid)==HIGH && digitalRead(ir_right)==LOW) {
   //   stop();
   // }
   // else if (digitalRead(ir_left)==HIGH && digitalRead(ir_mid)==LOW && digitalRead(ir_right)==LOW) {
   //   stop();
   // }
   // else if (digitalRead(ir_left)==LOW && digitalRead(ir_mid)==LOW && digitalRead(ir_right)==HIGH) {
   //   stop();
   // }