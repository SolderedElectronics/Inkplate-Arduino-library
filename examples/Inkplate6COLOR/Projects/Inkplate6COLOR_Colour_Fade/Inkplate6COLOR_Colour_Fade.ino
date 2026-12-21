/**
 **************************************************
 * @file        Inkplate6COLOR_Colour_Fade.ino
 * @brief       Fade the Inkplate 6COLOR screen from white on the left to black on
 *              the right through all seven inks.
 *
 * @details     Every column of pixels mixes two inks from single pixels with
 *              ordered dithering, so the fade has no steps. Connection: none, the
 *              screen is on the board. Power and upload over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable
 * - Extra:      None
 * - Serial:     Required, 115200 baud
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
 * @date        2026-12-17
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATECOLOR
#error "Wrong board selection for this example, please select Soldered Inkplate 6COLOR in the boards menu."
#endif

// Pull in the Inkplate library
#include "Inkplate.h"

Inkplate display;

// The seven inks from the lightest to the darkest, and how many pixels wide each fade to the next ink is.
// The fades from orange to red and from red to green get the most room. Together they fill all 600 pixels.
const int chain[] = {INKPLATE_WHITE, INKPLATE_YELLOW, INKPLATE_ORANGE, INKPLATE_RED,
                     INKPLATE_GREEN, INKPLATE_BLUE, INKPLATE_BLACK};
const int fadeWidth[] = {70, 80, 130, 130, 110, 80};

// The 8 x 8 threshold table of ordered dithering. Every number from 0 to 63 appears once,
// spread out so that the pixels a mix switches over are never bunched together.
const int bayer[8][8] = {
  {0, 32, 8, 40, 2, 34, 10, 42},
  {48, 16, 56, 24, 50, 18, 58, 26},
  {12, 44, 4, 36, 14, 46, 6, 38},
  {60, 28, 52, 20, 62, 30, 54, 22},
  {3, 35, 11, 43, 1, 33, 9, 41},
  {51, 19, 59, 27, 49, 17, 57, 25},
  {15, 47, 7, 39, 13, 45, 5, 37},
  {63, 31, 55, 23, 61, 29, 53, 21}};

// Fill one column of pixels with colour B on `amount` sixty-fourths of its pixels, and colour A on the rest
void fillColumn(int x, int colourA, int colourB, int amount) {
  for (int y = 0; y < 448; y++) {
    // The pixel's place in the table repeats every 8 pixels, across and down
    if (bayer[y % 8][x % 8] < amount) {
      display.drawPixel(x, y, colourB);
    } else {
      display.drawPixel(x, y, colourA);
    }
  }
}

// Everything happens once, in setup()
void setup() {
  Serial.begin(115200);
  display.begin();
  display.clearDisplay();
  unsigned long start = millis();

  // Six fades, one from each ink to the next darker one. Across a fade the amount of the second ink
  // grows from 0 to 63 sixty-fourths, so every column is a little darker than the one before.
  int x = 0;
  for (int i = 0; i < 6; i++) {
    for (int column = 0; column < fadeWidth[i]; column++) {
      int amount = column * 64 / fadeWidth[i];
      fillColumn(x, chain[i], chain[i + 1], amount);
      x++;
    }
  }

  Serial.print("Drew the fade in ");
  Serial.print(millis() - start);
  Serial.println(" ms");
  display.display();
}

// Nothing to repeat: the fade stays on the screen
void loop() {
}
