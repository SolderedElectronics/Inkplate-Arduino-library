/**
 **************************************************
 * @file        Inkplate3_Hello_World.ino
 * @brief       Basic "Hello World" example for Soldered Inkplate 3.
 *
 * @details     Demonstrates the most basic usage of the Inkplate 3 by
 *              initializing the display and printing "Hello World!" on the
 *              e-paper screen. The example uses built-in text rendering
 *              functions fully compatible with the Adafruit GFX library on
 *              the black & white 296x128 panel.
 *
 *              display.clearDisplay() clears only the internal framebuffer,
 *              so display.display() must be called to update the physical
 *              e-paper panel. Expected output is the text "Hello World!"
 *              shown on the Inkplate screen.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      None
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) After initialization, "Hello World!" appears on the display.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 * @note        Image converter tool:
 *              https://tools.soldered.com/tools/image-converter/
 *
 * @author      Soldered
 * @date        2026-12-22
 * @license     GNU GPL V3
 **************************************************/


// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h" // Include the Inkplate library
Inkplate display;     // Create an Inkplate object for Inkplate 3

void setup() {
    display.begin();               // Initialize the display hardware
    display.clearDisplay();        // Clear the frame buffer (does NOT clear the physical screen)
    display.setCursor(4, 48);      // Set the text position to (4, 48) pixels
    display.setTextSize(4);        // Set text size to 4 (default is 1), 24x32 px per character
    display.setTextColor(BLACK);   // Set text color to black
    display.print("Hello World!"); // Print "Hello World!" at the set position
    display.display();             // Refresh the e-paper display to show changes
}

void loop() {
    // No code needed here for this example
}
