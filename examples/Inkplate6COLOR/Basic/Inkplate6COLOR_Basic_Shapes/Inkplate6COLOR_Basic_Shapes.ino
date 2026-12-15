/**
 **************************************************
 * @file        Inkplate6COLOR_Basic_Shapes.ino
 * @brief       Draw the ten basic shapes on the Inkplate 6COLOR, in colour.
 *
 * @details     Connection: none, the screen is on the board. Power and upload
 *              over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable
 * - Extra:      None
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate Boards, select "Soldered Inkplate 6COLOR"
 *    from Tools -> Board.
 * 2) Upload the sketch to Inkplate 6COLOR.
 * 3) The sketch runs as described above.
 *
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/6color/quick-start-guide/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-15
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATECOLOR
#error "Wrong board selection for this example, please select Soldered Inkplate 6COLOR in the boards menu."
#endif

// Pull in the Inkplate library
#include "Inkplate.h"

// The object that stands for the screen
Inkplate display;

// setup() runs once, right after the board powers on or resets
void setup() {
  // Start the display. Call this once, at the start.
  display.begin();

  // Empty the frame buffer
  display.clearDisplay();

  // Row 1, the outlines. Every shape sits in its own column, and the middle of
  // each one is on the line y = 130.

  // drawRect(x, y, width, height, colour): x, y is the top left corner.
  display.drawRect(30, 90, 80, 80, INKPLATE_RED);

  // drawCircle(x, y, radius, colour): x, y is the centre.
  display.drawCircle(185, 130, 40, INKPLATE_GREEN);

  // drawRoundRect(x, y, width, height, radius, colour): a rectangle with round corners.
  display.drawRoundRect(260, 90, 80, 80, 16, INKPLATE_BLUE);

  // drawTriangle(x1, y1, x2, y2, x3, y3, colour): joins three points.
  display.drawTriangle(415, 90, 375, 170, 455, 170, INKPLATE_ORANGE);

  // drawLine(x1, y1, x2, y2, colour): joins two points.
  display.drawLine(490, 170, 570, 90, INKPLATE_BLACK);

  // Row 2, the solid shapes. They have the same sizes and colours as the outlines
  // above, and the middle of each one is on the line y = 320.
  display.fillRect(30, 280, 80, 80, INKPLATE_RED);
  display.fillCircle(185, 320, 40, INKPLATE_GREEN);
  display.fillRoundRect(260, 280, 80, 80, 16, INKPLATE_BLUE);
  display.fillTriangle(415, 280, 375, 360, 455, 360, INKPLATE_ORANGE);

  // drawPixel(x, y, colour) sets a single pixel, which is tiny, so five of them
  // make a small plus.
  display.drawPixel(530, 320, INKPLATE_BLACK);
  display.drawPixel(522, 320, INKPLATE_BLACK);
  display.drawPixel(538, 320, INKPLATE_BLACK);
  display.drawPixel(530, 312, INKPLATE_BLACK);
  display.drawPixel(530, 328, INKPLATE_BLACK);

  // Send the frame buffer to the screen
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
