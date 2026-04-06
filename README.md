# Parking System

Arduino Uno–based smart car parking monitor. Four IR slot sensors track which parking spaces are occupied; a 16×2 I2C LCD shows the first available slot or a "FULL" message. A servo-controlled barrier gate opens automatically when a car approaches the entry IR sensor and closes after a configurable timeout.

![Schematic](schematic/Car_Parking_System.jpg)
![Schematic](schematic/Car_Parking_System%20(2).jpg)

---

## Features

- Monitors 4 parking slots via IR sensors (LOW = occupied)
- Displays first available slot (S1–S4) on LCD
- Displays "Parking is FULL!" when all four slots are taken
- Servo-controlled barrier gate opens when entry sensor is triggered
- Gate auto-closes after 5 s
- Serial debug output at 9600 baud

---

## Hardware

| Component | Qty | Notes |
|---|---|---|
| Arduino Uno | 1 | ATmega328P, 5 V |
| IR obstacle sensor module | 5 | 4 for slots, 1 for entry gate |
| Servo motor | 1 | SG90 or compatible |
| 16×2 LCD with I2C backpack | 1 | I2C address 0x3F |
| 9 V battery + connector | 1 | Powers the Uno via barrel jack |
| Breadboard + jumper wires | 1 set | |

---

## Wiring / Pinout

| Signal | Arduino Pin | Notes |
|---|---|---|
| IR Slot 1 OUT | D7 | INPUT_PULLUP; LOW = car present |
| IR Slot 2 OUT | D8 | INPUT_PULLUP; LOW = car present |
| IR Slot 3 OUT | D9 | INPUT_PULLUP; LOW = car present |
| IR Slot 4 OUT | D10 | INPUT_PULLUP; LOW = car present |
| IR Entry OUT | D4 | INPUT_PULLUP; LOW = car at gate |
| Servo signal | D3 | PWM control |
| LCD SDA | A4 | I2C data |
| LCD SCL | A5 | I2C clock |
| All VCC | 5 V | |
| All GND | GND | Common ground |

---

## Software Dependencies

| Library | Version | Purpose |
|---|---|---|
| LiquidCrystal_I2C | ^1.1.4 | I2C LCD driver |
| Servo | ^1.2.2 | Servo motor control |

Declared in `platformio.ini` — downloaded automatically on first build.

---

## Build & Upload

```bash
# Build
pio run

# Upload to Arduino Uno
pio run --target upload

# Serial monitor (9600 baud)
pio device monitor --baud 9600
```

---

## Usage

1. Wire the hardware per the pinout table above.
2. Build and upload the firmware.
3. On power-on the LCD shows **Car Parking System** for 1 s, then enters normal operation.
4. **Normal**: LCD shows which slot (S1–S4) is free. If all slots are full, it shows **Parking is FULL!**
5. **Gate trigger**: When a car breaks the entry beam (D4), the LCD shows **Opening…**, the servo swings to 180°, waits 5 s, then returns to 90° and shows **Closing…**

> **Change the detection threshold:** Adjust `STANDARD_AIR_THRESHOLD` → not applicable here; to extend gate open time change `GATE_OPEN_DURATION_MS` in `include/config.h`.
> **Different LCD address:** Change `LCD_I2C_ADDR` in `include/config.h` (common alternatives: `0x27`).

---

## File Structure

```
Parking_System/
├── platformio.ini
├── README.md
├── photos/                 ← add device photos here
│   └── .gitkeep
├── schematic/              ← add schematic files here
│   └── .gitkeep
├── include/
│   ├── config.h            ← pin assignments, servo angles, timing constants
│   ├── ir_sensors.h
│   ├── gate_servo.h
│   ├── lcd_display.h
│   └── parking_controller.h
└── src/
    ├── main.cpp            ← setup() / loop() orchestration only
    ├── ir_sensors.cpp      ← slot + entry IR sensor reads
    ├── gate_servo.cpp      ← servo barrier gate control
    ├── lcd_display.cpp     ← 16×2 I2C LCD driver
    └── parking_controller.cpp ← business logic: sensor→LCD→gate
```

---

## License

MIT © 2026
