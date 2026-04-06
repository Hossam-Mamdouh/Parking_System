#pragma once // Prevent multiple inclusions of this header

// ── Pin Assignments ────────────────────────────────────────────────
#define PIN_IR_SLOT_1                                                          \
  7 // IR sensor for parking slot 1 → digital pin 7 (INPUT_PULLUP, LOW =
    // occupied)
#define PIN_IR_SLOT_2                                                          \
  8 // IR sensor for parking slot 2 → digital pin 8 (INPUT_PULLUP, LOW =
    // occupied)
#define PIN_IR_SLOT_3                                                          \
  9 // IR sensor for parking slot 3 → digital pin 9 (INPUT_PULLUP, LOW =
    // occupied)
#define PIN_IR_SLOT_4                                                          \
  10 // IR sensor for parking slot 4 → digital pin 10 (INPUT_PULLUP, LOW =
     // occupied)
#define PIN_IR_ENTRY                                                           \
  4 // Entry/exit IR sensor that triggers the barrier gate → digital pin 4
#define PIN_GATE_SERVO                                                         \
  3 // PWM signal line for the barrier gate servo motor → digital pin 3

// ── I2C LCD ───────────────────────────────────────────────────────
#define LCD_I2C_ADDR 0x3F // I2C address of the PCF8574-based LCD backpack
#define LCD_COLS 16       // Number of character columns on the 16×2 LCD
#define LCD_ROWS 2        // Number of rows on the 16×2 LCD

// ── Servo Angles ──────────────────────────────────────────────────
#define SERVO_GATE_CLOSED_DEG                                                  \
  90 // Servo angle for barrier gate in the closed position (blocking)
#define SERVO_GATE_OPEN_DEG                                                    \
  180 // Servo angle for barrier gate in the fully open position

// ── Parking Constants ─────────────────────────────────────────────
#define NUM_SLOTS 4 // Total number of monitored parking slots

// ── Timing (milliseconds) ─────────────────────────────────────────
#define WELCOME_DELAY_MS                                                       \
  1000UL // Duration the splash/welcome screen is shown at startup
#define GATE_OPEN_DURATION_MS                                                  \
  5000UL // How long the gate stays open before auto-closing
#define GATE_CLOSE_DELAY_MS                                                    \
  1000UL                     // Settling delay after the gate finishes closing
#define LOOP_DELAY_MS 1000UL // Pause at the end of each main-loop iteration
