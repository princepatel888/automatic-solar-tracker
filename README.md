# Automatic Solar Tracker

Arduino adaptation of the single-axis solar tracker described in the Semester III project report. Two LDR sensors compare light on opposite sides of the panel; the motor moves toward the brighter side when their readings differ.

## Project context

The original report describes an analog circuit using two LDRs, resistors, an L293D motor driver, and a DC motor. It explicitly uses no microcontroller and includes no firmware. The sketch in this repository is a new Arduino adaptation of that control idea, not the original implementation.

The report states a 20–40% energy increase as an objective, but provides no test data. This repository does not claim that as a measured result.

## Hardware for this adaptation

- Arduino Uno or compatible board
- Two LDRs and two 10 kΩ resistors
- L293D motor driver, DC motor, single-axis mount
- Separate motor supply appropriate for the motor

## Wiring

| Signal | Connection |
| --- | --- |
| Left and right LDR divider midpoints | A0 and A1 |
| L293D 1A, 2A, 1,2EN | D5, D6, D9 (PWM) |
| Motor | L293D pins 3 and 6 |
| L293D logic supply (pin 16) | Arduino 5V |
| L293D motor supply (pin 8) | External motor supply positive |
| L293D ground pins (4, 5, 12, 13) | Common ground |

For each sensor, wire 5V → LDR → analog input → 10 kΩ resistor → GND. Join Arduino ground to motor supply ground. Place the LDRs on opposite sides of a small shade.

## Run

Open solar_tracker.ino in Arduino IDE, select the board and port, and upload. Open Serial Monitor at 9600 baud to view sensor values. Tune the deadband, light threshold, motor speed, and pulse timings for the assembled mount. If it turns away from the brighter sensor, swap A0/A1 or reverse the motor leads.

The code averages sensor readings and moves in short pulses with a settling pause. It has not been tested on the physical hardware. Check the motor and driver requirements before connecting the motor supply.

## Source

Based on the project concept and component choices in the Semester III Automatic Solar Tracking System report. This repository contains an independently written Arduino adaptation.
