# obstacle-avoiding-robot-arduino
An Arduino-based robot that detects obstacles with an ultrasonic sensor and steers around them on its own.

![Robot](robot.jpg)

## Components
- Arduino Uno
- HC-SR04 ultrasonic sensor
- L298N motor driver
- DC motors and wheels
- [Battery type]

## How it works
The HC-SR04 measures the distance ahead. When an obstacle is closer than [X] cm, the robot stops, turns [left/right] and continues forward. Motor direction and speed are controlled through the L298N.

## Pin connections
| Component | Arduino pin |
|---|---|
| HC-SR04 Trig | [pin] |
| HC-SR04 Echo | [pin] |
| L298N IN1-IN4 | [pins] |
| L298N ENA/ENB | [pins] |

![Circuit](circuit.jpg)

## Testing
- Tested at different distances and on [surface].


## Author
Aryansh Singh Dhakad
