#include "motor_servo.h"

void move_forward() {
  myServo.write(ORIGIN_POS);
  //ESC.write(val);
  //analogWrite(LPWM_Output, map(val, 0, 100, 0, 255));
  //analogWrite(RPWM_Output, 0);
  delay(10);
  //if (val < MAX_SPEED && stopped == false) val++;
}

void move_forward(int& current_speed, int set_speed) {
  //myServo.write(ORIGIN_POS);
  static unsigned long previousMillis = 0;
  const unsigned long interval = 100;      // Interval between speed increments in milliseconds
  unsigned long currentMillis = millis();  // Get the current time
  analogWrite(LPWM_Output, map(current_speed, 0, 100, 0, 255));
  analogWrite(RPWM_Output, 0);
  // Check if the interval has passed
  if (currentMillis - previousMillis >= interval) {
    if (current_speed < set_speed) {
      current_speed++;
    } else if (current_speed > set_speed) {
      current_speed--;
    }
    // Update the previous time value
    previousMillis = currentMillis;
  }
}

void turn_right() {
  myServo.write(RIGHT_POS);  // Car turns right (if <90 degrees)
  //ESC.write(val+1);
  // analogWrite(LPWM_Output, map(val + 1, 0, 100, 0, 255));
  // analogWrite(RPWM_Output, 0);
  delay(10);
}

void turn_left() {
  myServo.write(LEFT_POS);  // Car turns right (if <90 degrees)
  //ESC.write(val+1);
  // analogWrite(LPWM_Output, map(val + 1, 0, 100, 0, 255));
  // analogWrite(RPWM_Output, 0);
  delay(10);
}

void stop() {
  analogWrite(RPWM_Output, 0);
  analogWrite(LPWM_Output, 0);
  //stop_the_car = true;
}

void obstacleTurnRight() {
  myServo.write(5);
  //ESC.write(71);
  //analogWrite(LPWM_Output, map(val + 5, 0, 100, 0, 255));
  //analogWrite(RPWM_Output, 0);
  delay(2200);
  myServo.write(90);
  //move_forward();
  //follow_line();
}

void obstacleTurnLeft() {
  myServo.write(160);
  //ESC.write(71);
  //analogWrite(LPWM_Output, map(val + 5, 0, 100, 0, 255));
  //analogWrite(RPWM_Output, 0);
  delay(850);
  // static unsigned long previousMillis = 0;
  // const unsigned long interval = 1300;  // Interval between speed increments in milliseconds

  // unsigned long currentMillis = millis();  // Get the current time
  
  // Serial.println("Car's turning left");
  // if (currentMillis - previousMillis >= interval) {
    
  // }

  //delay(800);
  //myServo.write(90);
}