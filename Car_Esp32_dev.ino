
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ======================================
// WIFI SETTINGS
// ======================================

const char* ssid = "Your WIFI Name";
const char* password = "Your WIFI Password";

WebServer server(80);

void setupServer();

// ======================================
// MOTOR DRIVER L298N
// ======================================

#define ENA 25
#define IN1 27
#define IN2 14
#define IN3 32
#define IN4 33
#define ENB 26

// Motor speed: 0 - 255
int motorSpeed = 180;

// ======================================
// SENSORS
// ======================================

#define TRIG_PIN 5
#define ECHO_PIN 18
#define PIR_PIN 19

// ======================================
// SERVO
// ======================================

#define SERVO_PIN 13

Servo cameraServo;
int servoAngle = 90;

// ======================================
// ALERTS
// ======================================

#define BUZZER_PIN 23
#define GREEN_LED 16
#define RED_LED 17

// ======================================
// SAFETY SETTINGS
// ======================================

#define STOP_DISTANCE_CM 20

// PIR movement triggers automatic stop.
#define STOP_ON_PIR true

// ======================================
// VARIABLES
// ======================================

String currentMotion = "STOP";

float distanceCM = 0;
bool motionDetected = false;
bool obstacleDetected = false;
bool safetyTriggered = false;

unsigned long lastSensorRead = 0;

// ======================================
// MOTOR FUNCTIONS
// ======================================

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  currentMotion = "STOP";
}

void forward() {
  if (safetyTriggered) return;

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  currentMotion = "FORWARD";
}

void backward() {
  if (safetyTriggered) return;

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  currentMotion = "BACKWARD";
}

void left() {
  if (safetyTriggered) return;

  // Corrected: this pattern previously made the car turn right.
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  currentMotion = "LEFT";
}

void right() {
  if (safetyTriggered) return;

  // Corrected: this pattern previously made the car turn left.
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  currentMotion = "RIGHT";
}

// ======================================
// ULTRASONIC SENSOR
// ======================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// ======================================
// SENSOR MONITORING
// ======================================

void monitorSensors() {

  if (millis() - lastSensorRead < 150) {
    return;
  }

  lastSensorRead = millis();

  distanceCM = readDistance();

  motionDetected = digitalRead(PIR_PIN);

  obstacleDetected =
    (distanceCM > 0 &&
     distanceCM <= STOP_DISTANCE_CM);

  safetyTriggered =
    (STOP_ON_PIR && motionDetected) ||
    (obstacleDetected && currentMotion == "FORWARD");

  if (safetyTriggered) {
    stopMotors();
  }

  // LEDs
  if (motionDetected || obstacleDetected) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  // Buzzer
  digitalWrite(BUZZER_PIN,
    (motionDetected || obstacleDetected) ? HIGH : LOW);
}

// ======================================
// WIFI DASHBOARD
// ======================================

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Earthquake Rescue Car</title>

<style>

body {
  background: #101820;
  color: white;
  font-family: Arial, sans-serif;
  text-align: center;
  margin: 0;
  padding: 15px;
}

h1 {
  color: #00d4ff;
  font-size: 25px;
}

.card {
  background: #1c2935;
  padding: 18px;
  margin: 15px auto;
  border-radius: 15px;
  max-width: 900px;
  box-sizing: border-box;
}

button {
  background: #008cba;
  color: white;
  border: none;
  border-radius: 12px;
  padding: 18px;
  margin: 5px;
  font-size: 17px;
  min-width: 85px;
  cursor: pointer;
  touch-action: none;
  user-select: none;
}

button:active {
  background: #00d4ff;
}

.stop {
  background: #dc3545;
}

input {
  padding: 12px;
  width: 85%;
  max-width: 300px;
  border-radius: 8px;
  border: none;
  box-sizing: border-box;
}

.status {
  font-size: 15px;
  line-height: 2;
  overflow-wrap: anywhere;
}

img {
  width: 100%;
  max-width: 450px;
  border-radius: 12px;
}

/* Camera and sensor side-by-side */

.top-grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
  align-items: stretch;
  margin: 15px auto;
  max-width: 900px;
}

.top-grid .card {
  margin: 0;
  min-width: 0;
  padding: 12px;
}

.top-grid h2 {
  font-size: 18px;
}

.top-grid input {
  width: 100%;
}

.top-grid button {
  min-width: 0;
  padding: 12px 8px;
  font-size: 13px;
}

.top-grid img {
  width: 100%;
}

/* Movement pad and sliders share one compact row */

.control-grid {
  display: grid;
  grid-template-columns: 1.15fr 0.85fr;
  gap: 12px;
  align-items: stretch;
  max-width: 900px;
  margin: 15px auto;
}

.control-grid .card {
  margin: 0;
  min-width: 0;
  padding: 14px;
}

.control-grid h2 {
  font-size: 18px;
  margin-top: 4px;
}

.movement-buttons button {
  min-width: 68px;
  padding: 13px 9px;
  font-size: 14px;
  margin: 3px;
}

.slider-controls {
  display: flex;
  justify-content: space-evenly;
  align-items: center;
  gap: 12px;
  flex-wrap: nowrap;
}

.slider-column {
  display: flex;
  flex-direction: column;
  align-items: center;
  min-width: 0;
  flex: 1;
}

.slider-column h3 {
  font-size: 14px;
  margin: 5px 0;
}

.vertical-slider {
  writing-mode: vertical-lr;
  direction: rtl;
  width: 34px;
  height: 145px;
  padding: 0;
  margin: 8px auto;
  accent-color: #00d4ff;
  touch-action: pan-y;
}

.status-grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 9px 12px;
  text-align: left;
}

.status-item {
  min-width: 0;
  overflow-wrap: anywhere;
}

.status-item strong {
  display: block;
  font-size: 12px;
  color: #00d4ff;
  margin-top: 2px;
}

.slider-value {
  color: #00d4ff;
  font-size: 18px;
  font-weight: bold;
}

/* Small screens */

@media (max-width: 620px) {
  .top-grid,
  .control-grid {
    grid-template-columns: 1fr;
  }
}

@media (max-width: 380px) {
  body { padding: 8px; }
  .movement-buttons button {
    min-width: 58px;
    padding: 12px 6px;
    font-size: 12px;
  }
  .vertical-slider { height: 125px; }
}

</style>
</head>

<body>

<h1>🚑 Earthquake Rescue Car</h1>

<!-- CAMERA AND SENSOR MONITORING -->

<div class="top-grid">

  <div class="card">

    <h2>Live Camera</h2>

    <input
      id="camIP"
      type="text"
      placeholder="Enter ESP32-CAM IP address">

    <br><br>

    <button onclick="connectCamera()">
      Connect Camera
    </button>

    <br><br>

    <img
      id="camera"
      alt="Camera stream will appear here">

  </div>


  <div class="card">

    <h2>Sensor Monitoring</h2>

    <div class="status status-grid">
      <div class="status-item">Distance<strong><span id="distance">--</span> cm</strong></div>
      <div class="status-item">PIR<strong id="pir">--</strong></div>
      <div class="status-item">Obstacle<strong id="obstacle">--</strong></div>
      <div class="status-item">Car<strong id="car">STOP</strong></div>
      <div class="status-item">Safety<strong id="safety">NORMAL</strong></div>
    </div>

  </div>

</div>


<!-- MOVEMENT AND SLIDER CONTROLS -->

<div class="control-grid">

  <div class="card">
    <h2>Car Movement</h2>
    <div class="movement-buttons">
      <div>
        <button
          onpointerdown="move('F')"
          onpointerup="move('S')"
          onpointerleave="move('S')"
          onpointercancel="move('S')">
          ⬆ Forward
        </button>
      </div>
      <div>
        <button
          onpointerdown="move('L')"
          onpointerup="move('S')"
          onpointerleave="move('S')"
          onpointercancel="move('S')">
          ⬅ Left
        </button>
        <button class="stop" onclick="move('S')">STOP</button>
        <button
          onpointerdown="move('R')"
          onpointerup="move('S')"
          onpointerleave="move('S')"
          onpointercancel="move('S')">
          Right ➡
        </button>
      </div>
      <div>
        <button
          onpointerdown="move('B')"
          onpointerup="move('S')"
          onpointerleave="move('S')"
          onpointercancel="move('S')">
          ⬇ Backward
        </button>
      </div>
    </div>
  </div>

  <div class="card">
    <h2>Speed & Camera</h2>
    <div class="slider-controls">
      <div class="slider-column">
        <h3>Motor Speed</h3>
        <span class="slider-value"><span id="speedValue">180</span></span>
        <input
          class="vertical-slider"
          type="range"
          min="0"
          max="255"
          step="1"
          value="180"
          id="motorSpeed"
          aria-label="Motor speed"
          oninput="speedMove(this.value)">
        <span style="font-size:11px;color:#aaa">Slow / Fast</span>
      </div>

      <div class="slider-column">
        <h3>Camera Tilt</h3>
        <span class="slider-value"><span id="angle">90</span>°</span>
        <input
          class="vertical-slider"
          type="range"
          min="0"
          max="180"
          step="1"
          value="90"
          id="servo"
          aria-label="Camera tilt"
          oninput="servoMove(this.value)"
          onchange="snapSlider(this)">
        <span style="font-size:11px;color:#aaa">Down / Up</span>
      </div>
    </div>
    <p style="font-size:11px;color:#aaa;margin-bottom:0">
      Camera snaps to 45° / 90° / 135° when released nearby.
    </p>
  </div>

</div>

<script>

// CAR MOVEMENT

function move(direction) {
  fetch('/cmd?move=' + direction)
    .catch(error => console.log(error));
}


// MOTOR SPEED SLIDER (0-255 PWM)

function speedMove(speed) {
  const value = Number(speed);
  document.getElementById('speedValue').innerText = value;
  fetch('/speed?value=' + value)
    .catch(error => console.log(error));
}


// SERVO SNAP ANGLES

function getSnapAngle(angle) {

  const snapAngles = [45, 90, 135];

  for (let target of snapAngles) {

    if (Math.abs(angle - target) <= 5) {
      return target;
    }

  }

  return angle;
}


// SERVO SLIDER

function servoMove(angle) {

  let actualAngle = Number(angle);

  document.getElementById('angle').innerText =
    actualAngle;

  fetch('/servo?angle=' + actualAngle)
    .catch(error => console.log(error));

}


// SNAP SLIDER WHEN RELEASED

function snapSlider(slider) {

  let actualAngle = getSnapAngle(Number(slider.value));

  slider.value = actualAngle;

  document.getElementById('angle').innerText =
    actualAngle;

  fetch('/servo?angle=' + actualAngle)
    .catch(error => console.log(error));

}


// CONNECT ESP32-CAM

function connectCamera() {

  let ip = document.getElementById('camIP').value.trim();

  if (!ip) {
    alert('Please enter the ESP32-CAM IP address');
    return;
  }

  ip = ip.replace(/^https?:\/\//, '').replace(/\/$/, '');

  document.getElementById('camera').src =
    'http://' + ip + ':81/stream';

}


// SENSOR MONITORING

function updateStatus() {

  fetch('/status')

    .then(response => {
      if (!response.ok) {
        throw new Error('Status request failed');
      }
      return response.json();
    })

    .then(data => {

      document.getElementById('distance').innerText =
        data.distance;

      document.getElementById('pir').innerText =
        data.pir ? 'DETECTED' : 'CLEAR';

      document.getElementById('obstacle').innerText =
        data.obstacle ? 'DETECTED' : 'CLEAR';

      document.getElementById('car').innerText =
        data.car;

      document.getElementById('safety').innerText =
        data.safety ? 'STOP ACTIVATED' : 'NORMAL';

    })

    .catch(error => console.log(error));

}


// UPDATE SENSOR DATA EVERY 500ms

setInterval(updateStatus, 500);

updateStatus();

</script>

</body>
</html>

)rawliteral";



// ======================================
// WEB SERVER ROUTES
// ======================================

void setupServer() {

  // Main dashboard
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", webpage);
  });

  // Car movement commands
  server.on("/cmd", HTTP_GET, []() {

    if (!server.hasArg("move")) {
      server.send(400, "text/plain", "Missing move command");
      return;
    }

    String command = server.arg("move");

    if (command == "F") {
      forward();
    } else if (command == "B") {
      backward();
    } else if (command == "L") {
      left();
    } else if (command == "R") {
      right();
    } else if (command == "S") {
      stopMotors();
    } else {
      server.send(400, "text/plain", "Invalid move command");
      return;
    }

    server.send(200, "text/plain", "OK");
  });

  // Motor speed from dashboard vertical slider (0-255 PWM)
  server.on("/speed", HTTP_GET, []() {

    if (!server.hasArg("value")) {
      server.send(400, "text/plain", "Missing speed value");
      return;
    }

    motorSpeed = constrain(server.arg("value").toInt(), 0, 255);

    // Apply changes immediately if the car is currently moving.
    // Do not override a safety stop or re-enable stopped motors.
    if (currentMotion != "STOP" && !safetyTriggered) {
      analogWrite(ENA, motorSpeed);
      analogWrite(ENB, motorSpeed);
    }

    server.send(200, "text/plain", "OK");
  });

  // Camera servo angle
  server.on("/servo", HTTP_GET, []() {

    if (!server.hasArg("angle")) {
      server.send(400, "text/plain", "Missing angle");
      return;
    }

    servoAngle = constrain(server.arg("angle").toInt(), 0, 180);
    cameraServo.write(servoAngle);

    server.send(200, "text/plain", "OK");
  });

  // Sensor and safety status
  server.on("/status", HTTP_GET, []() {

    String json = "{";

    json += "\"distance\":";
    if (distanceCM < 0) {
      json += "\"No Echo\"";
    } else {
      json += String(distanceCM, 1);
    }

    json += ",\"pir\":";
    json += (motionDetected ? "true" : "false");

    json += ",\"obstacle\":";
    json += (obstacleDetected ? "true" : "false");

    json += ",\"car\":\"";
    json += currentMotion;
    json += "\"";

    json += ",\"safety\":";
    json += (safetyTriggered ? "true" : "false");

    json += "}";

    server.send(200, "application/json", json);
  });

  server.begin();
  Serial.println("Web server started.");
}

// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(PIR_PIN, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  stopMotors();

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // Servo setup
  cameraServo.setPeriodHertz(50);
  cameraServo.attach(SERVO_PIN, 500, 2400);
  cameraServo.write(90);

  // Wi-Fi
  WiFi.mode(WIFI_STA);
WiFi.setSleep(false);
WiFi.begin(ssid, password);

Serial.println("Connecting to UZI mobile hotspot...");

int attempts = 0;

while (WiFi.status() != WL_CONNECTED && attempts < 40) {
  delay(500);
  Serial.print(".");
  attempts++;
}

if (WiFi.status() == WL_CONNECTED) {

  Serial.println("\nHotspot Connected!");

  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

} else {

  Serial.println("\nHotspot connection failed!");
  Serial.println("Check hotspot name, password and 2.4GHz band.");

}

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Dashboard IP: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Dashboard unavailable until Wi-Fi connects.");
  }

  setupServer();

  Serial.println("Rescue Car System Ready!");

}

// ======================================
// MAIN LOOP
// ======================================

void loop() {

  server.handleClient();

  monitorSensors();

}
