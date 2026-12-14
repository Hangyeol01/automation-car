#ifndef IR_SENSORS_H
#define IR_SENSORS_H

#include <Wire.h>

void setupMPU();
void recordAccelRegisters(long &accelX, long &accelY, long &accelZ);
void processAccelData(float &gForceX, float &gForceY, float &gForceZ);
void recordGyroRegisters(long &gyroX, long &gyroY, long &gyroZ);
void processGyroData(float &rotX, float &rotY, float &rotZ);
void printData();

#endif //ULTRASONIC_H