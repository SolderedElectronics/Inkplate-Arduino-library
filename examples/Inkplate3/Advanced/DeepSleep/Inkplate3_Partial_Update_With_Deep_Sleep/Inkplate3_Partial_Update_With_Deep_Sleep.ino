/**
 **************************************************
 * @file        Inkplate3_Partial_Update_With_Deep_Sleep.ino
 * @brief       Partial e-paper update with ESP32 deep sleep for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to correctly use partial screen updates together
 *              with ESP32 deep sleep on Inkplate 3. The variables that change
 *              between updates are kept in RTC memory, so after waking up the
 *              sketch can draw the new screen and refresh only the changed
 *              pixels with partialUpdate().
 *
 *              Unlike the bigger Inkplate boards, the Inkplate 3 panel
 *              controller keeps the previous frame in its own RAM while the
 *              ESP32 is in deep sleep (the panel supply stays on). Because of
 *              that, there is no need to recreate the old screen after wake-up:
 *              just draw the new screen and call partialUpdate(true). A full
 *              refresh every 5-10 partial updates is recommended to maintain
 *              good image quality. Expected output: first boot performs a full
 *              refresh, subsequent wake-ups perform partial updates only, and
 *              the counter and decimal value increment after each deep sleep
 *              cycle.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      None
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) After the first full refresh, the device enters deep sleep.
 * 4) Every 10 seconds the ESP32 wakes up, updates variables, draws the new
 *    screen and performs a partial update.
 * 5) Observe changing values on the display after each wake cycle.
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
#include <rom/rtc.h>  // Include ESP32 library for RTC (needed for rtc_get_reset_reason() function)

#define uS_TO_S_FACTOR 1000000ULL // Conversion factor for micro seconds to seconds
#define TIME_TO_SLEEP  10         // Time how long ESP32 will be in deep sleep (in seconds). In this case 10 seconds.

// Do a full refresh after this many partial updates to clear ghosting
#define FULL_REFRESH_EVERY 10

Inkplate display; // Create an object on Inkplate library

// Counter variable (stored in RTC RAM that stores variable even if deep sleep is used)
// Variables that are changed after each partial update have to be stored in RTC RAM
RTC_DATA_ATTR int counter = 0;
RTC_DATA_ATTR float decimal = PI;

void setup()
{
    display.begin(); // Init Inkplate library (you should call this function ONLY ONCE)

    if (rtc_get_reset_reason(0) == DEEPSLEEP_RESET) // Check if ESP32 is reseted by deep sleep or power up / user manual
                                                    // reset (or some other reason)
    {
        counter++; // Update variable / variables
        decimal *= 1.23;
        display.clearDisplay(); // Clear everything in buffer
        createScreen();         // Create new screen with new variables

        // The panel still holds the previous frame, so a partial update can be used right away.
        // Every FULL_REFRESH_EVERY wake-ups do a full refresh to remove ghosting.
        if (counter % FULL_REFRESH_EVERY == 0)
        {
            display.display();
        }
        else
        {
            display.partialUpdate(true); // Partial update of screen. (Use forced partial update only in this
                                         // scenario, otherwise YOU CAN DAMAGE YOUR SCREEN)
        }
    }
    else // If is not deep sleep reset, that must be some thing else, so use normal update procerude (full screen
         // update)
    {
        display.clearDisplay();
        createScreen(); // Function that contains everything that has to be written on screen
        display.display();
    }
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP *
                                  uS_TO_S_FACTOR); // Set EPS32 to be woken up in 10 seconds (in this case)

    esp_deep_sleep_start(); // Put ESP32 into deep sleep (low power mode)
}

void loop()
{
    // Nothing should be here while using deep sleep!
}

void createScreen()
{
    display.setTextColor(BLACK);
    display.setTextSize(1); // Default font, 6x8 px per char
    display.setCursor(10, 20);
    display.print("Inkplate 3 partial update with deep sleep");
    display.setTextSize(2);           // Set font to be scaled up two times
    display.setCursor(10, 60);        // Set text cursor @ X = 10, Y = 60
    display.print("First var: ");     // Write first variable to buffer
    display.print(counter, DEC);
    display.setCursor(10, 90);        // Set text cursor @ X = 10, Y = 90
    display.print("Second var: ");    // Write second variable to buffer (use two decimals places)
    display.print(decimal, 2);
}
