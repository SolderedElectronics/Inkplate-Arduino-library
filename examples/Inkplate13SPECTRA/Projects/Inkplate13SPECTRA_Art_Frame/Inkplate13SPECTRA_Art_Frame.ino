/*
 * Draw a new random picture in all six colours on the Inkplate 13, then sleep for an hour.
 * The WakeUp button draws a new picture straight away.
 * Connection: none, the screen and the button are on the board. Power and upload over USB-C.
 * Board:      Soldered Inkplate 13SPECTRA
 * Library:    InkplateLibrary, install it from the Arduino Library Manager
 */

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
