#include "Pot.h"
#include <Arduino.h>

Pot::Pot(int pin){
  _pin = pin;
}

void Pot::begin(){
  pinMode(_pin, INPUT);
}

int Pot::update(){


  return analogRead(_pin);
}