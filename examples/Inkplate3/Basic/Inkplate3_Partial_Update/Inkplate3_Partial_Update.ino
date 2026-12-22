/**
 **************************************************
 * @file        Inkplate3_Partial_Update.ino
 * @brief       Partial update text scrolling example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to use partial update functionality on the
 *              Inkplate 3 black & white e-paper display. The example scrolls a
 *              text string across the screen by updating only the changed
 *              areas using partialUpdate(). A full refresh is periodically
 *              forced (every N partial updates) to maintain good image quality.
 *
 *              Partial update is not done as the first refresh after power-up,
 *              the library does a full refresh instead. Perform a full refresh
 *              every 5-10 partial updates to maintain good picture quality.
 *              partialUpdate(_forced, leaveOn) takes two optional arguments:
 *              _forced is for advanced use (e.g. deep sleep workflows) to force
 *              a partial update, and leaveOn keeps the e-paper panel awake
 *              between updates for faster refreshes.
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
 * 3) The display performs an initial full refresh, then text scrolls across the
 *    screen using partial updates.
 * 4) A full refresh is automatically forced after a defined number of partial
 *    updates, reducing ghosting and maintaining display quality.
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
Inkplate display;     // Create an object on Inkplate library, Inkplate 3 is always in 1-bit mode (BW)

// Char array where you can store your text that will be scrolled.
const char text[] = "This is partial update on Inkplate 3 e-paper display! :)";

// This variable is used for moving the text (scrolling)
int offset;

// This variable is used to define the number of partial updates before doing a full update
int partialUpdates = 9;

void setup()
{
    display.begin();                    // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay();             // Clear frame buffer of display
    display.display();                  // Put clear image on display
    display.setTextColor(BLACK, WHITE); // Set text color to be black and background color to be white
    display.setTextSize(2);             // Set text to be 2 times bigger than classic 5x7 px text
    display.setTextWrap(false);         // Disable text wraping
    offset = display.width();           // Start the text at the right edge of the screen
    /*
    Set the number of partial updates before doing a full update
    This function forces a full update as the next update to ensure that the cycle of partial
    updates starts from a fully updated screen.
    The Inkplate class keeps a internal counter that increments every time partialUpdate() gets called.
    */
    display.setFullUpdateThreshold(partialUpdates);
}

void loop()
{
    // BASIC USAGE

    display.clearDisplay();        // Clear content in frame buffer
    display.setCursor(offset, 56); // Set new position for text
    display.print(text);           // Write text at new position

    /*
    //Updates changes parts of the screen without the need to refresh the whole display
    //partialUpdate(bool _forced, bool leaveOn)
        _forced     Can force partial update in deep sleep (for advanced use)
        leaveOn     If set to 1, the panel is not put to sleep after the update, so the next update is faster
    */
    display.partialUpdate(false, true);
    offset -= 10; // Move text into new position
    if (offset < 0)
        offset = display.width(); // Text is scrolled till the end of the screen? Get it back on the start!
    delay(500);                   // Delay between refreshes.
}
