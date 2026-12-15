/**
 **************************************************
 * @file        Inkplate6COLOR_Mix_Colours.ino
 * @brief       Mix new colours from chessboards of two colours on the Inkplate
 *              6COLOR.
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

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include "Inkplate.h"
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// Fill a square with a chessboard of single pixels in two colours.
// left, top: the top left corner. size: the width and height. first, second: the two colours.
void fillChessboard(int left, int top, int size, int first, int second) {
  for (int y = top; y < top + size; y++) {
    for (int x = left; x < left + size; x++) {
      // An even x + y gets the first colour, an odd one the second
      if ((x + y) % 2 == 0) {
        display.drawPixel(x, y, first);
      } else {
        display.drawPixel(x, y, second);
      }
    }
  }
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);

  // Row 1: three squares, 140 pixels wide and 45 apart
  fillChessboard(45, 30, 140, INKPLATE_RED, INKPLATE_YELLOW);
  fillChessboard(230, 30, 140, INKPLATE_BLUE, INKPLATE_WHITE);
  fillChessboard(415, 30, 140, INKPLATE_BLACK, INKPLATE_WHITE);

  // Row 2: three more squares under them
  fillChessboard(45, 240, 140, INKPLATE_RED, INKPLATE_WHITE);
  fillChessboard(230, 240, 140, INKPLATE_GREEN, INKPLATE_YELLOW);
  fillChessboard(415, 240, 140, INKPLATE_RED, INKPLATE_BLUE);

  // The two colours of each square, written under it
  display.setCursor(45, 178);
  display.print("Red, yellow");
  display.setCursor(230, 178);
  display.print("Blue, white");
  display.setCursor(415, 178);
  display.print("Black, white");
  display.setCursor(45, 388);
  display.print("Red, white");
  display.setCursor(230, 388);
  display.print("Green, yellow");
  display.setCursor(415, 388);
  display.print("Red, blue");

  // Send the frame buffer to the screen
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
