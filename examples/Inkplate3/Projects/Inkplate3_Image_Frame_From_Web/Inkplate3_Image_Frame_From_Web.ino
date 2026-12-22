/**
 **************************************************
 * @file        Inkplate3_Image_Frame_From_Web.ino
 * @brief       Web image frame example using LoremFlickr random images (Inkplate 3).
 *
 * @details     Demonstrates how to use Inkplate 3 as a simple "image frame"
 *              by downloading an image from the web, rendering it on the
 *              e-paper display, and then entering deep sleep to save power.
 *              The sketch requests a random image (296x128, the screen size)
 *              from LoremFlickr, extracts the final redirected image URL, and
 *              draws it on the Inkplate with dithering, since the panel is
 *              black and white only.
 *
 *              Deep sleep restarts the program on every wake-up. The LoremFlickr
 *              endpoint returns a redirect, so the sketch extracts the final
 *              image URL before downloading and rendering. The sleep interval
 *              in this sketch is set to 15 minutes. Expected output is a
 *              randomly selected, dithered image on the Inkplate screen, with
 *              the device sleeping after drawing to reduce power consumption.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      Stable WiFi Internet connection
 * - Serial:     115200 baud (optional)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Enter your WiFi SSID and password (ssid, password) in the sketch.
 * 3) Upload the sketch to Inkplate 3.
 * 4) The board connects to WiFi, fetches a random image URL, and displays it.
 * 5) The device enters deep sleep and wakes periodically to refresh the image.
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
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// Create an object on Inkplate library (Inkplate 3 is always black and white)
Inkplate display;

const char ssid[] = "your ssid";    // Your WiFi SSID
const char *password = "your password"; // Your WiFi password

void setup()
{
    Serial.begin(115200);
    display.begin();
    display.setTextColor(BLACK);

    // Join wifi
    display.connectWiFi(ssid, password);
    Serial.println("joined wifi");
    char url[256];  // Buffer that will hold the final resolved image url

    // Get the final image URL (resolve HTTP redirect) 
    imageUrl(url);
    Serial.println(url);

    // Download and draw the JPEG image directly from the web
    // Dithering is on, so the photo is converted to a black and white dot pattern
    // Function returns 1 on success and 0 on failure
    Serial.println(display.image.drawJpegFromWeb(url, 0, 0, true, false));
    display.display();

    Serial.println("Going to sleep");

    // Activate wakeup timer
    esp_sleep_enable_timer_wakeup(15ll * 60 * 1000 * 1000);

    // Start deep sleep (this function does not return). Program stops here.
    esp_deep_sleep_start();
}

void loop()
{
    // Never here, as deepsleep restarts esp32
}

void imageUrl(char *out)
{
    // Request an image the exact size of the Inkplate 3 screen (296x128)
    const char *startUrl = "http://loremflickr.com/296/128";

    // For HTTPS targets (redirect), we’ll use a secure client.
    WiFiClientSecure secure;
    secure.setInsecure();           // quick test; later replace with proper CA

    HTTPClient http;

    const char* keys[] = {"Location"};
    http.collectHeaders(keys, 1);
    http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
    http.setTimeout(15000);
    http.setUserAgent("Mozilla/5.0");   // some CDNs are picky

    // Use plain begin for the initial http:// request
    if (!http.begin(startUrl)) {
        strcpy(out, startUrl);
        return;
    }

    int code = http.GET();
    Serial.printf("HTTP code: %d\n", code);
    if (code < 0) {
        Serial.printf("HTTP error: %s\n", http.errorToString(code).c_str());
        strcpy(out, startUrl);
        http.end();
        return;
    }

    String loc = http.header("Location");
    if (loc.length() == 0) loc = http.getLocation();
    http.end();

    if (loc.length() == 0) {
        strcpy(out, startUrl);
        return;
    }

    if (loc.startsWith("/"))  loc = String("http://loremflickr.com") + loc;
    if (loc.startsWith("//")) loc = String("http:") + loc;

    // If redirected URL is https://, sanity check we can connect to it
    if (loc.startsWith("https://")) {
        HTTPClient https;
        https.setTimeout(15000);
        https.setUserAgent("Mozilla/5.0");
        if (!https.begin(secure, loc)) {
            Serial.println("https begin failed");
        } else {
            int c2 = https.GET();
            Serial.printf("Redirect HTTPS test code: %d (%s)\n", c2, https.errorToString(c2).c_str());
            https.end();
        }
    }

    strncpy(out, loc.c_str(), 255);
    out[255] = 0;
}
