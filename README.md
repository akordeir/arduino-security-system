# Arduino Security System

A small home security system built on an Arduino Uno. A button acts as a door or window sensor. When it is tripped, the buzzer starts beeping and the LCD asks for a 4-digit passcode, which is entered with an IR remote.

Built by Abdalla Kordeir and Hayden Koh as the free lab project for EE 1850 at Iowa State University, Fall 2026.

<img src="images/full-build.jpg" width="500" alt="Full build">

## Demo

| Access granted | Wrong passcode |
|---|---|
| <img src="images/access-granted.jpg" width="350"> | <img src="images/wrong-passcode.jpg" width="350"> |

| RGB LED and buzzer | Green LED on correct passcode |
|---|---|
| <img src="images/rgb-led-and-buzzer.jpg" width="350"> | <img src="images/green-led.jpg" width="350"> |

## How it works

The code is a state machine. One variable, `cases`, holds the current state, and a `switch` in `loop()` runs only the code for that state.

| State | What triggers it | LCD | RGB LED | Buzzer |
|---|---|---|---|---|
| 0 Armed | Power on, or 2 seconds after a correct passcode | `SECURITY ARMED` | Off | Off |
| 4 Enter pin | Button pressed (door or window opened) | `Enter Pin:` and the digits typed so far | Off | Beeps every 500 ms |
| 2 Correct | Passcode matches | `Access Granted!` | Green | Off, then back to Armed |
| 1 Wrong | First wrong passcode | `Wrong Passcode` | Warning color | Beeps every 250 ms |
| 3 Wrong again | Second wrong passcode | `Wrong Passcode` | Red | On constantly |

The passcode is set in the code as `{1,1,1,1}`. Digits are stored in a `std::vector`, and once 4 digits are in, `checkPins()` compares them to the passcode.

The buzzer beeps using `millis()` instead of `delay()`, so the Arduino can keep reading the remote while the buzzer is going.

## Parts

- Arduino Uno
- 16x2 LCD with a potentiometer for contrast
- IR receiver and remote
- RGB LED with resistors
- Buzzer
- Push button
- Breadboard and jumper wires

## Wiring

| Part | Arduino pin |
|---|---|
| LCD RS | 2 |
| LCD E | 12 |
| LCD D4, D5, D6, D7 | 11, 10, 9, 8 |
| IR receiver signal | 7 |
| Buzzer | 6 |
| RGB LED red | 3 |
| RGB LED green | 4 |
| RGB LED blue | 5 |
| Button | 13, other leg to GND (uses `INPUT_PULLUP`) |

## IR remote codes

These are the command values our remote sends for each number button. A different remote may send different values.

| Button | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| Command | 22 | 12 | 24 | 94 | 8 | 28 | 90 | 66 | 82 | 74 |

## Running it

1. Open `security_system/security_system.ino` in the Arduino IDE.
2. Install these libraries from the Library Manager: `LiquidCrystal`, `IRremote` and `ArduinoSTL`.
3. Wire the circuit using the table above.
4. Upload to the Uno. The Serial Monitor at 9600 baud shows the digits as they are entered.
