#ifndef ULTRASONIC_H
#define ULTRASONIC_H

// Ultrasonic sensor
#include <NewPing.h> // Download NewPing library for a better distance reading function

#define TRIGGER_PIN  2
#define ECHO_PIN     4
#define MAX_DISTANCE 3


NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE); // for ultrasonic
// void obstacle_check(bool &obstacle, unsigned long &obsMillis);
void obstacle_check(bool &obstacle);
void avoid_obstacle();
#endif //ULTRASONIC_H