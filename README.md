# MQ ThermoCore V1

### Automated Temperature-Controlled Cooling System

**Developed by Mohammed Qadan | December 2026**

## Project Overview

ThermoCore is an ESP32-based automated thermal management prototype designed to monitor environmental temperature and humidity and activate a cooling fan in response to temperature changes.

The project combines embedded programming, electronic circuit integration, physical prototyping, digital simulation and experimental performance analysis using MATLAB.

## Physical Prototype

![ThermoCore Physical Prototype](images/Full%20Apparatus.png)

*Completed ThermoCore V1 prototype.*

[Front View](images/Front%20View.png) |
[Rear View](images/Rear%20View.png) |
[Top View](images/Top%20View.png)

## Key Features

- Real-time temperature and humidity monitoring
- Automatic cooling activation at 27°C
- Automatic cooling deactivation at 25°C
- Hysteresis-based temperature control
- Real-time OLED interface
- Sensor error detection and motor shutdown
- Independent motor driver circuit
- Digital circuit reconstruction and simulation
- Experimental comparison of passive and active cooling

## Hardware

| Component | Purpose |
|---|---|
| ESP32 | Embedded microcontroller |
| DHT11 | Temperature and humidity sensing |
| SSD1306 OLED | Real-time system display |
| L293D | DC motor control |
| DC motor and propeller | Active cooling |
| 10 kΩ resistor | Enable pull-down |
| Two breadboards | Circuit prototyping |
| External 5 V power supply | Motor driver power |

## System Operation

1. The DHT11 measures temperature and humidity.
2. The ESP32 processes the sensor readings.
3. When the temperature reaches 27°C, the motor driver activates the cooling fan.
4. When the temperature decreases to 25°C, the fan shuts off.
5. The OLED updates the temperature, humidity and cooling status every two seconds.

The two temperature thresholds provide hysteresis, preventing unnecessary switching near a single temperature setpoint.

## Experimental Performance

Two cooling experiments were conducted from an initial sensor temperature of 30°C, with measurements recorded every 15 seconds over a 120-second period.

| Performance metric | Passive cooling | Active cooling |
|---|---:|---:|
| Initial temperature | 30.0°C | 30.0°C |
| Final temperature | 23.3°C | 19.8°C |
| Temperature reduction | 6.7°C | 10.2°C |
| Average cooling rate | 0.0558°C/s | 0.0850°C/s |

Active cooling achieved a **52.2% greater temperature reduction** than passive cooling during these trials.

The results demonstrate the effectiveness of forced convection in accelerating sensor cooling under the tested conditions. These measurements represent an initial prototype experiment rather than a comprehensive thermal characterization.

### MATLAB Performance Analysis

![Cooling Performance Graph](matlab/ThermoCore_Cooling_Graph.png)

[View MATLAB Analysis Script](matlab/ThermoCore_Performance_Analysis.m)

## Digital Simulation

An interactive digital reconstruction of the electronic system was developed using TinkeredAI, including the breadboard assembly and electrical schematic.

[View Interactive Circuit Model](https://app.tinkered.ai/p/5257cc53-bcbf-4396-a6c3-446206deab07?view=circuit)

### 3D Circuit Reconstruction

![3D Circuit](hardware/Angled%20View%203D%20Circuit.png)

### Electrical Schematic

![Electrical Schematic](hardware/ThermoCore_Schematic.png)

[Top-Down Wiring View](hardware/Top%20View%203D%20Circuit.png) |
[Bill of Materials](hardware/bom.csv)

## Repository Structure

- `firmware/` : Final ESP32 firmware and individual component tests
- `hardware/` : Circuit diagrams, digital reconstruction and bill of materials
- `matlab/` : Experimental data, MATLAB analysis and performance graphs
- `images/` : Physical prototype photographs
- `docs/` : Supporting technical documentation

## Engineering Skills Developed

- Embedded systems programming
- Sensor integration
- Motor control
- Electronic circuit prototyping
- I2C communication
- Hysteresis-based control
- MATLAB data analysis
- Experimental testing
- Technical documentation
- Hardware troubleshooting

## Functional Demonstrations

- Automatic fan activation at elevated temperatures
- Automatic cooling shutoff after reaching the lower threshold

[View Demonstration Videos](https://github.com/mqonzen/MQ-ThermoCore/releases/tag/v1.0.0)

## Future Improvements

- PWM-based variable fan speed
- Data logging and wireless monitoring
- Custom PCB design
- Improved enclosure and airflow optimization
- Repeated cooling experiments for statistical validation

## Project Status

Version 1 completed: functional hardware prototype, integrated firmware, experimental testing and digital circuit simulation.