# ESP32 Earthquake Rescue Car 🚗

An ESP32-based 4WD rescue robot designed to explore narrow and hard-to-reach areas. The project uses a camera, motion detection, and obstacle detection to support remote monitoring and rescue operations.

## 📸 Project Preview
### Rescue Vehicle
![Rescue Car](Images/Car.png)
### Web Dashboard
![Web Dashboard](Images/Dashboard.png)
### Wiring & power
![Wiring & power](Circuit-Diagram/Wiring_Power_Diagram.png)

## 🚀 Features

- Wi-Fi-based remote vehicle control.
- Live video streaming using ESP32-CAM.
- Obstacle detection using HC-SR04.
- Motion detection using PIR sensor.
- Vertical camera movement using SG90 servo.
- Four-wheel drive motor control.
- Web dashboard with sensor monitoring.
- Adjustable motor speed and camera position.

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| AI Thinker ESP32-CAM | Camera and video |
| L298N | Motor driver |
| 4× TT DC Motors | Vehicle movement |
| HC-SR04 | Distance measurement |
| PIR Sensor | Motion detection |
| SG90 Servo | Camera movement |
| 2× 18650 Batteries | Power source |
| LM2596 | Voltage regulation |
| 4WD Chassis | Vehicle body |

## 💻 Software Used

- Arduino IDE
- ESP32 Arduino Core
- ESP32Servo Library
- HTML
- CSS
- JavaScript

## ⚙️ How It Works

The ESP32 DevKit acts as the main controller. It receives commands from a web dashboard and controls the vehicle's motors.

The ultrasonic sensor measures nearby obstacles, while the PIR sensor detects movement. The ESP32-CAM provides a live view of the surroundings.

Users can control the vehicle and monitor sensor information through a Wi-Fi-connected dashboard.

## 📂 Project Structure

- `ESP32-Code/` – Main vehicle controller.
- `ESP32-CAM/` – Camera program.
- `Images/` – Project photos and dashboard.
- `Circuit-Diagram/` – Wiring and power diagrams.
- `Documentation/` – Setup guides and project report.

## 🔧 Installation

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Download this repository.
4. Open the main ESP32 program.
5. Install the required libraries.
6. Enter your own Wi-Fi credentials.
7. Select the correct ESP32 board and COM port.
8. Upload the main program.
9. Upload the camera program to the ESP32-CAM separately.
10. Connect to the dashboard using the ESP32 IP address.

See the Documentation folder for more details.

## 🎯 Project Goal

The goal is to develop an affordable robotic vehicle that can explore spaces that may be difficult or unsafe for people to enter.

This project is also intended to help students and hobbyists learn about ESP32, robotics, electronics, and IoT.

## 🔮 Future Improvements

- Automatic obstacle avoidance.
- Improved movement detection.
- Better camera monitoring.
- More reliable power management.
- Intelligent navigation.
- Additional sensors.

## 🤝 Contributions

Contributions, suggestions, and improvements are welcome.

Feel free to fork the project and create your own version.

## 📜 License

This project is licensed under the MIT License.

See the LICENSE file for details.

---

**Built as an educational robotics and IoT project.**
