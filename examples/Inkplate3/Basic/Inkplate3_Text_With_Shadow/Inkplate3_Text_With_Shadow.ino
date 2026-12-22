/**
 **************************************************
 * @file        Inkplate3_Text_With_Shadow.ino
 * @brief       Adafruit GFX drawing demo: render normal, inverted and shadowed
 *              text, then enter deep sleep.
 *
 * @details     This example demonstrates basic graphics and text rendering on
 *              Inkplate 3 using Adafruit GFX-compatible drawing functions. It
 *              prints standard black text, inverted (white on black) text, and
 *              then draws a white string with a black shadow, which gives an
 *              outlined, embossed look on a black & white panel. An
 *              additional small signature line is drawn with a shadow, and a
 *              simple line is drawn to show other primitives supported by the
 *              library.
 *
 *              The shadow is drawn by a small helper function in this sketch,
 *              drawTextWithShadow(): it prints the text once in the shadow
 *              color, moved by a few pixels, then prints it again in the text
 *              color at the original position.
 *
 *              Inkplate 3 has a 296x128 black & white panel (BLACK/WHITE). The
 *              sketch performs a single full refresh to show the drawing and
 *              then enters deep sleep. Because deep sleep resets the ESP32, the
 *              program restarts from setup() after any wake/reset; this sketch
 *              does not configure a wake source, so a reset or power cycle is
 *              required to run it again. The Inkplate Arduino library is
 *              compatible with Adafruit GFX primitives, making it easy to reuse
 *              many existing GFX-based drawing examples.
 *
 *              Expected output: "Inkplate 3" in black, then white on black,
 *              then a white "Inkplate 3" with a black shadow; a small
 *              "By soldered.com" line with a shadow; and a diagonal line.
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
 * 2) Upload the sketch to Inkplate 3.
 * 3) After upload/reset, the display refreshes once and shows the rendered
 *    text, shadow effects, and a line.
 * 4) The board enters deep sleep after updating the display.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Soldered
 * @date        2026-12-22
 * @license     GNU GPL V3
 **************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h"

// Initialize Inkplate object
Inkplate display;

// Draws text with the current text size and a shadow below it
// (x coordinate, y coordinate, string to write, text color, shadow color, shadow offset in pixels)
void drawTextWithShadow(int x, int y, const char *text, uint8_t colorText, uint8_t colorShadow, int shadowOffset = 1)
{
    display.setTextColor(colorShadow);
    display.setCursor(x + shadowOffset, y + shadowOffset);
    display.print(text);
    display.setTextColor(colorText);
    display.setCursor(x, y);
    display.print(text);
}

void setup()
{
    // Initialize Inkplate library
    display.begin();

    display.setTextSize(2);      // Set text size
    display.setTextColor(BLACK); // Set text color
    display.setCursor(4, 4);     // Set cursor position

    // Draw black text
    display.print("Inkplate 3"); // Print text

    // Draw inverted text, white letters on a black background
    display.setTextColor(WHITE, BLACK);
    display.setCursor(4, 26);
    display.print("Inkplate 3");

    // Draw text with shadow, specify color for text and shadow
    // (x coordinate, y coordinate, string to write, text color, shadow color, shadow offset)
    display.setTextSize(4);
    drawTextWithShadow(4, 50, "Inkplate 3", WHITE, BLACK, 2);

    display.setTextSize(2);
    drawTextWithShadow(111, 105, "By soldered.com", WHITE, BLACK);

    // Other basic drawing functions supported
    display.drawLine(4, 92, 100, 124, BLACK);

    // Display to screen
    display.display();

    // Go to deep sleep
    esp_deep_sleep_start();
}

void loop()
{
    // Empty...
}
