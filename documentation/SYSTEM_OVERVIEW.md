# System Overview

## Signal flow

```text
HC-SR04 ultrasonic sensor
          ↓ TRIG / ECHO
       Arduino UNO
          ├── 16×2 LCD status and distance
          ├── Green / red status LEDs
          ├── Buzzer proximity alert
          └── USB Serial at 9600 baud
                    ↓
             Browser Web Serial API
                    ↓
             HTML / CSS / JavaScript
                    ├── Live distance and state
                    ├── Radar-style visual display
                    ├── Timestamped detection log
                    └── CSV export
```

## Distance measurement

The HC-SR04 sends an ultrasonic pulse and measures the echo duration. The firmware calculates:

`distance_cm = echo_duration_us × 0.0343 / 2`

A timeout or a measurement beyond the sensor's configured range is treated as no object.

## Operating states

- **IDLE:** no valid object measurement; LCD displays ROBOTIX CLUB and buzzer is off.
- **WORKING:** object detected at or above the 20 cm firmware threshold; LCD shows distance and detection count, LEDs alternate and buzzer beeps with distance-dependent timing.
- **ALERT:** object detected closer than 20 cm; LCD displays an alert, red LED blinks rapidly and buzzer beeps rapidly.

## Serial data

Each line contains four comma-separated fields:

`elapsed_time_ms,distance_cm,detection_count,state`

For no object, distance is `NO_OBJECT` and state is `IDLE`.

## Scope

The provided code uses a fixed HC-SR04 sensor; it contains no servo motor or angle measurement. The web interface uses a radar-inspired visual style, but the hardware provides one-dimensional distance readings in the sensor's fixed direction.
