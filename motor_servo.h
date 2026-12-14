#ifndef MOTOR_SERVO_H
#define MOTOR_SERVO_H

#include <Servo.h>
//#define ESC_pin 
#define RPWM_Output 5
#define LPWM_Output 6
#define steering_pin A0
#define MAX_SPEED 15
#define ORIGIN_POS 90
#define RIGHT_POS 60
#define LEFT_POS 120
extern int val=10;
extern bool stopped = false;

Servo ESC;     // create servo object to control the ESC
Servo myServo; // for steering

void move_forward(int &current_speed, int set_speed);
void move_forward();
void turn_right();
void turn_left();
void stop();
void obstacleTurnLeft();
void obstacleTurnRight();

#endif //MOTOR_SERVO_H