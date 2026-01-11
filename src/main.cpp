//----------------------------------------------------------------
//-- Otto DIY invests time and resources providing open source code and hardware,
//-- please support by purchasing kits from https://www.ottodiy.com/
//-- Make sure to have installed all libraries: https://github.com/OttoDIY/OttoDIYLib
//-----------------------------------------------------------------
#include <Arduino.h>
#include <Wire.h>
#include <SoftwareSerial.h>
#include <Preferences.h>
#include <Otto.h> //-- Otto Library
Otto OttoBot;     // This is Otto!

#define LeftLeg 25
#define RightLeg 27
#define LeftFoot 26
#define RightFoot 14
#define Buzzer 13

void setup()
{
  Serial.begin(115200);

  OttoBot.init(LeftLeg, RightLeg, LeftFoot, RightFoot, true, Buzzer); // Set the servo pins and Buzzer pin
  OttoBot.home();  
  
  Serial.println("OTTO: SELECT ACTION");
  Serial.println("PRESS w: move forward");
  Serial.println("PRESS a: move left");
  Serial.println("PRESS s: move right");
  Serial.println("PRESS z: move backward");
  Serial.println();  
  Serial.println("PRESS h to return servos to home position");
}

void loop()
{
  int charRead = 0;

  if ((Serial.available()) > (0))
  {
    charRead = Serial.read();
  }

  switch (charRead)
  {
  case 'w':
    OttoBot.walk(1, 1000, 1);
    break;
  case 's':
    OttoBot.turn(1, 1000, -1);
    break;
  case 'a':
    OttoBot.turn(1, 1000, 1);
    break;
  case 'z':
    OttoBot.walk(1, 1000, -1);
    break;
  case 'h':
    OttoBot.home();
    break;
  default:
    break;;
  }

}
