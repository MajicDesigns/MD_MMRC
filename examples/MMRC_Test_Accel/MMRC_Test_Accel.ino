/*
Test program for MD_MMRC Accelerometer library subsystem

Exercises most of the Accelerometer functionality of the library

Tapping and moving the controller should display impact readings.
*/
#define SHOW_RAW_DATA 0

#include <MD_MMRC.h>

void setup(void)
{ 
  Serial.begin(57600); 
  Serial.print("\n[MMRC_Test_Accel]");

  mmrc.begin();               
  //mmrc.setMMAThreshold(10);  // increase this value to prevent false collision triggering
  //mmrc.setMMADebounce(300);    // increase this value if you get bounce readings after collicion
  Serial.print("\nThreshold: ");
  Serial.print(mmrc.getMMAThreshold());
  Serial.print("\nDebounce: ");
  Serial.print(mmrc.getMMADebounce());
}

void loop(void)
{
  MD_MMRC::mmaData_t mma;

  if (mmrc.checkMMA())
  {
    mmrc.getMMAData(&mma);
    Serial.print("\nRMS: ");
    Serial.print(mma.rms);
    Serial.print("  dXYZ: ");
    for (uint8_t i = 0; i < MD_MMRC::AXIS_SIZE; i++)
    {
      Serial.print(mma.dv[i]);
      Serial.print('\t');
    }
  }

#if SHOW_RAW_DATA
  // realtime X,Y,Z readings
  mmrc.getMMAData(&mma);
  Serial.print("\nRMS: ");
  Serial.print(mma.rms);
  Serial.print("\tXYZ: ");
  for (uint8_t i = 0; i < MD_MMRC::AXIS_SIZE; i++)
  {
    Serial.print(mma.v[i]);
    Serial.print('\t');
  }
#endif
}







