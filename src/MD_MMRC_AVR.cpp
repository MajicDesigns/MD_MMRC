/*
MD_MMRC - Library for Micro Magician Robot Controller V2

See main header file for comments

This file contains AVR specific methods and definitions.
*/

/**
 * \file
 * \brief Library AVR specific definitions and methods
 */
#include <MD_MMRC.h>
#include <MD_MMRC_lib.h>

extern MD_MMRC mmrc;

// Global IRQ variables - from class
uint8_t       MD_MMRC::_irPin = IR_IN;
uint32_t      MD_MMRC::_irData = 0;
volatile bool MD_MMRC::_irDataReady = false;

/* Configure the prescaler to CPU clock divided by 32. TCNT2 values:
   7 = 1KHz    1000uS
 132 = 2KHz     500uS
 157 = 2.5KHz   400uS
 174 = 3KHz     333uS
 195 = 4KHz     250uS <-
 207 = 5KHz     200uS
 230 = 8KHz     125uS
 232 =10KHz     100uS
*/
const uint8_t TIMER_PRESET = 195;

void MD_MMRC::setAVRTimer(void)
// deal with setting up the AVR TIMER2
{
  cli();                                    // disable all interrupts

  TIMSK2 &= ~(1 << TOIE2);                  // disable the timer overflow interrupt
  TCCR2A &= ~((1 << WGM21) | (1 << WGM20)); // configure timer2 in normal count mode
  TCCR2B &= ~(1 << WGM22);
  ASSR &= ~(1 << AS2);                      // select clock source: internal I/O clock
  TIMSK2 &= ~(1 << OCIE2A);                 // disable Compare Match A interrupt enable (only want overflow)

  TCCR2B |= (1 << CS21) | (1 << CS20);      // set bits  
  TCCR2B &= ~(1 << CS22);                   // clear bit   
  TCNT2 = TIMER_PRESET;                     // set frequency to sample rate
  TIMSK2 |= (1 << TOIE2);                   // disable the timer overflow interrupt
  sei();                                    // enable all interrupts
}

/* NEC Protocol Parameters */
/*            HIGH   LOW   Duty Cycle Counts @ 250uS
   Preamble   9.00  4.50    13.50 ms     54
   Repeat     9.00  2.50    11.50 ms     46
   Logical 1  0.56           2.25 ms      9
   Logical 0  0.56           1.12 ms      4.48

   Number of bits transmitted: 32 LSB first
*/
const uint16_t PREAMBLE_COUNT = 54;
const uint16_t REPEAT_COUNT = 46;
const uint16_t ONE_COUNT = 9;
const uint16_t ZERO_COUNT = 5;

inline bool fuzzyCount(uint16_t actual, uint16_t target)
// check if the count is within a tolerance interval
{
  const uint16_t TOLERANCE = 2;

  return ((actual > target - TOLERANCE) && (actual < target + TOLERANCE));
}

ISR(TIMER2_OVF_vect)
// Timer overflow service routine to receive IR signals
// The bits are transmitted LSB first, so they are stored
// in reverse order (mask shift shifts left) in the 32 bit
// data buffer.
{
  // Voltage levels for TSOP sensor
  const uint8_t SIG = LOW;      // IR Burst detected
  const uint8_t NOSIG = HIGH;   // No IR purst detscted

  // Tracking variables persist between calls
  enum state_t { IDLE, PREAMBLE, MESSAGE };

  static uint32_t data = 0;
  static uint16_t countPulse = 0;
  static uint32_t bitMask = 0;
  static uint8_t  oldInput = NOSIG;
  static state_t  state;

  uint8_t newInput = digitalRead(MD_MMRC::_irPin);

  TCNT2 = TIMER_PRESET;   // reload timer for next overflow
  
  countPulse++;           // add one more to the invocation count

  // First check if there is anything to do? 
  if (oldInput == newInput) return;

  // We are only looking for transitions at start of a duty cycle
  if ((oldInput == NOSIG) && (newInput == SIG))
  {
    switch (state)
    {
    case IDLE:  // waiting for the start of something
      {
        countPulse = 0;
        state = PREAMBLE;
      }
      break;

    case PREAMBLE:  // could be message peramble or a repeat
      if (fuzzyCount(countPulse, PREAMBLE_COUNT))
      {
        bitMask = 0x1;
        countPulse = 0;
        data = 0;
        state = MESSAGE;
      }
      else if (fuzzyCount(countPulse, REPEAT_COUNT))
      { 
        MD_MMRC::_irDataReady = true;   // _irData is already saved
        state = IDLE;
      }
      else
        state = IDLE;  // don't know this one, so go back to waiting
      break;

    case MESSAGE:
      // only handle logic 1, log 0 defaults to nothing masked in
      if (fuzzyCount(countPulse, ONE_COUNT))
        data |= bitMask;

      // set up for next bit
      countPulse = 0;
      bitMask <<= 1;

      // have we got all the bits?
      if (bitMask == 0)
      {
        state = IDLE;
        MD_MMRC::_irData = data;
        MD_MMRC::_irDataReady = true;
      }
      break;
    }
  }

  oldInput = newInput;  // save for next check
}
