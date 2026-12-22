/**
 **************************************************
 * @file        Inkplate3_GIF_From_Web.ino
 * @brief       Download and play a GIF animation from the web (Inkplate 3).
 *
 * @details     Demonstrates how to connect Inkplate 3 to a WiFi network,
 *              download a GIF file from a URL, and play it back on the
 *              e-paper display using partial updates. The whole file is
 *              downloaded into a PSRAM buffer first, then played from there.
 *
 *              Inkplate 3 has a 296x128 black and white panel, so use a small
 *              GIF (128x128 is ideal, 296x128 at most). Colors are converted to
 *              black and white. The whole GIF file is held in PSRAM at once
 *              (like the other drawXFromWeb functions in this library), so make
 *              sure the file is small enough to fit. e-paper partial refresh
 *              takes far longer than a typical GIF frame delay, so actual
 *              playback speed is limited by the panel, not by the file.
 *              leaveOn (last argument, defaults to true) keeps the panel powered
 *              between frames instead of power-cycling it on every
 *              partialUpdate() call; pass false to power the panel down after
 *              each frame instead. Expected output is the GIF from gifUrl
 *              playing centered on the display, looping until reset or
 *              power-cycle.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      Available WiFi connection
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Enter your WiFi SSID and password in the sketch.
 * 3) Set gifUrl to a direct link to a GIF file (no HTML redirect pages),
 *    ideally 128x128 px. If your GIF has a different size, change GIF_WIDTH
 *    and GIF_HEIGHT so it gets centered.
 * 4) Upload the sketch to Inkplate 3.
 * 5) The board connects to WiFi, downloads the GIF, and loops it forever.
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

// Include needed libraries
#include "Inkplate.h" // Include Inkplate library to the sketch
#include "WiFi.h"     // Include library for WiFi

// Enter your WiFi credentials
const char *ssid = "";
const char *pass = "";

// Direct link to a GIF file (no HTML redirect pages)
const char *gifUrl = "";

// Size of the GIF in pixels, only used to center it on the 296x128 screen
#define GIF_WIDTH  128
#define GIF_HEIGHT 128

Inkplate display; // Create an object on Inkplate library, the panel is always 1-bit

void setup()
{
    display.begin();        // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay(); // Clear frame buffer of display
    display.display();      // Put clear image on display

    display.setTextSize(2); // Use larger text for easier readability
    display.print("Connecting to WiFi...");
    display.partialUpdate();

    // Connect to the WiFi network.
    WiFi.mode(WIFI_MODE_STA);
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        display.print(".");
        display.partialUpdate();
    }
    display.println("\nWiFi OK!\nDownloading...");
    display.partialUpdate();

    display.clearDisplay();

    // Download and play the GIF, looping forever, centered on the screen.
    if (!display.gif.playGifFromWeb(gifUrl, (display.width() - GIF_WIDTH) / 2, (display.height() - GIF_HEIGHT) / 2,
                                    false, true, 20, true))
    {
        // If something failed (bad URL, download error, unsupported/corrupt GIF), write an error on the screen.
        display.setTextColor(BLACK);
        display.setTextSize(2);
        display.setCursor(0, 0);
        display.println("GIF download/open error");
        display.display();
    }

    WiFi.mode(WIFI_OFF);
}

void loop()
{
    // Nothing...
}
