/*
 Map the MMRC board A9306 outputs to the phisycal pins
 
 This is important for stepper motor connections.
 The INpunut pins IN1-IN4 are energised in turn. According to map in the 
 IC datasheet, only one of the putput pins will turn on for each of these.
 The identifier for the output is printed at the same time as the output 
 is turned on. Connect LEDs to the outputs to see which is turned each time.
 */
#include <Arduino.h>
#include <MD_MMRC.h>
#include <MD_MMRC_lib.h>

void setup(void)
{
  Serial.begin(57600);
  Serial.print("\n[MMRC_A3906 Mapping]");

  mmrc.begin();   // initialize the I/O pins
}

void loop(void)
{
  Serial.print("\n------");
  Serial.print("\nIN1 -> OUT1A");
  digitalWrite(MOT_IN1, HIGH);
  digitalWrite(MOT_IN2, LOW);
  digitalWrite(MOT_IN3, LOW);
  digitalWrite(MOT_IN4, LOW);
  delay(3000);

  Serial.print("\nIN2 -> OUT1B");
  digitalWrite(MOT_IN1, LOW);
  digitalWrite(MOT_IN2, HIGH);
  digitalWrite(MOT_IN3, LOW);
  digitalWrite(MOT_IN4, LOW);
  delay(3000);

  Serial.print("\nIN3 -> OUT2A");
  digitalWrite(MOT_IN1, LOW);
  digitalWrite(MOT_IN2, LOW);
  digitalWrite(MOT_IN3, HIGH);
  digitalWrite(MOT_IN4, LOW);
  delay(3000);

  Serial.print("\nIN4 -> OUT2B");
  digitalWrite(MOT_IN1, LOW);
  digitalWrite(MOT_IN2, LOW);
  digitalWrite(MOT_IN3, LOW);
  digitalWrite(MOT_IN4, HIGH);
  delay(3000);
}