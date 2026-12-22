/**
 **************************************************
 * @file        Inkplate3_Fastest_Display_Refreshes.ino
 * @brief       Faster partial refresh demo by keeping the e-paper panel powered on (Inkplate 3).
 *
 * @details     Demonstrates how to speed up consecutive partial updates by
 *              keeping the e-paper panel awake during repeated refreshes.
 *              The example scrolls text across the screen using partial updates
 *              while the panel is kept on via einkOn().
 *
 *              Normally, the panel controller is woken up (reset and
 *              initialized) before each refresh and put back into deep sleep
 *              afterward to save energy. Calling einkOn() keeps the panel
 *              controller awake, allowing multiple partialUpdate() calls to run
 *              faster without repeated wake-up and initialization. einkOff()
 *              puts the panel back to sleep and should always be called before
 *              long idle periods or deep sleep.
 *
 *              Keeping the panel on increases power consumption. Expected
 *              output is smooth scrolling text using faster partial refreshes.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      None
 * - Serial:     115200 baud (optional)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) A full refresh is performed once at startup.
 * 4) Text scrolls across the display using fast partial updates.
 * 5) The panel is put to sleep after the animation completes.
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

// Inkplate 3 is always in 1-bit mode, which supports partial update
Inkplate display;

const char *text = "Inkplate partial update scrolling demo";
int textY = 56;    // Vertical position of text (top of the text for the default font)
int textSpeed = 8; // Pixels per frame

void setup()
{
    Serial.begin(115200);
    display.begin();

    display.clearDisplay();
    display.display(); // Full refresh once at start
}

void loop()
{
    int16_t x1, y1;
    uint16_t w, h;

    // Measure text width
    display.setTextSize(2);
    display.setTextWrap(false);
    display.getTextBounds(text, 0, textY, &x1, &y1, &w, &h);

    // Start off-screen on the left
    int x = -w;

    // Turn E-Ink panel ON once for faster partial updates
    display.einkOn();

    while (x < display.width())
    {
        // Clear only the previous text area
        display.fillRect(0, y1, display.width(), h, WHITE);

        // Draw text at new position
        display.setCursor(x, textY);
        display.setTextColor(BLACK);
        display.print(text);

        // Partial update, keep panel powered
        display.partialUpdate(0, 1);

        x += textSpeed;
        delay(80); // Controls scroll speed
    }

    // Turn E-Ink panel OFF to save energy
    display.einkOff();

    delay(5000); // Pause before repeating
}
