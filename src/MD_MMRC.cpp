 /**
  * \file
  * \brief Main code file for MD_MMRC library class.
  */

#include <MD_MMRC.h>
#include <MD_MMRC_lib.h>

// Create one global object
MD_MMRC mmrc = MD_MMRC();

bool MD_MMRC::begin(void)
{
  // set the built-in I/O to correct mode
  pinMode(MOT_IN1, OUTPUT);
  pinMode(MOT_IN2, OUTPUT);
  pinMode(MOT_IN3, OUTPUT);
  pinMode(MOT_IN4, OUTPUT);
  pinMode(MMA_X, INPUT);
  pinMode(MMA_Y, INPUT);
  pinMode(MMA_Z, INPUT);
  pinMode(IR_IN, INPUT);

  // set defaults
  setMMADebounce(500);
  setMMAThreshold(25);
  setStepperDirection(FORWARD);
  setStepperSize(FULL_STEP);
 
  // initialise internal variables
  _timeMMACheck = millis();
  _mmaData.v[X_AXIS] = analogRead(MMA_X);
  _mmaData.v[Y_AXIS] = analogRead(MMA_Y);
  _mmaData.v[Z_AXIS] = analogRead(MMA_Z);

  return(true);
}

// IR Sensor -----------------------------------------------------------
void MD_MMRC::setIRPin(uint8_t pin)
{
  _irPin = (pin == 0) ? IR_IN : pin;
  pinMode(_irPin, INPUT);
}

// Accelerometer Sensor ------------------------------------------------

uint32_t MD_MMRC::isqrt(uint32_t n) 
// integer square root calculation
{
  uint32_t res = 0;
  uint32_t bit = (uint32_t)1 << 30; // The highest power of 4 <= n

  while (bit > n) bit >>= 2;

  while (bit != 0) 
  {
    if (n >= res + bit) 
    {
      n -= res + bit;
      res = (res >> 1) + bit;
    }
    else 
    {
      res >>= 1;
    }
    bit >>= 2;
  }

  return(res);
}

bool MD_MMRC::checkMMA(void)
{
  // first check if we should be running this at all ...
  if (millis() - _timeMMACheck <= MMA_CHECK_TIME + _timeMMADebounce)
    return(false);

  _timeMMACheck = millis();
  _timeMMADebounce = 0;

  // local variables for previous readings
  uint16_t oldV[AXIS_SIZE];
  for (uint8_t i = 0; i < AXIS_SIZE; i++)
    oldV[i] = _mmaData.v[i];
   
  // read in new data from the sensor
  // each analogRead takes aproximately 260uS
  _mmaData.v[X_AXIS] = analogRead(MMA_X);
  _mmaData.v[Y_AXIS] = analogRead(MMA_Y);
  _mmaData.v[Z_AXIS] = analogRead(MMA_Z);
  
  // calculate changes from previous
  for (uint8_t i = 0; i < AXIS_SIZE; i++)
    _mmaData.dv[i] = _mmaData.v[i] - oldV[i];

  // calculate RMS value
  uint32_t sq = 0;
  for (uint8_t i = 0; i < AXIS_SIZE; i++)
    sq += (uint32_t)_mmaData.dv[i] * (uint32_t)_mmaData.dv[i];
  sq /= 3;
  _mmaData.rms = (uint16_t)isqrt(sq);

  // now check if this exceeds the threshold set for reporting
  if (_mmaData.rms >= _mmaThreshold)
  {
    // extend out the checking time by debounce time
    _timeMMADebounce = _timeMMADebounceSP;
    return(true);
  }

  return(false);
}


// DC Motor Control ---------------------------------------------------

void MD_MMRC::runMotor(idMotor_t id, int16_t speed)
{
  // Run one motor according to the parameters specified
  // Motor controller settings from the data sheet are:
  //            MOTOR 1/A   MOTOR 2/B
  //            In1   In2   In3   In4
  // Freewheel   0     0     0     0
  // Forward    PWM    0    PWM    0 
  // Reverse     0    PWM    0    PWM
  // Brake       1     1     1     1

  // declare and set up pins
  uint8_t pin1 = (id == MOTA) ? MOT_IN3 : MOT_IN1;
  uint8_t pin2 = (id == MOTA) ? MOT_IN4 : MOT_IN2; 

  // work through the speed parameter
  bool rev = (speed < 0);         // set up reverse flag

  // sanity check input
  if (abs(speed) > 255) speed = (rev ? -255 : 255);
  
  // now process the requested speed
  if (speed == 0)
  {
    // Freewheel
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, LOW);
  }
  else
  {
    // set speed based on direction
    analogWrite(pin1, rev ? speed + 255 : speed);
    digitalWrite(pin2, rev ? HIGH : LOW);
  }
}

void MD_MMRC::stopMotor(idMotor_t id)
{
  digitalWrite((id == MOTA) ? MOT_IN3 : MOT_IN1, HIGH);
  digitalWrite((id == MOTA) ? MOT_IN4 : MOT_IN2, HIGH);
}

// DC Motor Control ---------------------------------------------------
void MD_MMRC::releaseStepper(void)
// release the steppe motor to freewheel
{
  digitalWrite(MOT_IN1, LOW);
  digitalWrite(MOT_IN2, LOW);
  digitalWrite(MOT_IN3, LOW);
  digitalWrite(MOT_IN4, LOW);

  runStepper(true); // reset the cycle
}

void MD_MMRC::runStepper(bool reset)
// Step the stepper motor by one step
{
  // Data for inputs cycle in the step table below 
  // is from the IC data sheet:
  // 
  //   Step |0|1|2|3|4|5|6|7
  //   -----+-+-+-+-+-+-+-+-
  //    IN1 |1|0|0|0|0|0|1|1
  //    IN2 |0|0|1|1|1|0|0|0
  //    IN3 |1|1|1|0|0|0|0|0
  //    IN4 |0|0|0|0|1|1|1|0
  //
  const uint8_t TABLE_SIZE = 4;

  static uint8_t stepTable[TABLE_SIZE] =
    // note these bits are reversed so LSB is step 0, MSB step 7
  { /* IN1 */ 0b11000001,
    /* IN2 */ 0b00011100,
    /* IN3 */ 0b00000111,
    /* IN4 */ 0b01110000
  };

  const uint8_t pin[TABLE_SIZE] = { MOT_IN1, MOT_IN2, MOT_IN3, MOT_IN4 };

  static int8_t curStep = 0;

  if (reset)  // reset the cycle and exit
  {
    curStep = 0;
    return;
  }

  // write the step outputs
  uint8_t mask = (1 << curStep);

  for (uint8_t i = 0; i < TABLE_SIZE; i++)
    digitalWrite(pin[i], (stepTable[i] & mask) == 0 ? LOW : HIGH);

  // adjust the current step index for next time
  int8_t delta = (MD_MMRC::_stepSize == MD_MMRC::HALF_STEP) ? 1 : 2;
  if (MD_MMRC::_stepDirection == MD_MMRC::REVERSE) delta = -delta;

  curStep += delta;
  if (curStep > 7) curStep = 0;
  if (curStep < 0) curStep = 7;
}
