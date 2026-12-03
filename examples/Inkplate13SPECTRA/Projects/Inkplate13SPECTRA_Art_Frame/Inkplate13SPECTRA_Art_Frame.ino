/**
 **************************************************
 * @file        Inkplate13SPECTRA_Art_Frame.ino
 * @brief       Draw a new random picture in all six colours on the Inkplate 13,
 *              then sleep for an hour.
 *
 * @details     The WakeUp button draws a new picture straight away. Connection:
 *              none, the screen and the button are on the board. Power and upload
 *              over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 13SPECTRA
 * - Hardware:   Inkplate 13SPECTRA, USB cable
 * - Extra:      None
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate Boards, select "Soldered Inkplate 13SPECTRA"
 *    from Tools -> Board.
 * 2) Upload the sketch to Inkplate 13SPECTRA.
 * 3) The sketch runs as described above.
 *
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/13spectra/quick-start-guide/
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
#ifndef ARDUINO_INKPLATE13SPECTRA
#error "Wrong board selection for this example, please select Soldered Inkplate 13SPECTRA in the boards menu."
#endif

// Pull in the Inkplate library
#include "Inkplate.h"

// Microseconds in one second
#define uS_TO_S_FACTOR 1000000ULL

// Seconds between two pictures: one hour
#define TIME_TO_SLEEP 3600

// How many shapes go into one picture
#define SHAPES 40

Inkplate display;

// Everything happens in setup(), because every wake-up starts the sketch again
void setup() {
  display.begin();

  // Seed the random numbers from the ESP32's own noise, so every wake-up gives a new picture
  randomSeed(esp_random());

  // Paint the whole screen in one colour, any but black (1 to 5)
  int background = random(1, 6);
  display.fillScreen(background);

  for (int i = 0; i < SHAPES; i++) {
    // Pick one of the five colours that are not the background
    int colour = random(0, 5);
    if (colour >= background) {
      colour++;
    }

    // Where the shape goes and how big it is
    int x = random(0, 1600);
    int y = random(0, 1200);
    int size = random(40, 300);

    // 0 is a circle, 1 a square, 2 a triangle
    int kind = random(0, 3);
    if (kind == 0) {
      display.fillCircle(x, y, size / 2, colour);
    } else if (kind == 1) {
      display.fillRect(x - size / 2, y - size / 2, size, size, colour);
    } else {
      display.fillTriangle(x, y - size / 2, x - size / 2, y + size / 2, x + size / 2, y + size / 2, colour);
    }
  }

  // A full refresh. The picture stays on the screen while the board sleeps.
  display.display();

  // Wake after an hour, or when the WakeUp button on GPIO 18 goes LOW
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_18, LOW);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
