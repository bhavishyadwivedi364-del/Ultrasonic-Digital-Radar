# Wiring Reference

This pin map follows the supplied Arduino sketch.

| Component | Module pin | Arduino UNO |
|---|---|---|
| LCD | RS | D12 |
| LCD | E | D11 |
| LCD | D4 | D5 |
| LCD | D5 | D4 |
| LCD | D6 | D3 |
| LCD | D7 | D2 |
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D10 |
| Green LED | Anode through resistor | D6 |
| Red LED | Anode through resistor | D7 |
| Buzzer | Signal | D8 |
| All modules | GND | Common GND |

## LCD power connections

- LCD VSS to GND
- LCD VDD to 5 V
- LCD RW to GND
- LCD VO to the wiper of a 10 kΩ contrast potentiometer (outer terminals to 5 V and GND)

## Sensor and indicators

- HC-SR04 VCC to 5 V and GND to GND.
- Connect each LED cathode to GND through a suitable current-limiting resistor (typically 220–330 Ω).
- Connect the buzzer according to its type and current rating. If it draws more current than an Arduino GPIO can safely supply, use a transistor driver.

All grounds must be common. Confirm the module pin labels before applying power.
