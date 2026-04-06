#pragma once // Prevent multiple inclusions of this header

// Attach the servo to its PWM pin and move the gate to the closed position
void gateServo_init();

// Sweep the barrier gate from closed (90°) to open (180°), update state flag
void gateServo_open();

// Sweep the barrier gate from open (180°) back to closed (90°), update state
// flag
void gateServo_close();
