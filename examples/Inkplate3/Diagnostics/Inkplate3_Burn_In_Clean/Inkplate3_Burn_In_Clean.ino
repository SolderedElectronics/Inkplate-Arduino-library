/**
 **************************************************
 * @file        Inkplate3_Burn_In_Clean.ino
 * @brief       Run a burn-in cleaning cycle to reduce ghosting/burn-in on the
 *              Inkplate 3 e-paper panel.
 *
 * @details     This example performs a repeated full-refresh cleaning sequence
 *              intended to reduce heavy ghosting (burn-in) on the e-paper panel.
 *              Each cycle fills the whole screen with black and then with white,
 *              using a full refresh for both. The cleaning process runs for a
 *              configurable number of cycles, with a fixed delay between cycles
 *              to respect e-paper refresh limitations.
 *
 *              The cleaning routine performs multiple full updates, which may
 *              take several minutes depending on CLEAR_CYCLES and CYCLES_DELAY.
 *              When the sequence finishes, a confirmation message is rendered
 *              on the screen.
 *
 *              Do not interrupt power during the cleaning sequence. Use
 *              CYCLES_DELAY >= 5 seconds to avoid overstressing the panel and to
 *              allow refresh waveforms to complete properly. Burn-in/ghosting
 *              reduction effectiveness depends on the panel condition and the
 *              content that caused the artifact; multiple runs may be required
 *              for severe cases. Expected output is the panel repeatedly
 *              refreshing during the cleaning routine, followed by the message
 *              "Clearing done."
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
 * 2) Set CLEAR_CYCLES to the number of cleaning refresh cycles you want.
 * 3) Set CYCLES_DELAY (ms) between cycles (keep it >= 5000 ms).
 * 4) Upload the sketch and keep the device powered for the entire process.
 * 5) Wait until the screen shows "Clearing done."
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

#include "Inkplate.h" // Include Inkplate library to the sketch
Inkplate inkplate;    // Create object on Inkplate library

// Nubmer of clear cycles.
#define CLEAR_CYCLES 20

// Delay between clear cycles (in milliseconds)
// NOTE: cycles delay should not be smaller than 5 seconds
#define CYCLES_DELAY 5000

void setup()
{
    inkplate.begin();        // Init library (you should call this function ONLY ONCE)
    inkplate.clearDisplay(); // Clear any data that may have been in (software) frame buffer.

    int cycles = CLEAR_CYCLES;

    // Clean the screen by driving every pixel to black and then to white with full refreshes
    while (cycles)
    {
        inkplate.fillScreen(BLACK);
        inkplate.display();
        inkplate.fillScreen(WHITE);
        inkplate.display();

        delay(CYCLES_DELAY);
        cycles--;
    }

    // Print text when clearing is done.
    inkplate.clearDisplay();
    inkplate.setTextColor(BLACK);
    inkplate.setTextSize(3);
    inkplate.setCursor(22, 52);
    inkplate.print("Clearing done.");
    inkplate.display();
}

void loop()
{
    // Empty...
}
