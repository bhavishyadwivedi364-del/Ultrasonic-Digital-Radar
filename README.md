# Ultrasonic Digital Radar / Object Detection System

An Arduino UNO-based ultrasonic object detection and proximity-alert system using an HC-SR04 sensor, 16×2 LCD, two status LEDs and a buzzer. Distance readings are transmitted over USB serial to a browser dashboard using the Web Serial API.

## Features

- Real-time distance measurement with HC-SR04
- Three operating states: IDLE, WORKING and ALERT
- 16×2 LCD startup message: ROBOTIX CLUB
- Alternating green/red LEDs in idle and working states
- Rapid red LED blinking during alert
- Distance-dependent buzzer beeping
- Detection counter in firmware
- Browser dashboard with live distance, status, timestamped log and CSV export
- Adjustable dashboard alert threshold (firmware alert threshold is 20 cm)

> **Hardware clarification:** The supplied firmware has no servo motor and does not measure angle. This is a fixed-direction ultrasonic distance monitor, not a mechanically scanning 180° radar or LiDAR. The dashboard's radar-style graphic is a visual presentation of the live distance, not an angular map.

## Repository structure

```text
Ultrasonic-Digital-Radar/
├── firmware/
│   └── Arduino_UNO/
│       └── Ultrasonic_Digital_Radar.ino
├── dashboard/
│   └── index.html
├── documentation/
│   ├── WIRING.md
│   └── SYSTEM_OVERVIEW.md
├── media/
│   ├── hardware/
│   └── screenshots/
├── .gitignore
└── README.md
```

## Hardware

- Arduino UNO
- HC-SR04 ultrasonic sensor
- 16×2 LCD (parallel interface)
- Green LED and red LED with current-limiting resistors
- Buzzer
- Breadboard and jumper wires

## Pin connections

| Component | Arduino UNO pin |
|---|---:|
| LCD RS | 12 |
| LCD Enable | 11 |
| LCD D4, D5, D6, D7 | 5, 4, 3, 2 |
| HC-SR04 TRIG | 9 |
| HC-SR04 ECHO | 10 |
| Green LED | 6 |
| Red LED | 7 |
| Buzzer | 8 |

See [`documentation/WIRING.md`](documentation/WIRING.md).

## Software

- Arduino IDE
- `LiquidCrystal` library (included with standard Arduino AVR environment)
- Chromium-based browser with Web Serial API support (for example, Chrome or Edge)

## Getting started

1. Connect the components according to `documentation/WIRING.md`.
2. Open `firmware/Arduino_UNO/Ultrasonic_Digital_Radar.ino` in Arduino IDE.
3. Select **Arduino UNO** and the correct serial port.
4. Upload the sketch.
5. Close Arduino IDE Serial Monitor so the browser can access the serial port.
6. Open `dashboard/index.html` in Chrome or Edge. If Web Serial is unavailable from a local file, serve the folder from `localhost`.
7. Click **Connect to Arduino** and select the UNO's serial port.

## Serial protocol

The firmware sends one CSV row per measurement at **9600 baud**:

```text
elapsed_time_ms,distance_cm,detection_count,ALERT
```

For no detected object:

```text
elapsed_time_ms,NO_OBJECT,0,IDLE
```

The dashboard parser is aligned with this exact four-field format.

## Alert threshold

The firmware's `alertThreshold` is set to `20.0 cm`. The browser dashboard has its own adjustable threshold for its visual alert display. Changing the dashboard slider does not currently change the Arduino firmware threshold.

## Safety and validation

- Use current-limiting resistors with both LEDs.
- Ensure all modules share a common ground.
- Do not short 5 V and GND.
- Ultrasonic readings can be unreliable on soft, angled or very narrow objects.
- The sketch and dashboard are packaged from the code supplied for this project, but have not been compiled or physically tested in this session. Verify operation on your hardware.

## Media

Add actual project photographs to `media/hardware/` and genuine dashboard screenshots to `media/screenshots/`.


## Project Gallery

### Hardware Implementation

<p align="center">
  <img src="media/hardware/complete-project-demonstration.webp" alt="Complete Arduino ultrasonic detection prototype connected to the laptop dashboard" width="80%">
</p>
<p align="center"><em>Complete prototype demonstration with the Arduino-based sensor circuit and live laptop interface.</em></p>

<p align="center">
  <img src="media/hardware/lcd-and-led-hardware.webp" alt="16x2 LCD and indicator LED wiring on the prototype" width="80%">
</p>
<p align="center"><em>Hardware close-up showing the 16×2 LCD and indicator LED wiring.</em></p>

### Dashboard Interface

<p align="center">
  <img src="media/screenshots/dashboard-normal-monitoring.webp" alt="Ultrasonic radar dashboard during normal distance monitoring" width="80%">
</p>
<p align="center"><em>Dashboard in normal monitoring mode, displaying the radar-style visualization and distance history.</em></p>

<p align="center">
  <img src="media/screenshots/dashboard-alert-state.webp" alt="Ultrasonic radar dashboard showing an object-too-close alert" width="80%">
</p>
<p align="center"><em>Dashboard alert state when a nearby object is detected.</em></p>
