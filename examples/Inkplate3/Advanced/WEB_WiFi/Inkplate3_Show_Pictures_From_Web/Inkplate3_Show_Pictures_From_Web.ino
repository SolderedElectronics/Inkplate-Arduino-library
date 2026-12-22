/**
 **************************************************
 * @file        Inkplate3_Show_Pictures_From_Web.ino
 * @brief       Download and display images from the web (Inkplate 3).
 *
 * @details     Demonstrates how to connect Inkplate 3 to a WiFi network,
 *              download images (JPG, BMP and PNG) from web URLs, and render
 *              them on the e-paper display using the Inkplate image drawing
 *              functions.
 *
 *              The example images are 212x104 px (made for Inkplate 2) and are
 *              drawn centered on the 296x128 screen. Color images are dithered
 *              to black and white. Supported BMP formats are Windows BMP with
 *              1/4/8/24-bit color depth. Images must fit the display; larger
 *              images are cropped. Make sure the URL points directly to the
 *              image file (no HTML redirect pages). Expected output is the
 *              three downloaded images shown one after another.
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
 * 3) Optionally change the image URLs (images up to 296x128 px).
 * 4) Upload the sketch to Inkplate 3.
 * 5) The board connects to WiFi, downloads the images, and displays them.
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
#include "HTTPClient.h"          //Include library for HTTPClient
#include "Inkplate.h"            //Include Inkplate library to the sketch
#include "WiFi.h"                //Include library for WiFi

// Enter your WiFi credentials
const char *ssid = "";
const char *pass = "";

// Example images are 212x104 px, this position centers them on the 296x128 screen
#define IMAGE_X 42
#define IMAGE_Y 12

Inkplate display; // Create an object on Inkplate library, the panel is always 1-bit (BW)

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

    // Draw the first image from web.
    // This image is already dithered, so the fourth parameter (dither) is false.
    // NOTE: Both drawImage methods allow for an optional fifth "invert" parameter. Setting this parameter to true
    // will flip all colors on the image, making black white and white black. This may be necessary when exporting
    // bitmaps from certain softwares.
    display.clearDisplay();
    if (!display.image.draw("https://raw.githubusercontent.com/SolderedElectronics/Inkplate-Arduino-library/"
                            "master/examples/Inkplate2/Advanced/WEB_WiFi/"
                            "Inkplate2_Show_Pictures_From_Web/cat_dithered.jpg",
                            IMAGE_X, IMAGE_Y, false, false))
    {
        // If is something failed (wrong url or unsupported format), write error message on the screen.
        display.setCursor(0, 0);
        display.println("Image open error");
    }
    display.display();
    delay(5000);

    // Draw the second image from web, this time using a HTTPClient to fetch the response manually.
    // This is a full color 24 bit bitmap, so it is dithered to black and white.
    HTTPClient http;
    // Set parameters to speed up the download process.
    http.getStream().setNoDelay(true);
    http.getStream().setTimeout(1);

    http.begin("https://raw.githubusercontent.com/SolderedElectronics/Inkplate-Arduino-library/"
               "master/examples/Inkplate2/Advanced/WEB_WiFi/"
               "Inkplate2_Show_Pictures_From_Web/car.bmp");

    display.clearDisplay();
    display.setCursor(0, 0);

    // Check response code.
    int httpCode = http.GET();
    if (httpCode == 200)
    {
        // Get the response length and make sure it is not 0.
        int32_t len = http.getSize();
        if (len > 0)
        {
            if (!display.image.drawBitmapFromWeb(http.getStreamPtr(), IMAGE_X, IMAGE_Y, len, true, false))
            {
                // If is something failed (wrong filename or wrong bitmap format), write error message on the screen.
                // REMEMBER! You can only use Windows Bitmap file with color depth of 1, 4, 8 or 24 bits with no
                // compression!
                display.println("Image open error");
                display.display();
            }
            display.display();
        }
        else
        {
            display.println("Invalid response length");
            display.display();
        }
    }
    else
    {
        display.println("HTTP error");
        display.display();
    }

    display.clearDisplay();
    delay(5000);

    // Try to load a PNG image and display it on e-paper, centered.
    // NOTE: Both drawPngFromWeb methods allow for an optional fifth "invert" parameter. Setting this parameter to
    // true will flip all colors on the image, making black white and white black. Fourth parameter will dither the
    // image.
    if (!display.image.draw("https://raw.githubusercontent.com/SolderedElectronics/Inkplate-Arduino-library/"
                            "master/examples/Inkplate2/Advanced/WEB_WiFi/"
                            "Inkplate2_Show_Pictures_From_Web/mountain.png",
                            IMAGE_X, IMAGE_Y, true, false))
    {
        // If is something failed (wrong filename or format), write error message on the screen.
        display.setCursor(0, 0);
        display.println("Image open error");
        display.display();
    }
    display.display();

    http.end();

    WiFi.mode(WIFI_OFF);
}

void loop()
{
    // Nothing...
}
