/*
Test program for MD_MMRC IR library subsystem

Exercises most of the IR functionality of the library
*/

#include <MD_MMRC.h>

void setup(void)
{ 
  Serial.begin(57600);
  Serial.print("\n[MMRC_Test_IR]");

  mmrc.begin();
  //mmrc.setIRPin(MD_MMRC::IR_PIN); // set alternative IR pin if needed
  mmrc.enableIR();                  // enable IR interface ISR, uses TIMER2
  Serial.print("\nIR pin ");
  Serial.print(mmrc.getIRPin());
}

void loop(void)
{
  static uint16_t count = 0;

  if (mmrc.isIRAvailable())
  {
    Serial.print("\nData ");
    Serial.print(count);
    Serial.print(": 0x");
    Serial.print(mmrc.getIRData(), HEX);

    Serial.print("\nCmd: ");
    Serial.print(mmrc.getIRCommand(), DEC);
    Serial.print(" (0x");
    Serial.print(mmrc.getIRCommand(), HEX);
    Serial.print(")\n");

    count++;
  }
}