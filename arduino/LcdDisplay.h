#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "Sensors.h"

/**
 * @brief Start the two-row LCD. Call once from setup().
 */
void initializeLcdDisplay();

/**
 * @brief Update the LCD's timer and sensor rows without unnecessary redraws.
 *
 * Last valid sensor readings stay visible for ten seconds before becoming dashes.
 * @param readings Current sensor measurements; missing values are allowed.
 * @param timerText Formatted timer text received from Node-RED.
 */
void updateLcdDisplay(const SensorReadings &readings, const char *timerText);

#endif
