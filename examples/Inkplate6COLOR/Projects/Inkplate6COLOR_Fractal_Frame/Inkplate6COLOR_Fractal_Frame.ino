/**
 **************************************************
 * @file        Inkplate6COLOR_Fractal_Frame.ino
 * @brief       Draw the Mandelbrot set in the seven colours of the Inkplate
 *              6COLOR, a different part of it on every wake-up.
 *
 * @details     The board sleeps for an hour between pictures, and the WakeUp
 *              button moves to the next picture. Connection: none, the screen and
 *              the button are on the board. Power and upload over USB-C.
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

// Microseconds in one second
#define uS_TO_S_FACTOR 1000000ULL

// Seconds between two pictures: one hour
#define TIME_TO_SLEEP 3600

// How many steps a point gets before it counts as inside the set
#define MAX_STEPS 100

// One computed point fills a square of 2 by 2 pixels
#define BLOCK 2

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
const int bands[] = {INKPLATE_BLUE, INKPLATE_GREEN, INKPLATE_YELLOW, INKPLATE_ORANGE, INKPLATE_RED, INKPLATE_WHITE};
const int BAND_COUNT = 6;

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
  float pixel = width / 600;
  for (int blockY = 0; blockY < 448; blockY += BLOCK) {
    float cy = centreY + (blockY - 224) * pixel;
    for (int blockX = 0; blockX < 600; blockX += BLOCK) {
      float cx = centreX + (blockX - 300) * pixel;
      int steps = stepsToEscape(cx, cy);
      int colour;
      if (steps == MAX_STEPS) {
        colour = INKPLATE_BLACK;
      } else {
        colour = bands[steps % BAND_COUNT];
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

  // Wake after an hour, or when the WakeUp button on GPIO 36 goes LOW
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_36, LOW);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
