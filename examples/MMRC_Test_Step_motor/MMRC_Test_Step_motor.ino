/*
 Test and demosntrate the Steppe motor subsystem from the library
*/

#include <MD_MMRC.h>

void setup(void)
{ 
  Serial.begin(57600);
  Serial.print("\n[MMRC Stepper Motor Test]");

  mmrc.begin();
  mmrc.setStepperSize(MD_MMRC::HALF_STEP);
  mmrc.setStepperDirection(MD_MMRC::FORWARD);
}

void loop(void)
{
  mmrc.runStepper();         // step the motor
  delay(50);
}


