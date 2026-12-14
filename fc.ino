/*
this code is inside the first arduino
sketch 7 june is the code for the other one
*/
#include "motor_servo.h"
#include "ultrasonic.h"
#include "ir_sensors.h"
#include "gyro_acce.h"
#include <Wire.h>

void setup() {
  pinMode(ir_left, INPUT);
  pinMode(ir_right, INPUT);
  pinMode(ir_mid, INPUT);
  pinMode(RPWM_Output, OUTPUT);
  pinMode(LPWM_Output, OUTPUT);
  pinMode(2,INPUT);
  myServo.attach(steering_pin);
  Wire.begin();
  setupMPU();
  Serial.begin(9600);
}

void loop() {
    float gForceX, gForceY, gForceZ;
    float rotX, rotY, rotZ;
    static float past_gForceZ = 0;
    static int speed = 0, previousMillis = 0;
    int normal_speed = 17, ramp_speed = 45, interval = 2000, currentMillis = millis();
    processAccelData(gForceX, gForceY, gForceZ);
    processGyroData(rotX, rotY, rotZ);
    static bool stop_the_car = false, start = false, obstacle = false, servoUsed = false;
    if (!stop_the_car) {
    if (start){
      move_forward(speed,ramp_speed);
      if (gForceZ > 0.1 && gForceZ < 0.2 && past_gForceZ > 0.1 && past_gForceZ < 0.2 && rotY < -10){
        start = false;
        speed = 0;
      }
    }
    else if(gForceZ > 0.25 && past_gForceZ > 0.25 && rotY > 20){
      start = true;
    }
    else move_forward(speed,normal_speed);
    past_gForceZ = gForceZ;
    if(digitalRead(2) == HIGH && currentMillis - previousMillis > interval){
      previousMillis = millis();
      obstacle = true;
      avoid_obstacle();
    }
    else follow_line(stop_the_car, obstacle);
  }
}