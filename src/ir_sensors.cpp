#include "ir_sensors.h" // Own module header (public API declarations)
#include "config.h"     // Pin definitions for all IR sensors
#include <Arduino.h>    // Core Arduino API: pinMode, digitalRead

void irSensors_init() {
  // Enable internal pull-up on slot 1 sensor; LOW when
  // beam broken (car present)
  pinMode(PIN_IR_SLOT_1, INPUT_PULLUP);
  // Enable internal pull-up on slot 2 sensor; LOW when
  // beam broken (car present)
  pinMode(PIN_IR_SLOT_2, INPUT_PULLUP);
  // Enable internal pull-up on slot 3 sensor; LOW when
  // beam broken (car present)
  pinMode(PIN_IR_SLOT_3, INPUT_PULLUP);
  // Enable internal pull-up on slot 4 sensor; LOW when
  // beam broken (car present)
  pinMode(PIN_IR_SLOT_4, INPUT_PULLUP);
  // Enable internal pull-up on entry sensor; LOW when car approaches gate
  pinMode(PIN_IR_ENTRY, INPUT_PULLUP);
}

void irSensors_readSlots(uint8_t *s1, uint8_t *s2, uint8_t *s3, uint8_t *s4) {
  *s1 = (digitalRead(PIN_IR_SLOT_1) == LOW)
            ? 1
            : 0; // 1 = slot 1 occupied (beam broken), 0 = empty
  *s2 = (digitalRead(PIN_IR_SLOT_2) == LOW)
            ? 1
            : 0; // 1 = slot 2 occupied, 0 = empty
  *s3 = (digitalRead(PIN_IR_SLOT_3) == LOW)
            ? 1
            : 0; // 1 = slot 3 occupied, 0 = empty
  *s4 = (digitalRead(PIN_IR_SLOT_4) == LOW)
            ? 1
            : 0; // 1 = slot 4 occupied, 0 = empty
}

bool irSensors_isEntryTriggered() {
  return digitalRead(PIN_IR_ENTRY) ==
         LOW; // Returns true when beam is broken (car at gate)
}
