/*
this code is uploaded in the second arduino
*/
#include <NewPing.h>

#define TRIGGER_PIN  2
#define ECHO_PIN     4
#define TRANSFER_PIN 10
#define MAX_DISTANCE 50


NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
void setup() {
  pinMode(TRANSFER_PIN,OUTPUT);
}

void loop() {
  unsigned int distance = sonar.ping_cm();
  if(distance > 0)digitalWrite(TRANSFER_PIN, HIGH);
  digitalWrite(TRANSFER_PIN, LOW);
}
