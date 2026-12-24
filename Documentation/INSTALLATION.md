# Installation Guide

## Requirements

### Hardware
- ESP32 DevKit V1
- AI Thinker ESP32-CAM
- L298N motor driver
- Four DC motors
- HC-SR04 ultrasonic sensor
- PIR motion sensor
- SG90 servo motor
- Battery pack and voltage regulator
- Jumper wires

### Software
- Arduino IDE
- ESP32 board package
- ESP32Servo library

## Step 1: Download the Project

Download or clone this GitHub repository.

## Step 2: Install Arduino IDE

Install Arduino IDE and add ESP32 board support.

## Step 3: Install Libraries

Install the ESP32Servo library through the Arduino IDE Library Manager.

## Step 4: Configure Wi-Fi

Open the main ESP32 program and enter your own Wi-Fi network name and password.

Do not publish your private credentials.

## Step 5: Upload Main Code

Connect the ESP32 DevKit to your computer and upload the main program.

## Step 6: Upload Camera Code

Connect the ESP32-CAM to a suitable programmer and upload the camera program separately.

## Step 7: Start the Vehicle

Power the vehicle, connect your phone or computer to the same Wi-Fi network, and open the dashboard using the ESP32 IP address.

## Important

Check all wiring and power connections before switching on the vehicle. Use a suitable regulated supply for the electronics and motors.
