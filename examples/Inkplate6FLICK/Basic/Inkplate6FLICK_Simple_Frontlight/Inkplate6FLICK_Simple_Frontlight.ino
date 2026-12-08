/**
 **************************************************
 * @file        Inkplate6FLICK_Simple_Frontlight.ino
 * @brief       Make the Inkplate 6FLICK frontlight brighter and dimmer, over and
 *              over.
 *
 * @details     Connection: none, the frontlight is on the board. Power and upload
 *              over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6FLICK
 * - Hardware:   Inkplate 6FLICK, USB cable
 * - Extra:      None
 * - Serial:     Required, 115200 baud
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

// Black and white mode: a colour is BLACK or WHITE
Inkplate display(INKPLATE_1BIT);

void setup() {
  Serial.begin(115200);

  // Something to read under the light
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(5);
  display.setCursor(260, 319);
  display.print("Frontlight");
  display.display();

  // Switch the frontlight on
  display.frontlight.setState(true);
}

void loop() {
  // From off to the brightest, one step every 50 ms
  for (int level = 0; level <= 63; level++) {
    display.frontlight.setBrightness(level);
    Serial.println(level);
    delay(50);
  }

  // And back down to off
  for (int level = 63; level >= 0; level--) {
    display.frontlight.setBrightness(level);
    Serial.println(level);
    delay(50);
  }
}
