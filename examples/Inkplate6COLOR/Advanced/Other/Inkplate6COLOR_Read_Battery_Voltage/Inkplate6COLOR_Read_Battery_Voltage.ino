/**
 **************************************************
 * @file        Inkplate6COLOR_Read_Battery_Voltage.ino
 * @brief       Show the battery voltage of the Inkplate 6COLOR in big text, next
 *              to a battery picture.
 *
 * @details     Connection: none. The measurement is on the board. A battery is
 *              optional.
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

// Pull in the Inkplate library, then the font and the picture files that sit next to this sketch
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include "battSymbol.h"

// The object that stands for the screen
Inkplate display;

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();

  // Black text in the font from T1, three times its normal size
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(3);
}

// loop() runs over and over
void loop() {
  // Take the measurement
  float voltage = display.readBattery();

  // Redraw the screen: the picture, then the number to the right of it
  display.clearDisplay();

  display.drawBitmap(60, 179, battSymbol, 212, 90, INKPLATE_BLACK);
  display.setCursor(300, 186);
  display.print(voltage, 2);  // two decimals
  display.print(" V");

  // Send the frame buffer to the screen
  display.display();

  // Wait 10 minutes before the next measurement
  delay(600000);
}
