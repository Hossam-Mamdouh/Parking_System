#pragma once // Prevent multiple inclusions of this header

// Initialise all hardware modules used by the parking controller
void parkingController_init();

// Execute one cycle: read sensors, update LCD, and handle gate if entry
// triggered
void parkingController_update();
