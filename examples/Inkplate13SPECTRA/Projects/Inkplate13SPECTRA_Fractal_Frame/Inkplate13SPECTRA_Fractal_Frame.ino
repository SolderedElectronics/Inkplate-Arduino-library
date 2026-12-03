/*
 * Draw the Mandelbrot set in the six colours of the Inkplate 13, a different part of it on every wake-up.
 * The board sleeps for an hour between pictures, and the WakeUp button moves to the next picture.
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

// How many steps a point gets before it counts as inside the set
#define MAX_STEPS 100

// One computed point fills a square of 4 by 4 pixels
#define BLOCK 4

// The places to show: the centre x and y, and how wide the screen is in the set's own numbers
const float views[][3] = {
  {-0.6, 0.0, 3.6},
  {-1.2026, 0.3172, 0.0517},
  {0.4133, 0.2968, 0.0619},
  {-0.4836, 0.6653, 0.1542},
  {-0.9802, 0.3199, 0.0619},
};
const int VIEW_COUNT = 5;

// The colours of the bands outside the set, one after another
const int bands[] = {INKPLATE_BLUE, INKPLATE_GREEN, INKPLATE_YELLOW, INKPLATE_RED, INKPLATE_WHITE};

// RTC memory keeps its content through deep sleep. It holds which view comes next.
RTC_DATA_ATTR int viewNumber = 0;

Inkplate display;

// True for points in the two largest black shapes, the heart and the circle to its left,
// which have a formula of their own, so their points need no counting
bool inMainShapes(float cx, float cy) {
  float q = (cx - 0.25) * (cx - 0.25) + cy * cy;
  bool inHeart = q * (q + cx - 0.25) <= 0.25 * cy * cy;
  bool inCircle = (cx + 1) * (cx + 1) + cy * cy <= 0.0625;
  return inHeart || inCircle;
}

// Count the steps until the point runs away, or MAX_STEPS if it never does
int stepsToEscape(float cx, float cy) {
  if (inMainShapes(cx, cy)) {
    return MAX_STEPS;
  }
  float x = 0.0;
  float y = 0.0;
  int steps = 0;
  while (steps < MAX_STEPS && x * x + y * y < 4.0) {
    float nextX = x * x - y * y + cx;
    y = 2.0 * x * y + cy;
    x = nextX;
    steps++;
  }
  return steps;
}

// Compute every block of the screen and paint it in its colour
void drawView(float centreX, float centreY, float width) {
  // How far one pixel moves in the set's own numbers
  float pixel = width / 1600;
  for (int blockY = 0; blockY < 1200; blockY += BLOCK) {
    float cy = centreY + (blockY - 600) * pixel;
    for (int blockX = 0; blockX < 1600; blockX += BLOCK) {
      float cx = centreX + (blockX - 800) * pixel;
      int steps = stepsToEscape(cx, cy);
      int colour;
      if (steps == MAX_STEPS) {
        colour = INKPLATE_BLACK;
      } else {
        colour = bands[steps % 5];
      }
      display.fillRect(blockX, blockY, BLOCK, BLOCK, colour);
    }
  }
}

// Everything happens in setup(), because every wake-up starts the sketch again
void setup() {
  Serial.begin(115200);
  display.begin();

  // After the last view, start again from the first
  if (viewNumber >= VIEW_COUNT) {
    viewNumber = 0;
  }

  // Compute the picture and show how long it took
  unsigned long start = millis();
  drawView(views[viewNumber][0], views[viewNumber][1], views[viewNumber][2]);
  Serial.print("View ");
  Serial.print(viewNumber + 1);
  Serial.print(" of ");
  Serial.print(VIEW_COUNT);
  Serial.print(" took ");
  Serial.print((millis() - start) / 1000);
  Serial.println(" s");

  // A full refresh. The picture stays on the screen while the board sleeps.
  display.display();

  // The next wake-up shows the next view
  viewNumber++;

  // Wake after an hour, or when the WakeUp button on GPIO 18 goes LOW
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_18, LOW);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
