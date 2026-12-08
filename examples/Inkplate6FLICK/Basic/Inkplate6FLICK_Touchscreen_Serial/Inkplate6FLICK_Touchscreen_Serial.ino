/**
 **************************************************
 * @file        Inkplate6FLICK_Touchscreen_Serial.ino
 * @brief       Print the position of every touch on the Inkplate 6FLICK to the
 *              Serial Monitor.
 *
 * @details     Connection: none, the screen and the touchscreen are on the board.
 *              Power and upload over USB-C.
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
  // Start the serial connection to the computer, for the Serial Monitor
  Serial.begin(115200);

  // Write the text and send it to the screen
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(4);
  display.setCursor(170, 341);
  display.print("Touch the screen");
  display.display();

  // Switch the touchscreen on. init() answers false if the chip did not answer,
  // and then the sketch stops here.
  if (!display.touchscreen.init(true)) {
    Serial.println("The touchscreen did not start");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("Touch the screen");
}

void loop() {
  // Do something only when the touchscreen has news: a touch, a move or a lift
  if (display.touchscreen.available()) {
    // Room for the positions of two fingers
    uint16_t x[2], y[2];

    // Read the positions. fingers is how many fingers are on the screen.
    uint8_t fingers = display.touchscreen.getData(x, y);

    if (fingers == 0) {
      Serial.println("Released");
    } else {
      // One position for every finger
      Serial.print("Fingers: ");
      Serial.print(fingers);
      for (int i = 0; i < fingers; i++) {
        Serial.print("   x = ");
        Serial.print(x[i]);
        Serial.print(", y = ");
        Serial.print(y[i]);
      }
      Serial.println();
    }
  }
}
