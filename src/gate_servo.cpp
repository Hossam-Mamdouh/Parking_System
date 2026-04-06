#include "gate_servo.h" // Own module header (public API declarations)
#include "config.h"     // Servo pin and angle constants
#include <Arduino.h>    // Core Arduino API: delay
#include <Servo.h>      // Arduino Servo library for PWM servo control

static Servo _servo; // Module-private Servo object controlling the barrier gate
static bool _isOpen = false; // Module-private flag tracking the current gate
                             // state (false = closed)

void gateServo_init() {
  _servo.attach(PIN_GATE_SERVO); // Bind the servo object to the PWM output pin
  _servo.write(SERVO_GATE_CLOSED_DEG); // Command servo to the closed angle
                                       // (90°) at power-on
  _isOpen = false; // Record that the gate starts in the closed state
  delay(15);       // Short settling delay so servo reaches the start position
}

void gateServo_open() {
  Serial.println("\nOpening the gate..."); // Log gate-open event to Serial
                                           // Monitor for debugging
  _servo.write(
      SERVO_GATE_OPEN_DEG); // Command servo to the fully open angle (180°)
  _isOpen = true;           // Update state flag to reflect the gate is now open
}

void gateServo_close() {
  Serial.println("\nClosing the gate..."); // Log gate-close event to Serial
                                           // Monitor for debugging
  _servo.write(
      SERVO_GATE_CLOSED_DEG); // Command servo back to the closed angle (90°)
  _isOpen = false; // Update state flag to reflect the gate is now closed
}
