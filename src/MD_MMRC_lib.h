#pragma once

/*
MD_MMRC - Library for Micro Magician Robot Controller V2

See main header file for comments

This file contains library use only methods and definitions.
*/

/**
 * \file
 * \brief Library only definitions and methods
 */

/**
\page pagePower Power
Overview
--------
The MMRCV2 is designed to work on voltages as low as 3.6V. Do not exceed 9V otherwise damage to the A3906 
motor driver will occur. An on-board 3.3V regulator supplies power to the processor and is available as 
Vcc to most I/O connectors. The board also provides a +5V regulated output for powering 5V devices if the input 
voltage is greater than 5.5V.

Two link inputs allow two battery holders to be linked in series. If only one battery is used they can be 
ignored, as these pins only connect to each other. A female header provides power output for external devices 
controlled via the onboard power switch. The controller has built in reverse polarity protection to stop
accidental reverse power supply connections from damaging the board.

The power OUT header is controlled by the power switch however, when powered by the USB cable, the 3.3V supply 
will be available regardless of the switch position.

\image{inline} html MMRC_Power.jpg "MMRCV2 Power"

The 4 pin male header is the power IN, the 4 pin female header that is power OUT (used by external circuits).

The Power IN pins from top to bottom are:
- GND (battery -V)
- LINK1
- LINK2
- +B  (battery +V)

The power OUT header pins from left to right are:
- +B  (battery +V)
- 5V  (5V regulated)
- VCC (3.3V regulated)
- GND (battery -V)

The two pins marked LINK are joined together if one battery pack is used. When connecting two 
smaller battery holders in series the link is removed and 
+ battery1 connected as +B to +B, -B to LINK1
+ battery2 as +B to LINK2, -B to GND.

\page pageMotorControl Motor Controller
Overview
--------
The MMRC motor driver IC is a  A3906 Dual FET “H” Bridge that can drive two DC brushed motors or one 
stepper motor. The FET “H” bridges have a very low voltage drop, so each output has been internally 
limited to 910mA to prevent damage from accidental short circuits. 

Electronic braking is possible by driving both motor signals high.

When a motor does draw too much current (eg, the robot becomes stuck and cannot move) an output pin 
called a _stall flag_ (FA, FB in the photo) will go from high to low to indicate the stalled condition. 
The stall flag outputs are normally held high by pullup resistors and will go low when the motor stalls. 
To detect these stall flags in software they must be connected with jumper wires to MMCU digital inputs.

When not in use the A3906 can be put into sleep by bridging sleep link on the board. In this
condition the motor control pins (D5 – D8) are ignored by the motor controller and can be used 
for other purposes.

Note that the motor outputs can be used to drive other non-motor devices (eg, high intensity LEDs,
Bi-coloured LEDs, small relays).

\image{inline} html MMRC_Motor.jpg "MMRCV2 Motor Controller"

Note: Motor A terminals are connected to the OUT2 motor ouputs from the IC; Motor B to the 
OUT1 motor outputs.

Wiring DC Motors
----------------
DC motors should be wired to the Motor A and Motor B outputs on the edge of the board.
The motor direction is arbitrary and can be reversed by swapping the motor pin copnnections.

On the Board the IC wiring connections for DC Motors are as follows:

| MCU Pin | Control Logic | Motor
|:-------:|:-------------:|:-----:
|   5~    |      IN1      | B
|   7     |      IN2      | B
|   6~    |      IN3      | A
|   8     |      IN4      | A

Wiring Stepper Motors
---------------------

\image{inline} html MMRC_Motor_Map.jpg "MMRCV2 Motor Map"

Below is a diagram showing typical methods of connecting either a bi-polar (4 wire) or unipolar
(5 wire) stepper motor.

\image{inline} html MMRC_Stepper.jpg "MMRCV2 Stepper Wiring"

Library Support
---------------
DC motors are controlled by the runMotor() method. Each motor is controlled independently; 
selection of motor is by using the appropriate idMotor_t identifier.

A stepper motor is controlled by runStepper(). Each call to this method will advance motion
by one step - timing of consecutive calls is managed by the user application. Stepper motor
step types can be half or full (setStepperSize()) and the direction can be reversed
(setStepperDirection()). Steppers can be placed in unlock (freewheeling) mode by calling
releaseStepper();

In both modes the motors are braked by calling stopMotor() for each motor.

\page pageMMA 3-axis Accelerometer
Overview
--------
The accelerometer is a sensor that to detect position in space and how the sensor is moving. 
It's most basic function is to tell the processor which way is up, which allows a mobile robot 
to detect changes in its position in 3D space.

The device used on this board is the MMA7361L 3-axis accelerometer. The MMA7361L detects 
acceleration due to both gravity and motion on all three axes, giving the robots a sense of 
balance - it can be used to detect if the robot is about to fall over. If the robot has fallen 
over then this sensor can aid self-righting maneuvers. The ability to detect acceleration can 
also be used to determine if the robot is moving or has been involved in a collision eliminating 
the need for bumper switches. 

\image{inline} html MMRC_MMU.jpg "MMRCV2 3-axis Accelerometer"

The sensor also has a digital input (G select) and a digital output (0G detect). These digital 
pins are not connected to the processor but they can be accessed using jumper wires connected to 
processor digital inputs using wires from the jumper sockets next to the IC on the board.

- G select (labelled _sel_ on the PCB) is set by default to a full range sensitivity of +/-1.5G 
and the sensor outputs 800mV/g. Setting this IC input HIGH changes the accelerometer sensitivity 
to +/-6G and the sensor outputs 206mV/g. The higher reduces the increases the range but reduces 
the resolution of the sensor, which can be useful for high speed projects.

- 0G detect (labelled _det_ on the PCB) normally outputs LOW. If the sensor detects a zero 
gravity situation (eg, the sensor is in freefall) then the output will be set HIGH. Using a 
jumper wire to connect this pin to an external interrupt pin (D2 or D3) the application can cut 
power to motors to reduce the strain on the gears when the robot hits the floor.

Library Support
---------------
This sensor is connected to the MCU Analog inputs A0, A1 and A2, defined as MMD_MMRC::MMA_X, 
MMD_MMRC::MMA_Y and MMD_MMRC::MMA_Z respectively.

checkMMA() monitors the accelerometer. It should be called at regular intervals to detect sudden 
changes that would indicate an impact. Methods setMMAThreshold() and setMMADebounce() are used 
to fine tune the behaviour when a collision is detected.

Sensor data is held in a in an mmData_t structure and available using the getMMAData() method.

checkMMA() will signal if a collision has been detected. The application can then retrieve the 
sensor data an impact and then use the delta values for x, y and z axes to determine the 
direction of impact. This allows the accelerometer to replace bumper switches on a robot.

\page pageServo Servos
Overview
--------
The board can drive up to 8 miniature servos directly. Larger servos can be used but the maximum 
current drawn by the servos should not exceed 3A or the reverse polarity protection diode could 
be permanently damaged.

Most miniature and standard servos require 4.8V – 6V. Make sure your battery voltage does not
exceed the servo voltage. The ground wire will be black or brown.

When driving servos directly from the controller, Use the V+ selection jumper to connect the V+ 
rail to +Bat. This will power your servos directly from the battery. Ensure your battery voltage 
is suitable and take care not to connect any 3.3V device to V+ when powering servos.

The digital outputs D1-3, D9-13 can be used to drive servos. 

Because D1 is also the TX pin, any servo connected to this pin will move unpredictably during
serial communications. This can be avoided by turning the power switch off during an upload.
The processor will remain powered via the USB cable but the motors and servos will be disabled.

\image{inline} html MMRC_Servo.jpg "MMRCV2 Servo Connection"

\page pageIR IR Receiver
Overview
--------
A 38kHz IR receiver is commonly found in TV's and DVD players. Used here, it allows the controller 
to receive commands from any IR remote that uses the NEC IR protocol. The built in IR receiver 
allows the controller to receive commands from most of the cheap remote controllers available 
for toys and other consumer electronics. This allows you to send the robot instructions while 
it is on the move and can be very useful for diagnostics.

This sensor is hardwired to D4 (defined as MD_MMRC::IR_PIN) and has a status LED behind it to 
indicate when a 38KHz signal is being received. The LED is hardwired to the receiver and will 
flash when the receiver is detecting a 38KHz carrier wave, making it an ideal indicator for 
testing and debugging the IR interface.

MD_MMRC::IR_PIN should never be set to a digital output as this can permanently damage the IR 
receiver.

\image{inline} html MMRC_IR.jpg "MMRCV2 Infrared Interface"

NEC IR Message Protocol
-----------------------
The NEC infra-red control protocol is an light remote control communication protocol extensively used 
in consumer electronics. It is the most common protocol used in toys and other inexpensive hobby IR 
transmitters.

The NEC format uses the pulse distance modulation technique for IR communications. Pulse distance
modulation is based on varying the pulse duty cycle for a logical “1” and “0” while keeping the 
pulse active period constant.

Each message packet 32 bits long, encoding an 8-bit command and a 8-bit address length inside 
the packet. The command and address bits are preceded by a preamble with active period of 9 ms 
and duty cycle of 13.5 ms. A trailing stop bit is used to indicate the end of frame. Data transfers 
are encoded with the LSB transmitted first. Both the address and the data bits are transmitted 
twice, first as a normal byte followed by an inverted byte. For example, the transmission of the 
address word “00110111” and the command data word “00011010” is performed by sending the bits
“11101100'00010011'01011000'10100111” (note bit order is reversed).

The figure below illustrates the protocol.

\image{inline} html MMRC_NEC_Protocol.jpg "NEC Protocol Modulation"

The pulse representing a logical "1" has a 560us active burst of the the 40kHz carrier and a duty 
cycle of 2.25ms, while logical "0" has an active burst 560us long and a duty cycle of 1.12ms. 
The recommended carrier duty-cycle is 1/4 or 1/3.

\image{inline} html MMRC_NEC_Pulses.jpg "NEC Protocol Pulses"

Each message packet is transmitted once. A repeat pattern consists of a preamble with active period 9ms 
and duty cycle 11.5ms, repeated 110ms while the key remains pressed. The preamble duty cycle of the repeat
pattern is shorter than the preamble of the first message packet. The figure below illustrates the 
repeat sequence.

\image{inline} html MMRC_NEC_Repeat.jpg "NEC Repeat Sequence"

Library Support
---------------
The library ISR (interrupt service routine) to receive and decode the IR message packets is initiated by 
the enableIR() method. The default is to have the IR interface disabled so that TIMER2 is available for
other tasks.

The application uses the isIRAvailable() method to check for new messages and use getIRData() or 
getIRCommand() to retrieve the latest raw data (32-bit packet) or command byte (8-bit value).

If you wish to use an external IR receiver connected to a different I/O pin then usesetIRPpin() to 
change the input pin. This value default is defined by MD_MMRC::IR_IN.

\page pageIO I/O Interfaces
External Interrupt Pins
-----------------------
D2 and D3 can be used for external interrupts. These pins connect to the MCU’s internal hardware
and allow your program to respond quickly to external events without constantly monitoring the
pins in the program. These inputs are ideal for monitoring encoders, motor stall and 0G detection
flags.

Digital I/O Pins
----------------
The Micro Magician has all digital I/O pins except D4 terminated in both a male and female header 
pin for easier interfacing. Digital pins D1, D2, D3, D9, D10, D11, D12 and  D13 also have V+ and 
Gnd pins. Unless you are using servos it is recommended to leave the V+ select jumper on 3.3V. 
If a higher voltage is applied to a digital I/O pin then the processor cold be permanently damaged.

Digital pins D0, D1 are used for Serial (USB and Wirelesss) communications including program uploads 
so be careful how you use them. You may need to disconnect devices attached to D0 before you can upload 
a new program.

Digital Pins D5, D6, D7 and D8 are normally used for the motor driver IC. When the the motor driver 
'sleep mode' link is set the pins can be repurposed.

Special functions:
- D3, D5, D6, D9, D10 and D11 are capable of PWM outputs.
- D2 and D3 are external interrupt pins.

Analog I/O
----------
The controller uses analog inputs A0-A2 internally for the accelerometer.

A3-A7 are all terminated in both a male and female header pins, as well as 3.3V and Gnd male header
pins. This allows 3.3V devices to plug in directly.

Special Functions:
- A4 and A5 are also used as the I²C interface pins with A4 being SDA and A5 being SCL.
- All analog pins can be used as digital I/O pins. A0-A7 are digital pins D14-D21. A0, A1 and A2 
should never be changed to digital outputs as this could permanently damage the accelerometer.

Interfacing to 5V Devices and Systems
-------------------------------------
The MMRCV2 is a 3.3V system but you can still interface with 5V systems and devices by following
a few simple precautions. The controller has a built in 5V regulator for powering these devices.
To use the 5V regulator, the battery voltage must be more than 5.5V. When 5V devices of systems
are powered from a separate power supply/battery, the ground of the 5V system should be connected
to the ground of the controller board.

\image{inline} html MMRC_I2C.jpg "MMRCV2 I2C Interface Connection"

The digital I/O pins of the MMRCV2 should have at least 4K7 resistance in series when connecting
to a 5V device. This will limit the current through the MCU’s clamping diodes to a safe level.

\image{inline} html MMRC_DIO.jpg "MMRCV2 Digital I/O Interface"

When connecting 5V analog sensors to the analog inputs of the MMRCV2 a voltage divider
should be used to limit the maximum input voltage to 3V. The diagrams below demonstrates
the best way to connect 5V digital or analog sensors.

\image{inline} html MMRC_AIO.jpg "MMRCV2 Analog I/O Interface"

\page pageCommHdr Wireless Communications
Overview
--------
The MMRCV2 has a header for an external communications device such as a BlueTooth or Xbee module.
This header is for 3.3V devices only. Because this header shares the same serial port used by the
USB device it may be necessary to unplug any devices from this port when using the USB interface
for programming and debugging.

Do not use D1 for servos or other devices when using an external communications device, as this
pin is the TX pin.

\image{inline} html MMRC_Comms.jpg "MMRCV2 Wireless Communications Interface"

\page pageProgramming Programming Ports
USB Interface and Drivers
-------------------------
The MMRCV2 can be programmed using a USB cable and the Arduino IDE. The controller
comes preinstalled with the Arduino Pro (3.3V @8MHz) ATmega168 or ATmega328 bootloader.

The MMRCV2 uses the CP2102 USB interface IC from Silicon Labs. Depending on your operating system
you may need to install drivers so that your computer can communicate with the MMRCV2. RX and TX
status LEDs will light up during communications. The latest drivers for Window, Mac and Linux can
be downloaded from [SiLabs](http://www.silabs.com/products/mcu/Pages/USBtoUARTBridgeVCPDrivers.aspx).

ISP Socket Programming
----------------------
The ISP socket is normally used for burning the bootloader into the MMRCV2. If relaoding the 
bootloader, the board should be flashed with the Arduino Pro (3.3V @8MHz) ATmega168 or ATmega328 
bootloader.

The ISP +5V pin feeds to the 3.3V regulator via a reverse polarity protection diode allowing 
the board to be powered by the ISP socket when the bootloader is being written. Series resistors 
protect the 3.3V system from damage when using a 5V device to write the bootloader. This 
safely allows the common practice of another Arduino board to act as an ISP programmer.

Although a reset button is not included on the PCB you can connect one to pins 5&6 of the ISP
socket (GND & RST). Pin 1 (MISO) has a small triangle printed on the PCB next to it.

\image{inline} html MMRC_ISP.jpg "MMRCV2 ISP Interface"
*/

// I/O Pins used by the MMRC board
const uint8_t COMMS_RX = 0;    ///< Wireless comms Rx
const uint8_t COMMS_TX = 1;    ///< Wireless comms Tx
const uint8_t IR_IN = 4;       ///< Infrared input
const uint8_t MOT_IN1 = 5;     ///< Motor controller IN1 ~
const uint8_t MOT_IN2 = 7;     ///< Motor controller IN2 -
const uint8_t MOT_IN3 = 6;     ///< Motor controller IN3 ~
const uint8_t MOT_IN4 = 8;     ///< Motor controller IN4 -
const uint8_t MMA_X = A0;      ///< Accelerometer X axis
const uint8_t MMA_Y = A1;      ///< Accelerometer Y axis
const uint8_t MMA_Z = A2;      ///< Accelerometer Z axis
