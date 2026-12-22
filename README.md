# Mini Solar Power Tracking System

An Arduino-based model that turns two small solar panels toward the light.
Team project for the Electronic Physics course at the Egyptian Chinese University (ECU).

![The finished project](project.png)

## How it works

1. **Sense:** four LDR sensors read the light from four sides.
2. **Compare:** the Arduino compares top with bottom and left with right.
3. **Move:** two servo motors turn the panel toward the stronger side.
4. **Night mode:** in the dark, the panel slowly returns to its rest position.

The LCD shows the current mode, both servo angles and the light value.

## Components

- Arduino UNO
- 2 × SG90 servo motors
- 4 × LDR light sensors
- 4 × 10k resistors
- 2 × solar panels
- 16×2 I2C LCD
- 2 × 3.7V Li-ion batteries
- Power switch
- Mini breadboard and jumper wires
- 3D printed parts: rotating base, LDR holder, U-shaped bracket, servo housing

## Acknowledgements

Supervised by Dr. Mostafa Elhoshy, with teaching assistant Eng. Toqa Hamdy.
