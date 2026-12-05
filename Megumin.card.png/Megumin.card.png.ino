#include <Servo.h>
#include "Pot.h"
// the range for pots is 263-1023

//INPUTS

Pot trapPot(A0);
Servo trapServo;

Pot shoulderPot(A1);
Servo shoulderServo;

//OUTPUTS
int trapServoPos;
int shoulderServoPos;

  void
  setup() {
  Serial.begin(9600);

  trapServo.attach(2);  // attach servo to pin 9
  shoulderServo.attach(3);


  trapPot.begin();
  shoulderPot.begin();
}

void loop() {
  //Read pots

  servoJoint(trapPot, trapServo);
  servoJoint(shoulderPot,shoulderServo);

  Serial.println(shoulderPot.update());



}

void servoJoint(Pot pot, Servo servo) {  // Main operator of the sdervo
  servo.write(map(pot.update(), 0, 1023, 0, 180));
}