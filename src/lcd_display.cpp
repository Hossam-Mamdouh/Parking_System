#include "lcd_display.h"       // Own module header (public API declarations)
#include "config.h"            // LCD I2C address and dimension constants
#include <Arduino.h>           // Core Arduino API: delay
#include <LiquidCrystal_I2C.h> // Third-party I2C LCD driver library


static LiquidCrystal_I2C
    _lcd(LCD_I2C_ADDR, LCD_COLS,
         LCD_ROWS); // Module-private LCD object; address and size from config.h

void lcdDisplay_init() {
  _lcd.begin(LCD_COLS,
             LCD_ROWS); // Send init sequence and set display dimensions
  _lcd.backlight();     // Turn on the LCD backlight via the I2C backpack
  _lcd.setCursor(1, 0); // Position cursor: column 1, row 0 (centres "Car
                        // Parking" on 16-char row)
  _lcd.print(
      "Car Parking");   // Print the first line of the welcome splash message
  _lcd.setCursor(5, 1); // Position cursor: column 5, row 1 (centres "System")
  _lcd.print("System"); // Print the second line of the welcome splash message
  delay(
      WELCOME_DELAY_MS); // Hold the welcome screen for the configured duration
  _lcd.clear();          // Clear the display before normal operation begins
}

void lcdDisplay_showEmptySlot(uint8_t slotNum) {
  _lcd.clear();         // Erase previous content before writing new slot status
  _lcd.setCursor(2, 0); // Position cursor at column 2, row 0
  _lcd.print("Empty Slot"); // Print the empty-slot label on the first row
  _lcd.setCursor(4, 1);     // Position cursor at column 4, row 1
  _lcd.print("is : ");      // Print the descriptor before the slot number
  _lcd.print("S");          // Print the 'S' prefix for the slot identifier
  _lcd.print(slotNum);      // Print the slot number (1–4)
}

void lcdDisplay_showFull() {
  _lcd.clear(); // Erase previous content before writing full-lot message
  _lcd.setCursor(2, 0);     // Position cursor at column 2, row 0
  _lcd.print("Parking is"); // Print first line of the full-lot message
  _lcd.setCursor(5, 1);     // Position cursor at column 5, row 1
  _lcd.print("FULL!");      // Print the FULL status on the second row
}

void lcdDisplay_showGateOpening() {
  _lcd.clear();             // Erase previous content
  _lcd.setCursor(2, 0);     // Position cursor at column 2, row 0
  _lcd.print("Opening..."); // Show gate-opening feedback to the driver
}

void lcdDisplay_showGateClosing() {
  _lcd.clear();             // Erase previous content
  _lcd.setCursor(2, 0);     // Position cursor at column 2, row 0
  _lcd.print("Closing..."); // Show gate-closing feedback to the driver
}
