# Garage Door Automation

An Arduino Uno garage door controller simulated on Wokwi. Press OPEN and the servo slowly opens the door to 90 degrees with the green LED on. Press CLOSE and it slowly closes back to 0 degrees with the red LED on.

Live simulation: https://wokwi.com/projects/482479272230944769

## Components

- Arduino Uno
- Servo motor
- Green pushbutton (OPEN)
- Red pushbutton (CLOSE)
- Green LED with 220 ohm resistor
- Red LED with 220 ohm resistor

## Pin connections

| Component | Arduino pin |
|---|---|
| Servo PWM | 9 |
| OPEN button | 2 |
| CLOSE button | 3 |
| Green LED | 12 |
| Red LED | 13 |
| Servo power | 5V / GND |

Buttons use `INPUT_PULLUP`, so a pressed button reads `LOW`.

## How to run

1. Open the Wokwi simulation link above.
2. Install the Servo library if prompted.
3. Click the green play button.
4. Click OPEN to open the door, CLOSE to close it.

## Files

- `sketch.ino` — Arduino code
- `diagram.json` — Wokwi circuit diagram
- `libraries.txt` — Wokwi library dependencies
