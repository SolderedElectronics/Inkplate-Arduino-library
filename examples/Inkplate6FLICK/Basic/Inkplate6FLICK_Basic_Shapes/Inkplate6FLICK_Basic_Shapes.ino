/**
 **************************************************
 * @file        Inkplate6FLICK_Basic_Shapes.ino
 * @brief       Draw the ten basic shapes on the Inkplate 6FLICK, in black and
 *              white.
 *
 * @details     Connection: none, the screen is on the board. Power and upload
 *              over USB-C.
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

// Black and white mode: a colour is BLACK or WHITE
Inkplate display(INKPLATE_1BIT);

// setup() runs once, right after the board powers on or resets
void setup() {
  // Start the display. Call this once, at the start.
  display.begin();

  // Empty the frame buffer
  display.clearDisplay();

  // Row 1, the outlines. Every shape sits in its own column, and the middle of
  // each one is on the line y = 230.

  // drawRect(x, y, width, height, colour): x, y is the top left corner.
  display.drawRect(67, 165, 130, 130, BLACK);

  // drawCircle(x, y, radius, colour): x, y is the centre.
  display.drawCircle(322, 230, 65, BLACK);

  // drawRoundRect(x, y, width, height, radius, colour): a rectangle with round corners.
  display.drawRoundRect(447, 165, 130, 130, 26, BLACK);

  // drawTriangle(x1, y1, x2, y2, x3, y3, colour): joins three points.
  display.drawTriangle(702, 165, 637, 295, 767, 295, BLACK);

  // drawLine(x1, y1, x2, y2, colour): joins two points.
  display.drawLine(827, 295, 957, 165, BLACK);

  // Row 2, the solid shapes. They have the same sizes as the outlines above,
  // and the middle of each one is on the line y = 530.
  display.fillRect(67, 465, 130, 130, BLACK);
  display.fillCircle(322, 530, 65, BLACK);
  display.fillRoundRect(447, 465, 130, 130, 26, BLACK);
  display.fillTriangle(702, 465, 637, 595, 767, 595, BLACK);

  // drawPixel(x, y, colour) sets a single pixel, which is tiny, so five of them
  // make a small plus.
  display.drawPixel(892, 530, BLACK);
  display.drawPixel(884, 530, BLACK);
  display.drawPixel(900, 530, BLACK);
  display.drawPixel(892, 522, BLACK);
  display.drawPixel(892, 538, BLACK);

  // Send the frame buffer to the screen
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
