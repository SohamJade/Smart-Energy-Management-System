# IoT-Based Smart Energy Management System

## Project Overview

This project focuses on developing an IoT-based Smart
Energy Management System using an ESP32 microcontroller
for real-time electrical parameter monitoring and
power analysis.

The system uses voltage and current sensors to acquire
electrical measurements, processes the sampled data
using FreeRTOS-based multitasking, and transmits
monitoring data to the ThingSpeak cloud platform
using MQTT communication.

The system achieved less than 2% error in real-power
measurement compared with the reference measurement.

## Key Features

- Real-time voltage and current monitoring
- ESP32-based embedded system
- FreeRTOS-based multitasking
- Voltage sensing using ZMPT101B
- Current sensing using ACS712
- 1 kHz sensor sampling frequency
- Real-power measurement and calculation
- MQTT-based wireless communication
- ThingSpeak cloud integration
- 500 ms cloud update interval

## System Architecture

The following block diagram illustrates the overall
architecture of the Smart Energy Management System,
including sensor interfacing, ESP32-based processing,
FreeRTOS task management, and MQTT-based cloud
communication.

![System Block Diagram](Documentation/System_Architecture.png)

## Hardware Specifications

| Component | Specification |
|---|---|
| Microcontroller | ESP32 |
| Flash Memory | 4 MB |
| Voltage Sensor | ZMPT101B |
| Current Sensor | ACS712 |
| Operating System | FreeRTOS |
| Sampling Frequency | 1 kHz |
| Communication Protocol | MQTT |
| Cloud Platform | ThingSpeak |
| Update Interval | 500 ms |

## System Architecture

The system consists of the following major modules:

1. Voltage Sensing Module
2. Current Sensing Module
3. ESP32 Processing Unit
4. FreeRTOS Task Management
5. Real-Power Calculation
6. MQTT Communication
7. ThingSpeak Cloud Dashboard

The voltage and current sensors acquire electrical
parameters from the monitored system.

The ESP32 processes the sampled data and performs
power calculations. The processed measurements are
then transmitted to the ThingSpeak cloud platform
through MQTT for remote monitoring and analysis.

## Hardware Components

### 1. ESP32 Microcontroller

The ESP32 acts as the central processing unit.
It handles sensor data acquisition, calculations,
task management, and wireless communication.

### 2. ZMPT101B Voltage Sensor

Used for measuring AC voltage by providing a
corresponding analog output to the ESP32.

### 3. ACS712 Current Sensor

Used for measuring current through the monitored
electrical circuit.

## Software Implementation

### ESP32 Programming

The ESP32 firmware handles:

- Voltage and current data acquisition
- Analog signal sampling
- Electrical parameter calculations
- Sensor data processing
- Cloud data transmission

### FreeRTOS

FreeRTOS is used for multitasking and organizing
the firmware into independent tasks.

This helps separate sensor acquisition, data
processing, and communication operations.

### MQTT Communication

MQTT is used as the communication protocol for
transmitting processed energy monitoring data
to the ThingSpeak cloud platform.

The cloud update interval is configured to 500 ms.

## Power Measurement

The system uses sampled voltage and current values
to calculate electrical power.

For real-power measurement:

P = Average [v(t) × i(t)]

Where:

- P = Real Power (Watts)
- v(t) = Instantaneous Voltage
- i(t) = Instantaneous Current

The calculation uses corresponding voltage and
current samples to determine real power.

## Performance and Results

| Parameter | Result |
|---|---|
| Sampling Frequency | 1 kHz |
| Cloud Update Interval | 500 ms |
| Communication | MQTT |
| Cloud Platform | ThingSpeak |
| Real-Power Measurement Error | Less than 2% |

The measured real-power values showed less than
2% error compared with the reference measurement.

## Tools and Technologies

- Embedded C/C++
- ESP32
- FreeRTOS
- Arduino Development Environment
- ZMPT101B
- ACS712
- MQTT Protocol
- ThingSpeak
- IoT and Embedded Systems

## Project Applications

- Electrical energy monitoring
- Real-time power measurement
- Remote electrical parameter monitoring
- IoT-based energy management
- Smart electrical monitoring systems

## Future Scope

- Integration of additional electrical parameters
- Overload detection and protection
- Relay-based automatic load control
- LCD-based local monitoring
- Historical energy consumption analysis
- Enhanced cloud-based monitoring and reporting
