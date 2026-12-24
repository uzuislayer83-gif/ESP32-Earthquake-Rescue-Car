# Hardware and Connections

## Main Controller

ESP32 DevKit V1 is used as the main controller. It handles motor movement, sensor readings, and the web dashboard.

## Camera

The AI Thinker ESP32-CAM provides visual monitoring through Wi-Fi.

## Motor System

The L298N motor driver controls four TT DC motors attached to the 4WD chassis.

## Sensors

- HC-SR04: Measures the distance to nearby objects.
- PIR: Detects movement.
- SG90: Controls the vertical camera angle.

## Power System

The project uses two 18650 lithium-ion cells as its power source.

An LM2596 buck converter is used to regulate voltage for the electronics.

The motor supply and regulated electronics supply must be connected according to the wiring diagram and component voltage limits.

## Wiring Diagrams

See the following diagrams:

- Main Wiring Diagram
- Power Distribution Diagram

## Safety Notes

- Check battery polarity before connecting.
- Do not short-circuit battery terminals.
- Check the voltage before connecting ESP32 boards.
- Ensure all required grounds are connected.
- Do not power motors directly from ESP32 GPIO pins.
- Use suitable voltage and current ratings for every component.

**Note:** Refer to the actual wiring diagrams and source code for exact GPIO connections.
