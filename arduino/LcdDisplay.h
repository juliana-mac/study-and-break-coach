#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "NodeRedSerial.h"
#include "Sensors.h"

/**
 * @brief Start the two-row LCD. Call once from setup().
 */
void initializeLcdDisplay();

/**
 * @brief Update the LCD's timer and sensor rows without unnecessary redraws.
 *
 * Row 1 shows "No session", "Ongoing: 25:00" or "Paused: 25:00".
 * Last valid sensor readings stay visible for ten seconds before becoming dashes.
 * @param readings Current sensor measurements; missing values are allowed.
 * @param timer Latest timer state and clock received from Node-RED.
 */
void updateLcdDisplay(const SensorReadings &readings, const TimerStatus &timer);

#endif
