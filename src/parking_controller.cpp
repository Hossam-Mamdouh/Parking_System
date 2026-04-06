#include "parking_controller.h" // Own module header (public API declarations)
#include "config.h"             // Timing constants and NUM_SLOTS
#include "gate_servo.h"         // Gate open/close control
#include "ir_sensors.h"         // Slot and entry IR sensor reads
#include "lcd_display.h"        // LCD status output functions
#include <Arduino.h>            // Core Arduino API: delay, Serial

void parkingController_init() {
  Serial.begin(9600); // Open Serial at 9600 baud for debug output (matches
                      // original sketch)
  irSensors_init();   // Configure all IR sensor pins as INPUT_PULLUP
  gateServo_init();   // Attach servo and position gate to closed
  lcdDisplay_init();  // Initialise LCD and show welcome splash for
                      // WELCOME_DELAY_MS
}

void parkingController_update() {
  uint8_t s1 = 0, s2 = 0, s3 = 0,
          s4 = 0; // Slot occupancy flags: 0 = empty, 1 = occupied
  irSensors_readSlots(&s1, &s2, &s3,
                      &s4); // Populate occupancy flags from sensor readings
  uint8_t total =
      s1 + s2 + s3 + s4; // Sum occupied slots; 4 means lot is completely full

  if (total <
      NUM_SLOTS) { // At least one slot is available — find and display it
    uint8_t emptySlot = (s1 == 0) ? 1 : // Check slot 1 first
                            (s2 == 0) ? 2
                                      : // Then slot 2
                            (s3 == 0) ? 3
                                      :  // Then slot 3
                            4;           // Otherwise slot 4 must be empty
    lcdDisplay_showEmptySlot(emptySlot); // Tell the driver which slot is free
  } else {                 // All four slots are occupied — show FULL message
    lcdDisplay_showFull(); // Display the parking-full warning on the LCD
  }

  delay(LOOP_DELAY_MS); // Hold the status display for 1 second before checking
                        // the entry sensor

  if (irSensors_isEntryTriggered()) { // A car broke the entry beam — open the
                                      // barrier gate
    lcdDisplay_showGateOpening();     // Notify driver that the gate is opening
    gateServo_open();             // Command servo to the open position (180°)
    delay(GATE_OPEN_DURATION_MS); // Keep gate open long enough for the car to
                                  // pass through
    lcdDisplay_showGateClosing(); // Notify driver that the gate is closing
    gateServo_close(); // Command servo back to the closed position (90°)
    delay(GATE_CLOSE_DELAY_MS); // Short settling delay after gate closes before
                                // next loop
  }
}
