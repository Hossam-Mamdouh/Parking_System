#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Initialise the I2C LCD and display the welcome splash screen
void lcdDisplay_init();

// Clear the screen and show which slot number is available (slot 1–4)
void lcdDisplay_showEmptySlot(uint8_t slotNum);

// Clear the screen and show the "Parking is FULL!" message
void lcdDisplay_showFull();

// Clear the screen and show the gate-opening status message
void lcdDisplay_showGateOpening();

// Clear the screen and show the gate-closing status message
void lcdDisplay_showGateClosing();
