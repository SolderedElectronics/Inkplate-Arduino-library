/**
 **************************************************
 * @file        Inkplate6FLICK_Touchscreen_Draw.ino
 * @brief       Draw lines on the Inkplate 6FLICK by sliding a finger over the
 *              screen.
 *
 * @details     Connection: none, the screen and the touchscreen are on the board.
 *              Power and upload over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6FLICK
 * - Hardware:   Inkplate 6FLICK, USB cable
 * - Extra:      None
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate Boards, select "Soldered Inkplate 6FLICK"
 *    from Tools -> Board.
 * 2) Upload the sketch to Inkplate 6FLICK.
 * 3) The sketch runs as described above.
 *
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/6flick/quick-start-guide/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-03
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATE6FLICK
#error "Wrong board selection for this example, please select Soldered Inkplate 6FLICK in the boards menu."
#endif

// Pull in the Inkplate library
#include "Inkplate.h"

// Partial update works in black and white mode only
Inkplate display(INKPLATE_1BIT);

// Where the finger was last time, and whether it is still on the screen
int lastX = 0;
int lastY = 0;
bool fingerDown = false;

// Whether the frame buffer holds lines the screen does not show yet
bool newLines = false;

// When the screen was last updated, in milliseconds
unsigned long lastUpdate = 0;

void setup() {
  // Start from a white, fully refreshed screen
  display.begin();
  display.clearDisplay();
  display.display();

  // Switch the touchscreen on
  display.touchscreen.init(true);
}

void loop() {
  if (display.touchscreen.available()) {
    uint16_t x[2], y[2];
    uint8_t fingers = display.touchscreen.getData(x, y);

    if (fingers > 0) {
      // A new touch starts the line where the finger is
      if (!fingerDown) {
        lastX = x[0];
        lastY = y[0];
      }

      // A line from the last position to this one. Nothing clears the buffer, so the lines add up.
      display.drawLine(lastX, lastY, x[0], y[0], BLACK);
      lastX = x[0];
      lastY = y[0];
      fingerDown = true;
      newLines = true;
    } else {
      // The finger left the screen, so the next touch starts a new line
      fingerDown = false;
    }
  }

  // Show the new lines at most every 300 ms, so the screen is not refreshing for every touch
  if (newLines && millis() - lastUpdate >= 300) {
    display.partialUpdate();
    lastUpdate = millis();
    newLines = false;
  }
}
