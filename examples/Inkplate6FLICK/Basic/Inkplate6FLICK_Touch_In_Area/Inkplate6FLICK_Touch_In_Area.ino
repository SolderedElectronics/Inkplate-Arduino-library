/**
 **************************************************
 * @file        Inkplate6FLICK_Touch_In_Area.ino
 * @brief       A button on the Inkplate 6FLICK screen that counts how often it is
 *              pressed.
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

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include "Inkplate.h"
#include "SourceSans3_24.h"

// Partial update works in black and white mode only
Inkplate display(INKPLATE_1BIT);

// The button's rectangle: top left corner, width and height. The picture and the
// touch check both use these numbers, so they always match.
const int BUTTON_X = 362;
const int BUTTON_Y = 200;
const int BUTTON_W = 300;
const int BUTTON_H = 150;

// How many times the button has been pressed
int presses = 0;

// Draw the line with the number of presses into the frame buffer
void showPresses() {
  // Paint the strip white first, so the old number does not show through
  display.fillRect(0, 440, 1024, 80, WHITE);
  display.setTextColor(BLACK, WHITE);
  display.setCursor(362, 460);
  display.print("Presses: ");
  display.print(presses);
}

void setup() {
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextSize(2);

  // The button: a black rectangle with round corners and a white word on it
  display.fillRoundRect(BUTTON_X, BUTTON_Y, BUTTON_W, BUTTON_H, 20, BLACK);
  display.setTextColor(WHITE, BLACK);
  display.setCursor(BUTTON_X + 95, BUTTON_Y + 50);
  display.print("Press");

  // The counter, then one full refresh to start the partial updates from
  showPresses();
  display.display();

  // Switch the touchscreen on
  display.touchscreen.init(true);
}

void loop() {
  // Is a finger touching inside the button?
  if (display.touchscreen.touchInArea(BUTTON_X, BUTTON_Y, BUTTON_W, BUTTON_H)) {
    presses = presses + 1;
    showPresses();
    display.partialUpdate();

    // Give the finger time to lift, so one press counts once
    delay(300);
  }
}
