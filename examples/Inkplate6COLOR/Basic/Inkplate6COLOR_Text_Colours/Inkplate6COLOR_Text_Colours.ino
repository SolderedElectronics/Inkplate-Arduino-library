/**
 **************************************************
 * @file        Inkplate6COLOR_Text_Colours.ino
 * @brief       Write coloured text on coloured bands on the Inkplate 6COLOR.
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

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextSize(2);

  // Four bands, each 112 pixels tall, from the top of the screen to the bottom
  display.fillRect(0, 0, 600, 112, INKPLATE_YELLOW);
  display.fillRect(0, 112, 600, 112, INKPLATE_BLUE);
  display.fillRect(0, 224, 600, 112, INKPLATE_RED);
  display.fillRect(0, 336, 600, 112, INKPLATE_GREEN);

  // The text goes on top of the bands, 32 pixels below the top of each one
  display.setTextColor(INKPLATE_BLACK);
  display.setCursor(20, 32);
  display.print("Black on yellow");

  display.setTextColor(INKPLATE_WHITE);
  display.setCursor(20, 144);
  display.print("White on blue");

  display.setTextColor(INKPLATE_YELLOW);
  display.setCursor(20, 256);
  display.print("Yellow on red");

  display.setTextColor(INKPLATE_WHITE);
  display.setCursor(20, 368);
  display.print("White on green");

  // Send the frame buffer to the screen
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
