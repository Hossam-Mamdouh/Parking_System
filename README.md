# Parking System

An Arduino Uno parking-lot monitor and entry barrier prototype. Four infrared (IR) sensors report parking-space occupancy, while a 16x2 I2C LCD displays the first available space or a full-lot message. A fifth IR sensor triggers a servo-operated barrier.

## Features

- Monitors four parking spaces; a LOW sensor reading means occupied.
- Displays the first empty space (S1-S4), or `Parking is FULL!`.
- Opens the barrier when the entry sensor is triggered, holds it open for five seconds, then closes it.
- Shows a welcome screen at startup and gate-opening/closing status on the LCD.
- Writes gate events to the serial monitor at 9600 baud.

## Hardware

| Component | Qty | Notes |
|---|---:|---|
| Arduino Uno | 1 | ATmega328P |
| IR obstacle sensor modules | 5 | Four for spaces and one for the gate |
| Servo motor | 1 | SG90 or compatible |
| 16x2 LCD with I2C backpack | 1 | Default I2C address: `0x3F` |
| Servo power supply | 1 | Use a supply suitable for the servo; connect its ground to Arduino GND |
| Breadboard and jumper wires | 1 set | For prototyping |

> **Power:** Do not power the servo from the Arduino 5 V pin. Use a suitable external supply and connect the supply ground to Arduino GND.

## Wiring

| Signal | Arduino pin | Connection / behavior |
|---|---|---|
| Space 1 IR output | D7 | `INPUT_PULLUP`; LOW = occupied |
| Space 2 IR output | D8 | `INPUT_PULLUP`; LOW = occupied |
| Space 3 IR output | D9 | `INPUT_PULLUP`; LOW = occupied |
| Space 4 IR output | D10 | `INPUT_PULLUP`; LOW = occupied |
| Entry IR output | D4 | `INPUT_PULLUP`; LOW triggers the gate |
| Servo signal | D3 | Servo control signal |
| LCD SDA | A4 | I2C data |
| LCD SCL | A5 | I2C clock |
| Sensor and LCD VCC | 5 V | Check each module's voltage requirements |
| Sensor, LCD, and servo-supply GND | GND | Share a common ground |

See the wiring diagrams in [`schematic/`](schematic/).

![Car parking system schematic](schematic/Car_Parking_System.jpg)

![Car parking system schematic, alternate view](<schematic/Car_Parking_System (2).jpg>)

## Build and upload

1. Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html), or install the PlatformIO IDE extension for Visual Studio Code.
2. Clone this repository and open its root directory as a PlatformIO project.
3. Build the firmware:

   ```sh
   pio run
   ```

   PlatformIO installs the dependencies declared in `platformio.ini` on the first build.

4. Connect an Arduino Uno and upload:

   ```sh
   pio run --target upload
   ```

   If PlatformIO does not select the correct serial port, specify it with `--upload-port`, for example `pio run --target upload --upload-port COM3`.

5. To view debug output, open the serial monitor:

   ```sh
   pio device monitor --baud 9600
   ```

## Operation

At startup, the LCD shows the welcome screen for one second. During normal operation, the firmware checks the four spaces, displays the first empty one or the full-lot message, waits one second, and then checks the entry sensor. If the entry sensor is triggered, the LCD shows the gate status while the servo opens to 180 degrees, remains open for five seconds, and closes to 90 degrees.

The controller uses blocking delays while updating the display and operating the gate. Space and entry sensors are not continuously monitored during those delays; this prototype is not a safety-rated barrier controller.

## Configuration

Update the constants in [`include/config.h`](include/config.h) to change:

- Sensor and servo pins.
- LCD I2C address (`LCD_I2C_ADDR`, default `0x3F`; some backpacks use `0x27`).
- Servo open and closed angles.
- Welcome-screen, gate-open, gate-close, and polling delays.

## Troubleshooting

| Symptom | Checks |
|---|---|
| LCD is blank or shows no text | Check power, SDA/SCL wiring, and `LCD_I2C_ADDR`. |
| A space is reported incorrectly | Check the sensor output pin and confirm that the sensor pulls its output LOW when it detects a car. |
| Servo jitters, resets the Uno, or does not move | Check the servo supply capacity, signal connection to D3, and shared ground. |
| Upload fails | Confirm the Uno is connected, select the correct upload port, and close any program using the serial port. |
| Build cannot find a library | Run `pio run` from the project root and check the dependency declarations in `platformio.ini`. |

## Project layout

```text
Parking_System/
├── platformio.ini
├── schematic/                  # Wiring diagrams
├── include/
│   ├── config.h                # Pins, LCD, servo angles, and timing
│   ├── ir_sensors.h
│   ├── gate_servo.h
│   ├── lcd_display.h
│   └── parking_controller.h
└── src/
    ├── main.cpp                # Arduino setup() and loop()
    ├── ir_sensors.cpp          # IR sensor setup and readings
    ├── gate_servo.cpp          # Servo barrier control
    ├── lcd_display.cpp         # LCD output
    └── parking_controller.cpp  # Parking and gate behavior
```

## Dependencies

Dependencies are managed by PlatformIO in `platformio.ini`:

- `LiquidCrystal_I2C` ^1.1.4
- `Servo` ^1.2.2

## License

This project is distributed under the [MIT License](LICENSE).
