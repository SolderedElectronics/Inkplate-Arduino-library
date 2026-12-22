/**
 **************************************************
 * @file        Inkplate3_Text_And_Shapes.ino
 * @brief       Basic text and shape drawing on Inkplate 3.
 *
 * @details     Draws a page of text and basic Adafruit GFX shapes (lines,
 *              rectangles, circles, triangles, rounded rectangles) and shows
 *              it with a full refresh. After that, a counter in the corner of
 *              the screen is updated every 10 seconds with a partial refresh,
 *              and every 10th update is a full refresh to clear ghosting.
 *
 *              Inkplate 3 has a 2.9" 296x128 black and white panel. The
 *              library starts in landscape orientation (rotation 1).
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      none
 * - Serial:     none
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch.
 * 3) The screen shows text and shapes, then a counter counts up every 10 s.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Soldered
 * @date        2026-12-02
 * @license     GNU GPL V3
 **************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h"

Inkplate display;

// Time between counter updates
#define UPDATE_PERIOD_MS 10000

int counter = 0;

void setup()
{
    display.begin();
    display.clearDisplay();

    // Title
    display.setTextColor(BLACK);
    display.setTextSize(2);
    display.setCursor(4, 4);
    display.print("Inkplate 3");

    display.setTextSize(1);
    display.setCursor(4, 24);
    display.print("2.9\" 296x128 ePaper");

    // Separator line
    display.drawFastHLine(0, 36, display.width(), BLACK);

    // Shapes
    display.drawRect(4, 44, 40, 30, BLACK);
    display.fillRect(50, 44, 40, 30, BLACK);
    display.drawCircle(116, 59, 15, BLACK);
    display.fillCircle(152, 59, 15, BLACK);
    display.drawTriangle(176, 74, 196, 44, 216, 74, BLACK);
    display.fillTriangle(222, 74, 242, 44, 262, 74, BLACK);

    display.drawRoundRect(4, 82, 86, 40, 8, BLACK);
    display.setCursor(14, 98);
    display.print("Round rect");

    display.drawThickLine(100, 120, 170, 84, BLACK, 3);
    display.drawLine(100, 84, 170, 120, BLACK);

    // White text on black background
    display.fillRoundRect(180, 84, 112, 40, 6, BLACK);
    display.setTextColor(WHITE);
    display.setCursor(188, 92);
    display.print("Count:");

    // Full refresh after every 10 partial updates
    display.setFullUpdateThreshold(10);

    // Full refresh to show everything
    display.display();
}

void loop()
{
    delay(UPDATE_PERIOD_MS);
    counter++;

    // Clear only the counter area and redraw the number
    display.fillRect(188, 102, 100, 18, BLACK);
    display.setTextColor(WHITE);
    display.setTextSize(2);
    display.setCursor(188, 104);
    display.print(counter);
    display.setTextSize(1);

    display.partialUpdate();
}
