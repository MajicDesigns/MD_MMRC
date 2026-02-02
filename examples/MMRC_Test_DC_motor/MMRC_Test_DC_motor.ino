/*
Test program for MD_MMRC DC Motor library subsystem
*/

#include <MD_MMRC.h>

void setup(void)
{ 
  Serial.begin(57600);
  Serial.print("\n[MMRC_Test_DC_Motor]");

  mmrc.begin();
}

void loop(void)
{
  static int16_t spd = 0;
  static int8_t delta = 2;

  spd += delta;   // speed change (acceleration) per loop step

  if (spd >= 260 || spd <= -260) 
  {
    // pause the motors for for a short while
    Serial.println(">> Pause");
    mmrc.stopMotor(MD_MMRC::MOTA);
    mmrc.stopMotor(MD_MMRC::MOTB);
    delay(1000);

    // reverse direction of acceleration
    delta = -delta;
  }

  delay(50); 

  Serial.println(spd);
  mmrc.runMotor(MD_MMRC::MOTA, spd);
  mmrc.runMotor(MD_MMRC::MOTB, spd); 
}
