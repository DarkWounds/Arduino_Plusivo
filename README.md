# Arduino experiments (Plusivo kit)

Arduino sketches from when I was learning with the Plusivo electronics kit: LEDs, buttons, sensors, DC motors, IR remote control and 7-segment displays.

Many of them start from the examples in the official Plusivo manual, which I worked through and changed. Others are practice on problems from past editions of the D'AIA contest, which I also took part in.

## Highlights

- **Non-blocking timing**: most sketches use a small `Timer` class built on `millis()` instead of `delay()`, so several things can run at the same time (for example two LEDs blinking at different rates).
- **Signal filtering**: sensor readings are smoothed with a simple average over a buffer and with a moving (sliding-window) average.
- **Hysteresis**: the light-controlled LEDs switch on below 1.0 V and off above 1.5 V, so they don't flicker around a single threshold.
- **Hardware timer interrupts**: the 4-digit 7-segment display is multiplexed from a Timer1 interrupt, driven through a 74HC595 shift register.

## Sketches

**LEDs, buttons and buzzer** (`Basics/`)

| Sketch | What it does |
|---|---|
| `Led` | Blinks an LED once per second |
| `OneLedOneButtonFlick` | Pressing a button makes the LED flick in a timed on/off/on pattern (state machine with a timer) |
| `TwoLedParalelTimer` | Two LEDs blinking independently at different intervals, without `delay()` |
| `LedWith74HC595` | Lights 8 LEDs one by one through a 74HC595 shift register |
| `LedWithConsole` | Turn LEDs on from the Serial Monitor (type 0–7, `x` clears) |
| `BuzzerPitchTimer` | Plays a C major scale on a passive buzzer |

**Sensors** (`Sensors/`)

| Sketch | What it does |
|---|---|
| `AnalogProiect1Nou`, `SenzorTemperaturaTimer` | Thermistor temperature (Steinhart-Hart equation), averaged over one second and printed to Serial; the second one also skips invalid readings |
| `Photocell1Led17` | Turns an LED on when it gets dark (photoresistor) |
| `TestLedSenzorLumina` | Light sensor with moving average and hysteresis controlling two LEDs |
| `TiltSensorAndConsole` | Reads a tilt (ball) switch every 2 seconds and prints the state |
| `UltraSoundSensorTimer` | HC-SR04 ultrasonic distance; prints the distance when something is closer than 50 cm |

**Motors and IR** (`Motors_and_IR/`)

| Sketch | What it does |
|---|---|
| `DCMotorDelay12` | DC motor through an L293D-style driver: direction changes, fast/slow stop and PWM speed |
| `DCMotorRelayTimer13` | A button starts the motor through a relay for 2 seconds |
| `DCMotorRelayTransistor14` | IR remote control: button 1 starts the motor, button 0 stops it (relay) |
| `IRTimer` | Decodes the buttons of an IR remote and prints their names |

**7-segment display** (`Display/`)

| Sketch | What it does |
|---|---|
| `Digital4Number` | Shows a voltage read from A0 on a 4-digit display (Timer1 interrupt multiplexing) |
| `Digit4Termo` | Digital thermometer: the temperature shown on the 4-digit display |

**Tests, several parts combined** (`Tests/`)

| Sketch | What it does |
|---|---|
| `TestAnulTrecut` | Temperature (simple average) and light (moving average) read at the same time and printed every second |
| `TestAnulTrecutCompletFaraExtra` | The full version: LEDs react to the light level and a transistor output reacts to the temperature |
| `TestNr1` | Temperature with averaging on the 7-segment display; above 25 °C it starts a motor, with the speed set by a potentiometer |
| `TiltProiect2` | Tilt switch sampled into a buffer; every second the average decides between "tilted" and "stationary" |

## Run

1. Open a sketch folder in the **Arduino IDE** (the `.ino` file must stay in a folder with the same name).
2. Build the circuit for that sketch (pins are defined at the top of each file).
3. Upload and open the Serial Monitor at **9600 baud** where the sketch prints values.

## Third-party code

Some folders include copies of libraries by other authors, kept with their original notices:

- **IRremote** by Ken Shirriff (LGPL 2.1, see `LICENSE.txt`), in `IRTimer` and `DCMotorRelayTransistor14`
- **TimerOne** (original code by Jesse Tane and contributors), in `Digital4Number`, `Digit4Termo` and `TestNr1`
- **SR04** ultrasonic sensor library, in `UltraSoundSensorTimer`

## Tech

C/C++ (Arduino) · digital and analog I/O · PWM · hardware interrupts · shift registers · Serial communication
