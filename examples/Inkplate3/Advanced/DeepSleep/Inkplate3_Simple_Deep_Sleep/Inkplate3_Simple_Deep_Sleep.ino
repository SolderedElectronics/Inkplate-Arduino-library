/**
 **************************************************
 * @file        Inkplate3_Simple_Deep_Sleep.ino
 * @brief       Simple deep sleep slideshow example for Soldered Inkplate 3.
 *
 * @details     Demonstrates low-power operation on Inkplate 3 using ESP32 deep
 *              sleep. On each wake-up (timer-based), the board redraws the screen
 *              with the next image in a small slideshow, performs a full display
 *              refresh, and then returns to deep sleep.
 *
 *              Deep sleep restarts the program from the beginning on every
 *              wake-up. ESP32 RAM contents are lost during deep sleep, only
 *              variables marked with RTC_DATA_ATTR are kept. The Inkplate 3
 *              panel is black and white only, so the images are 1-bit bitmaps
 *              (one bit per pixel, 1 = black). Expected output is a new image
 *              on the display every 20 seconds, looping through all provided
 *              images.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable (or battery for low-power testing)
 * - Extra:      Converted image header files (picture1.h, picture2.h, picture3.h)
 * - Serial:     Not required
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Optionally convert your own 3 images (max 296x128 px, 1-bit) using the
 *    Soldered Image Converter and include them as picture1.h, picture2.h,
 *    and picture3.h. Update the widths and heights below.
 * 3) Upload the sketch to Inkplate 3.
 * 4) The board shows an image, goes to deep sleep, and wakes up every
 *    20 seconds.
 * 5) After each wake-up, the next image is shown (loops through 3 images).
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

#include "Inkplate.h" // Include Inkplate library to the sketch
#include "picture1.h" // Include .h files of 3 pictures (1-bit bitmaps)
#include "picture2.h"
#include "picture3.h"

const uint8_t *pictures[] = {pic1, pic2, pic3}; // This array of pointers holds address of every picture in the memory,
                                                // so we can easly select it by selecting index in array
const int16_t w[] = {159, 148, 186};            // Widths of each picture
const int16_t h[] = {104, 104, 104};            // Heights of each picture

#define uS_TO_S_FACTOR 1000000ULL // Conversion factor for micro seconds to seconds
#define TIME_TO_SLEEP  20         // How long ESP32 will be in deep sleep (in seconds)
RTC_DATA_ATTR int slide = 0;

Inkplate display; // Create an object on Inkplate library

void setup()
{
    display.begin();        // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay(); // Clear frame buffer of display

    // Draw the selected picture in the center of the screen (296x128 px)
    display.image.draw(pictures[slide], (display.width() - w[slide]) / 2, (display.height() - h[slide]) / 2, w[slide],
                       h[slide], BLACK);
    display.display(); // Refresh the screen with new picture
    slide++; // Update counter for pictures. With this variable, we choose what picture is going to be displayed on
             // screen
    if (slide > 2)
        slide = 0; // We don't have more than 3 images, so roll back to zero

    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR); // Activate wake-up timer -- wake up after 20s here
    esp_deep_sleep_start();                                        // Put ESP32 into deep sleep. Program stops here.
}

void loop()
{
    // Nothing! If you use deep sleep, whole program should be in setup() because each time the board restarts, not in a
    // loop()! loop() must be empty!
}
