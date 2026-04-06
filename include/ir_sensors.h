#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Initialise all IR sensor pins (slot sensors + entry sensor) as INPUT_PULLUP
void irSensors_init();

// Read all four slot sensors and write occupancy flags (0 = empty, 1 =
// occupied) into the provided variables
void irSensors_readSlots(uint8_t *s1, uint8_t *s2, uint8_t *s3, uint8_t *s4);

// Return true when the entry/exit IR sensor detects an obstruction (beam
// broken)
bool irSensors_isEntryTriggered();
