#pragma once

 /**
 * \file
 * \brief Main header file for the MD_MMRC library
 */

#include <Arduino.h>

/**
\mainpage Controller Overview
The Micro Magician Robot Controller V2
--------------------------------------
The Micro Magician Robot Controller V2 (MMRCV2) is a controller for small robots. At just 30mm x 60mm 
this board is less than half the size of an Arduino Uno board but is packed full of featured needed
for making a small robot. The controller is fully software compatible with the Arduino IDE and code
can be loaded using either the ISP interface or USB.

\image{inline} html MMRC_Annotated_Board.jpg "Micro Magician Robot Controller V2"

Features:
- Compatible with the Arduino IDE - board type: Arduino Pro or Arduino Pro Mini (3.3V, 8MHz) w/ ATmega328.
- ATmega328P processor running at 8MHz, 3.3V with 32K FLASH, 1K EEPROM and 2K SRAM.
- Input voltage from 3.6V to 9V.
- Built in LDO +5V, 1A regulator (input voltage must be at least 5.5V) to power external 5V devices.
- Built in LDO +3.3V, 500mA regulator.
- Reverse polarity protection rated at 6A for protecting servos and motor driver IC.
- Reverse polarity protection rated at 3A for logic and other 3.3V devices.
- Built in USB using the CP2102 interface IC.
- Built in dual FET "H" bridge with current limiting, motor stall detection and electronic braking.
- Built in 3-axis accelerometer with 0G detection and selectable ±1.5G and ±6G ranges.
- Built in 38KHz IR receiver.
- 8x digital I/O pins terminated with 3 pin male header and selectable supply voltage for logic / driving servos.
- 3 pin male headers on analog inputs to provide 3.3V power for sensors.
- 4 pin female communications header for 3.3V wireless transceivers (Xbee or Bluetooth).
- ISP socket for bypassing the bootloader and programming the processor directly.
- Power, Rx, Tx, D13 and IR signal indication LEDs.
- Software library provides functions for IR decoding, angle / impact detection, motor control.

Topics
------
- \subpage pagePower
- \subpage pageMotorControl
- \subpage pageMMA
- \subpage pageServo
- \subpage pageIR
- \subpage pageIO
- \subpage pageCommHdr
- \subpage pageProgramming

\page pageDonation Support the Library
If you like and use this library please consider making a small donation using [PayPal](https://paypal.me/MajicDesigns/4USD)

\page pageCopyright Copyright
Copyright (C) 2026 Marco Colli. All rights reserved.

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2.1 of the License, or (at your option) any later version.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA

\page pageRevisionHistory Revision History
Feb 2026 version 1.0.0
- Initial release.
*/

#ifndef MMRCDEBUG
#define MMRCDEBUG 0     ///< 1 turns debug output on
#endif

#ifndef USE_TIMER
#define USE_TIMER 2     ///< Set to use hardware TIMER1 or TIMER2 (1 or 2)
#endif

#if MMRCDEBUG
#define MMRCPRINT(s,v)   do { Serial.print(F(s)); Serial.print(v); } while (false)
#define MMRCPRINTX(s,v)  do { Serial.print(F(s)); Serial.print(F("0x")); Serial.print(v, HEX); } while (false)
#define MMRCPRINTB(s,v)  do { Serial.print(F(s)); Serial.print(F("0b")); Serial.print(v, BIN); } while (false)
#define MMRCPRINTS(s)    do { Serial.print(F(s)); } while (false)
#else
#define MMRCPRINT(s,v)
#define MMRCPRINTX(s,v)
#define MMRCPRINTB(s,v)
#define MMRCPRINTS(s)
#endif

class MD_MMRC
{
public:

//--------------------------------------------------------------
/** \name Enumerated values and Typedefs.
* @{
*/
/**
* Specify stepper motor rotation.
*
* Used to specify the type of stepper motor rotation when stepping
* the stepper motor.
* 
* \sa setStepperDirection()
*/
enum stepDirection_t 
{ 
  FORWARD, //< Run in forward direction
  REVERSE  //< Run in reverse direction
};

/**
* Specify stepper step size.
*
* Used to specify the type of steps the stepper will 
* rotate when stepping.
*
* \sa setStepperSize()
*/
enum stepSize_t
{
  FULL_STEP, //< 4 step per cycle
  HALF_STEP  //< 8 steps per cycle
};

/**
* Specify DC Motor.
*
* Used to specify the DC motor being controlled.
*
* \sa runMotor()
*/
enum idMotor_t
{
  MOTA, //< Motor A
  MOTB  //< Motor B
};

/**
* Specify axes array indices.
*
* Used to define the indexes for the the mmaData_t data arrays.
*
* \sa mmaData_t
*/
enum mmaAxes_t
{
  X_AXIS = 0,   //< X axis array index
  Y_AXIS = 1,   //< Y axis array index
  Z_AXIS = 2,   //< Z axis array index
  AXIS_SIZE = 3 ///< Axis array sizing
};

/**
* MMA values storage.
*
* Strucure to store MMA data and calculated values.
*
* \sa mmaAxes_t
*/
typedef struct
{
  uint16_t v[AXIS_SIZE];  ///< XYZ axis MMA values
  int16_t dv[AXIS_SIZE];  ///< XYZ axis change in MMA value
  uint16_t rms;           ///< Calculated RMS magnitude of delta values (movement)
} mmaData_t;

//--------------------------------------------------------------
/** \name Class constructor and destructor.
 * @{
 */
 /**
  * Class Constructor
  *
  * Instantiate a new instance of the class.
  *
  * The main function for the constructor is to set the internal
  * shared variables and timers to default values.
  */
  MD_MMRC(void) { }

 /**
   * Class Destructor.
   *
   * Release any allocated memory and clean up anything else.
   */
  ~MD_MMRC(void) { }
 
 /** @} */

 //--------------------------------------------------------------
 /** \name Methods for core object control.
  * @{
  */
 /**
  * Initialize the object.
  *
  * Initialize the object data. This needs to be called during setup()
  * to set items that cannot be done during object creation.
  *
  * \return true if the pin was successfully initialized.
  */
  bool begin(void);

 /** @} */

//--------------------------------------------------------------
/** \name Methods for accelerometer control.
  * @{
  */
  /**
    * Read and process MMA accelerometer data.
    *
    * This method initiates reading and processing the accelerometer data.
    * 
    * The method should be called every time through in the main loop() 
    * function to maintain the MMA data current. Reading the sensor is 
    * throttled to only occur every MMA_CHECK_TIME milliseconds, as reading 
    * the analog inputs is a relatively long operation.
    * 
    * The MMA readings are stored within the class data and can be retrieved
    * into a mmaData_t structure using getMMAData().
    * 
    * If the calculated RMS average change exceeds the current collison 
    * reporting threshold, the method will return true and the current 
    * debounce delay will be enabled.
    *
    * \sa getMMAData(), setMMAThreshold(), setMMADebounce()
    *
    * \return true if the collision reporting threshold has been exceeded.
    */
  bool checkMMA(void);

  /**
   * Get current MMA data.
   *
   * Retrieve the current MMA data into the specified mmaData_t structure.
   * 
   * The data values for the x, y and z axes are the analog input values read
   * and will range between 0 and 1023 (DAC resolution) for the full voltage 
   * range (0-Vcc). What these mean as absolute values will depend on the 
   * MMA G-select input pin. If the G range is 1.5g, then the sensor will 
   * output 800mV/g; the 6g range will output 206mV/g.
   * 
   * In most cases we are more interested in the changes between sets of 
   * readings, as this measures movement. These changes are calculated 
   * and stored, together with a root mean square (RMS) average magnitude 
   * of the devations. The RMS value is used with the MMA reporting threshold
   * to detect collisions in checkMMA().
   *
   * \sa mmaData_t, checkMMA(), setMMAThreshold()
   * 
   * \param p a  pointer to a mmaData_t structure to copy the data into.
   */
  inline void getMMAData(mmaData_t* p) { memcpy(p, &_mmaData, sizeof(mmaData_t)); }

  /**
    * Set MMA magnitude reporting threshold.
    *
    * Sets the threshold for the checkMMA() method to return true,
    * indicating excessive movement has been detected. This is an arbitrary
    * number that depends on the application. Higher numbers reduce the 
    * sensitivity of the collision/movement reporting.
    * 
    * The library default threshold is 25.
    *
    * \sa checkMMA(), getMMAThreshold(), setMMADebounce()
    * 
    * \param tvalue the new threshold value to set.
    */
  inline void setMMAThreshold(uint16_t tvalue) { _mmaThreshold = tvalue; }

  /**
    * Get current MMA magnitude reporting threshold.
    *
    * Get the current MMA magnitude reporting threshold.
    *
    * \sa setMMAThreshold()
    *
    * \return the current value set.
    */
  inline uint16_t getMMAThreshold(void) { return(_mmaThreshold); }

  /**
    * Set MMA debounce delay.
    *
    * When a collision is detected (ie, the MMA threshold value is exceeded),
    * the sensor will bounce for a period of time. This method sets the amount 
    * of time, in milliseconds, to disable reading from the sensor after the
    * collision is detected.
    * 
    * The default library value is 500 milliseconds. Seeting this to 0 will 
    * disable the debounce delay.
    *
    * \sa checkMMA(), getMMADebounce(), setMMAThreshold()
    *
    * \param time the new debounce value to set.
    */
  inline void setMMADebounce(uint32_t time) { _timeMMADebounceSP = time; }

  /**
    * Get current MMA debounce delay.
    *
    * Get the current MMA debounce delay.
    *
    * \sa setMMADebounce()
    *
    * \return the current value set.
    */
  inline uint32_t getMMADebounce(void) { return(_timeMMADebounceSP); }

/** @} */

//--------------------------------------------------------------
/** \name Methods for IR control.
  * @{
  */
/**
  * Enable monitoring the IR port.
  *
  * Enable monitoring the IR port. When the IR monitoring is emabled it will
  * use AVR TIMER2 to check for incoming pulses. If the IR interface is not used 
  * it should be left disabled in software to allow other libraries (eg tone) 
  * to use the TIMER2.
  * 
  * The library default is the interface disabled.
  */
  inline void enableIR() { setAVRTimer(); }

/**
  * Set an alternative IR receiver pin.
  *
  * Set an alternative IR receiver pin. The default pin is defined by IR_IN.
  * The pin is set to input mode.
  *
  * \sa getIRPin()
  * 
  * \param pin  new pin number [0..255]. Use 0 to set library default.
  */
  void setIRPin(uint8_t pin);

/**
  * Get the current IR receiver pin.
  *
  * Returns the current IR Receiver pin number.
  * 
  * \sa setIRPin()
  *
  * \return current pin number [0..255]
  */
  inline uint8_t getIRPin(void) { return(_irPin); }

/**
  * Check for a new IR command.
  *
  * Check for a new IR command waiting to be processed since the last
  * command was processed.
  *
  * \sa getIRCommand(), getIRData()
  *
  * \return true if there is a new command waiting.
  */
  inline bool isIRAvailable(void) { return (_irDataReady); }

/**
  * Get the last IR data received.
  *
  * Returns the current IR raw data decoded from the IR input sensor, at the
  * currently set IR receiver pin.
  * 
  * The library has a built in decoder for NEC IR Codes. The data returned 
  * is the full 32 bits from the IR remote.
  * 
  * The command byte returned will hold the NEC packet information in the 
  * following order:
  * |Byte| Bits  | Data 
  * |:--:|------:|:-----
  * |  0 |   0-7 | Address   
  * |  1 |  8-15 | Inv Address
  * |  2 | 16-23 | Command
  * |  3 | 24-31 | Inv Command
  *      
  * \sa getIRCommand(), isIRAvailable()
  *
  * \return the last decoded raw data (32 bits)
  */
  inline uint32_t getIRData(void) { _irDataReady = false;  return(_irData); }

  /**
    * Get the last IR command received.
    *
    * Returns the current IR command decoded from the IR input sensor, at the
    * currently set IR receiver pin.
    *
    * The library has a built in decoder for NEC IR Codes. The data returned 
    * is the 8 bit command portion (bits 16-23) of the 32 bits from the IR remote.
    *
    * \sa getIRData(), isIRAvailable()
    *
    * \return the last decoded command (8 bits)
    */
  inline uint8_t getIRCommand(void) { _irDataReady = false;  return(uint8_t((_irData >> 16) & 0xff)); }

/** @} */

  //--------------------------------------------------------------
/** \name Methods for motor control.
  * @{
  */
  /**
    * Run the motors.
    *
    * Run the specified DC motor at the specified speed [-255..255].
    * 
    * - Speed < 0 runs the motor in reverse. 
    * - Speed = 0 sets the motor in frewheel mode and lets it motor 
    *   coast to a stop.
    * 
    * \sa stopMotor()
    * 
    * \param id motor id defined in idMotor_t
    * \param speed the motor speed [-255..255]
    */
  void runMotor(idMotor_t id, int16_t speed);

  /**
    * Stop the motors.
    *
    * Apply a brake stop to the specified DC motor. The brake is 
    * released the next time the motor is run.
    *
    * \sa runMotor(), runStepper()
    *
    * \param id motor id defined in idMotor_t
    */
  void stopMotor(idMotor_t id);

 /**
  * Set the stepper rotation direction.
  *
  * Sets the direction of th stepping cycle when runStepper() is invoked.
  * Note stepper direction is relative and depends on motor wiring.
  * 
  * Default is FORWARD.
  *
  * \sa runStepper()
  *
  * \param dir the direction as one of the stepDirection_t enumerated types.
  */
  inline void setStepperDirection(stepDirection_t dir) { _stepDirection = dir; }

  /**
   * Set the stepper step size.
   *
   * Set the stepper motor step size when runStepper() is called. This is one 
   * of the values of the enumerated type stepSize_t. A full step is 4 steps/cycle 
   * and a half step is 8 steps/cycle.
   *
   * When the step size of changed the step cycle is also reset to the first step 
   * in the cycle.
   * 
   * Default is FULL_STEP.
   *
   * \sa runStepper()
   *
   * \param size the size as one of the stepSize_t enumerated types.
   *
   */
  inline void setStepperSize(stepSize_t size) { _stepSize = size; runStepper(true); }

  /**
   * Release stepper motor to free rotation.
   *
   * Setthe the motor control ouput =s to allow stepper motor free rotation.
   * Run the stepper motor to lock/engage it again.
   *
   * The step cycle is also reset to the first step in the cycle.
   *
   * \sa runStepper()
   *
   * \param size the size as one of the stepSize_t enumerated types.
   *
   */
  void releaseStepper(void);

  /**
    * Run the stepper motor one step.
    *
    * Run the stepper motor by one step. The timing between steps is managed by the 
    * user application.
    * 
    * The step will run in the direction previously specified by setStepperDirection() and the 
    * size of the step previously set by setStepperSize().
    * 
    * \sa setStepDirection(), setStepSize(), releaseStepper()
    * 
    * \param reset when true resets the step cycle to step 0; default false to just step the motor.
    *
    */
  void runStepper(bool reset = false);

/** @} */

private:
  void setAVRTimer(void);   ///< deal with setting the AVR TIMER2

  // Inertial sensor tracking data
  uint32_t isqrt(uint32_t n);         ///< Integer square root calculation
  
  const uint32_t MMA_CHECK_TIME = 2;  ///< MMA checking interval in ms
  uint32_t _timeMMADebounceSP;        ///< MMA debounce setpoint time when a hit is detected to avoid vibrations in ms
  uint32_t _timeMMADebounce;          ///< MMA debounce additional time when a hit is detected to avoid vibrations in ms
  uint32_t _timeMMACheck;             ///< millis() value last check MMA check occurred
  uint16_t _mmaThreshold;             ///< Threshold level for MMA magnitude reporting
  mmaData_t _mmaData;                 ///< MMA data collected and calculated

  // Motor control tracking data
  stepSize_t _stepSize;               ///< Stepper Motor step size
  stepDirection_t _stepDirection;     ///< Stepper motor step direction

public:
  // IRQ shared variables - not for general public access
  static uint8_t  _irPin;             ///< IR PIN connection - IRQ use
  static uint32_t _irData;            ///< IR Data received - IRQ use
  static volatile bool _irDataReady;  ///< IR Data is ready - IRQ use
};

extern MD_MMRC mmrc;
