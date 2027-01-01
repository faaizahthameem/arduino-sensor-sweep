# 📡 Arduino Sensor Sweep

An ultrasonic sensor rides on a servo motor, sweeps side to side, and measures what is in front of it. The angle and distance show on an LCD and are sent to a computer.

```
+----------------+
|Angle: 90       |
|24 cm           |
+----------------+
```

## Parts

- Arduino Uno (or compatible)
- HC-SR04 ultrasonic sensor
- SG90 servo motor
- 16x2 LCD and a potentiometer for contrast

## Wiring

| Part | Connects to |
|---|---|
| Servo brown, red, orange | GND, 5V, 3 |
| Sensor VCC, GND | 5V, GND |
| Sensor TRIG, ECHO | 5, 6 |
| LCD VSS, RW, K | GND |
| LCD VDD, A | 5V |
| LCD V0 | Middle leg of the potentiometer |
| LCD RS, E | 7, 8 |
| LCD D4, D5, D6, D7 | 9, 10, 11, 12 |
| Potentiometer side legs | 5V and GND |

## Run it

1. Attach the sensor to the servo arm, with enough loose wire for it to turn.
2. Open `sensor_sweep/sensor_sweep.ino` in the Arduino IDE.
3. Choose your board and port under **Tools**.
4. Click **Upload**.
5. Open the Serial Monitor at 9600 baud to see the readings.

Each reading looks like `90,24`, which means 24 cm away at 90 degrees. A distance of `-1` means nothing was in range.

## How it works

The sensor sends out a burst of sound and times the echo. Sound travels about 0.0343 cm per microsecond, and the time covers the trip there and back, so:

`distance = time x 0.0343 / 2`

After each reading, the servo turns 3 degrees. It turns around at each end.

## Settings

| Change this | What it does |
|---|---|
| `LEFT`, `RIGHT` | How far it sweeps, in degrees |
| `STEP` | Degrees per move. Lower gives more detail |
| `WAIT` | Time between moves. Higher is slower |
