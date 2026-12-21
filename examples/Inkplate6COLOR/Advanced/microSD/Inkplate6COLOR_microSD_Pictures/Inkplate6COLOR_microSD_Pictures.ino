/**
 **************************************************
 * @file        Inkplate6COLOR_microSD_Pictures.ino
 * @brief       Show a colour picture from the microSD card on the Inkplate
 *              6COLOR.
 *
 * @details     Connection: a microSD card in the slot on the board, with a file
 *              called coastal-town.jpg on it.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable, microSD card
 * - Extra:      A microSD card in the slot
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

// The name of the picture on the card. It can be a JPG, PNG or BMP file.
const char *pictureName = "coastal-town.jpg";

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);
  display.setCursor(20, 20);

  // Start the card. If it fails, say so.
  if (!display.sdCardInit()) {
    display.println("SD card error!");
  }
  // Draw the picture with its top left corner at 0, 0, which fills the screen, because the
  // picture is 600 x 448 pixels. The last value, true, turns on dithering, which mixes the seven
  // colours as dots. If this fails, say so.
  else if (!display.image.draw(pictureName, 0, 0, true)) {
    display.print("Could not open ");
    display.println(pictureName);
  }

  // Send the frame buffer to the screen, then let the card sleep
  display.display();
  display.sdCardSleep();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
