# Prototype Piezoelectric for Charging Li-Ion Batteries Demo (Educational Project)

## Project Overview
This project is an educational prototype demonstrating piezoelectric energy harvesting from mechanical footsteps. A piezoelectric array converts mechanical impact into electrical energy, which is rectified, smoothed, and routed to a TP4056 Li-ion charging module.

An Arduino-based monitoring system tracks step count and battery voltage, displaying real-time information on an LCD.


## Project Context
This prototype was developed as a commissioned educational demonstration project. The primary objective was to deliver a working hardware and software system within a limited timeframe.

Due to scope and schedule constraints, formal efficiency characterization and long-term performance measurements were not conducted. 


## System Architecture

### Energy Path

**Piezoelectric Array**
- Multiple piezoelectric discs configured in series/parallel to increase usable voltage and current.
- Generates high-voltage, low-current pulses during footstep impact.

**Bridge Rectifier**
- Converts AC piezo output into pulsating DC.

**Smoothing Capacitor**
- Stores and smooths rectified voltage pulses before regulation.

**DC Regulation**
- Conditions voltage to meet TP4056 input requirements (~5V).

**TP4056 Li-ion Charging Module**
- Linear charger used for Li-ion battery charging.
- Designed for stable 5V input (USB-type supply).

**Li-ion Battery**
- Stores harvested energy.

### Monitoring Path

**Arduino Uno**
- Reads battery voltage via ADC (voltage divider).
- Detects step events via analog threshold detection.
- Controls system state logic (Idle / Active).

**16x4 LCD Display**
**Displays:**
- Step count
- Volts generated per step
- Battery voltage and percent
- Status of the piezo (Idle / Active)

### LED Indicator
- Indicates step detection or system activity state.


## Features:
- Step detection using analog thresholding
- Battery voltage monitoring via ADC
- LCD real-time display
- LED step sensing
- Educational demonstration of piezo-to-battery energy flow


## Limitations
- No Maximum Power Point Tracking (MPPT)
- TP4056 is not optimized for pulsed/low-current energy harvesting
- No quantified efficiency measurements
- Demo-level prototype only
- Requires repeated mechanical input to accumulate noticeable charge
- Charging performance depends heavily on piezo configuration and input conditioning


## What I Learned
- Practical ADC calibration and voltage divider 
- Handling noisy analog signals from piezo sensors
- Implementing threshold-based event detection
- Enhanced hardware-software integration knowledge
- Applied power electronics fundamentals (rectification, filtering, regulation)
- Limitations of linear charging ICs in energy harvesting systems

