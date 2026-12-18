/**
 **************************************************
 * @file        Inkplate6COLOR_Dither_Compare.ino
 * @brief       Show one photo four times on the Inkplate 6COLOR: without
 *              dithering and with three dithering kernels, so you can compare how
 *              each one mixes the seven colours.
 *
 * @details     Connection: none. Needs a Wi-Fi network.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch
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

// Pull in Inkplate, the font file next to this sketch, and Wi-Fi
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include <WiFi.h>

// The name and the password of your Wi-Fi network
#define ssid ""
#define pass ""

// The web address of the picture
const char *pictureUrl = "https://learn.soldered.com/inkplate-6color-advanced/files/coastal-town-small.jpg";

// The four ways to draw it, one for each quarter of the screen
const char *names[] = {"No dither", "Floyd-Steinberg", "Jarvis-Judice-Ninke", "Stucki"};
const bool dither[] = {false, true, true, true};
const ImageColor::DitherKernel kernels[] = {ImageColor::FloydSteinberg, ImageColor::FloydSteinberg,
                                            ImageColor::JarvisJudiceNinke, ImageColor::Stucki};

Inkplate display;

void setup() {
  Serial.begin(115200);
  display.begin();
  display.setFont(&SourceSans3_24);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(INKPLATE_BLACK);

  // Join the Wi-Fi network
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  delay(2000);

  for (int i = 0; i < 4; i++) {
    // The quarter of the screen: left or right, top or bottom
    int x = (i % 2) * 300;
    int y = (i / 2) * 224;

    // The name above the picture
    display.setCursor(x + 6, y);
    display.print(names[i]);

    // Pick the kernel, then draw the picture under the name
    display.image.setDitherKernel(kernels[i]);
    unsigned long start = millis();
    if (display.image.draw(pictureUrl, x + 6, y + 26, dither[i])) {
      Serial.print(names[i]);
      Serial.print(": ");
      Serial.print(millis() - start);
      Serial.println(" ms");
    } else {
      Serial.print(names[i]);
      Serial.println(": could not download the picture");
    }
  }

  // Send the frame buffer to the screen, then turn the Wi-Fi off to save power
  display.display();
  WiFi.mode(WIFI_OFF);
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
