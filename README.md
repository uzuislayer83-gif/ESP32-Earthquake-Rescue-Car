# ESP32 Earthquake Rescue Car 🚗

An ESP32-based 4WD rescue robot designed to explore narrow and hard-to-reach areas. The project uses a camera, motion detection, and obstacle detection to support remote monitoring and rescue operations.

## 📸 Project Preview
**Rescue Car**
![Rescue Car](Car.png)
**Web Dashboard**
![Web Dashboard](Dashboard.png)
**Wiring & power**
![Wiring & power](Wiring_&_Power_Distribution_Diagram.png)

## 🚀 Features

- **Wi-Fi Remote Control:** Control the vehicle through a web-based dashboard.
- **Live Camera:** View surroundings using the ESP32-CAM.
- **Obstacle Detection:** HC-SR04 ultrasonic sensor measures nearby objects.
- **Motion Detection:** PIR sensor detects movement.
- **Camera Position Control:** SG90 servo provides vertical camera movement.
- **4WD Movement:** Four DC motors provide movement in different directions.
- **Real-Time Monitoring:** View sensor information through the dashboard.

## 🛠️ Components Used

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| ESP32-CAM (AI Thinker) | Live video streaming |
| L298N Motor Driver | Motor control |
| 4× TT DC Motors | Vehicle movement |
| HC-SR04 | Distance measurement |
| PIR Sensor | Motion detection |
| SG90 Servo | Camera vertical movement |
| 2× 18650 Batteries | Power supply |
| LM2596 Buck Converter | Voltage regulation |
| 4WD Chassis | Vehicle body |

## 💻 Software and Tools

- Arduino IDE
- ESP32 Board Package
- ESP32Servo Library
- HTML, CSS and JavaScript
- Wi-Fi Web Server

## 📂 Repository Structure

```text
ESP32-Earthquake-Rescue-Car/
│
├── Car_Esp32_dev.ino
├── Cam.ino
├── Car.png
├── Dashboard.png
├── README.md
├── LICENSE
└── .gitignore
```

## ⚙️ How It Works

1. The ESP32 DevKit controls the vehicle and reads sensor data.
2. The ultrasonic sensor measures the distance to nearby obstacles.
3. The PIR sensor detects movement.
4. The ESP32-CAM provides a live camera view.
5. The L298N motor driver controls the four motors.
6. A web dashboard allows remote vehicle control and sensor monitoring.

## 🔌 Getting Started

1. Install the Arduino IDE.
2. Install the ESP32 board package.
3. Download or clone this repository.
4. Open `Car_Esp32_dev.ino` in Arduino IDE.
5. Install the required libraries.
6. Configure your Wi-Fi credentials.
7. Select the correct ESP32 board and COM port.
8. Upload the code to the ESP32 DevKit.
9. Upload the camera code to the ESP32-CAM separately.
10. Connect to the dashboard using the ESP32's IP address.

**Note:** Check the wiring diagrams and configure the correct Wi-Fi credentials before uploading.

## 🎯 Project Goals

The goal is to develop an affordable robotic vehicle that can explore areas that may be difficult or unsafe for humans to access.

This project also provides a practical learning platform for students and hobbyists interested in robotics, embedded systems, and IoT.

## 🔮 Future Improvements

- Automated obstacle avoidance
- Improved movement detection
- Better camera monitoring
- Improved power management
- More intelligent navigation
- Additional environmental sensors

## 🤝 Contributions

Suggestions, improvements, and contributions are welcome. Feel free to fork this repository and develop your own version.

## 📜 License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

---

**Developed as an educational robotics and IoT project.**
