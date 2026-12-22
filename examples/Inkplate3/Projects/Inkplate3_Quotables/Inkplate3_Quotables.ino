/**
 **************************************************
 * @file        Inkplate3_Quotables.ino
 * @brief       Fetches a random quote from the Quotables API over WiFi, displays
 *              it in black/white, then deep-sleeps between updates.
 *
 * @details     This example demonstrates making a simple HTTPS/HTTP API request
 *              to a public endpoint that does not require an API key, parsing a
 *              JSON response with ArduinoJson, and rendering the extracted text
 *              on Inkplate 3.
 *
 *              On boot, the ESP32 connects to WiFi using Inkplate's helper.
 *              It then repeatedly requests a new quote via QuotablesNetwork
 *              until valid data is received. The quote is drawn inside a text
 *              box using a monospace font (up to 5 lines of 25 characters on
 *              the 296x128 screen, longer quotes end with "..."), and the
 *              author name is placed in the lower-right corner. The panel is
 *              black/white and is updated with a full refresh.
 *
 *              After displaying the quote, the ESP32 enters deep sleep for a
 *              configurable interval (default 300 seconds). Deep sleep resets
 *              the ESP32, so the sketch restarts from setup() on every wake-up
 *              and no state is preserved. If WiFi connection fails, an error
 *              message is shown and the device sleeps briefly before retrying.
 *
 *              The networking layer extracts only the required fields (quote and
 *              author) from the JSON response; ArduinoJson capacity may need
 *              adjustment if the response format changes. DELAY_S is expressed
 *              in microseconds for esp_sleep_enable_timer_wakeup().
 *
 *              Expected output: a quote rendered in a monospace font with the
 *              author signature at the bottom-right (prefixed with a dash),
 *              Serial output showing retry progress while fetching data, and an
 *              on-screen error message followed by a short retry sleep if WiFi
 *              fails.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      WiFi Internet connection
 * - Library:    ArduinoJson (Arduino Library Manager)
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Enter your WiFi SSID and password (ssid, pass) in the sketch.
 * 3) Upload the sketch and open Serial Monitor at 115200 baud (optional).
 * 4) After connecting, a random quote and author are fetched and displayed.
 * 5) The board deep-sleeps for ~5 minutes, then wakes to fetch a new quote.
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

//---------- CHANGE HERE  -------------:

// Put in your ssid and password
char ssid[] = "your ssid";
char pass[] = "your password";

//----------------------------------

// Include Inkplate library to the sketch
#include "Inkplate.h"

// Include fonts used
#include "Fonts/FreeMonoBold9pt7b.h"

// Our networking functions, declared in Network.cpp
#include "QuotablesNetwork.h"
#include "driver/rtc_io.h" // Include ESP32 library for RTC pin I/O (needed for rtc_gpio_isolate() function)
#include <rom/rtc.h>       // Include ESP32 library for RTC (needed for rtc_get_reset_reason() function)

// create object with all networking functions
NetworkFunctions network;

// create display object
Inkplate display;

// Delay between API calls in seconds, 300 seconds is 5 minutes
// Since the function this is used in expects time in microseconds,
// we have to multiply with 1000000
#define DELAY_S 300 * 1000000
#define DELAY_WIFI_RETRY_SECONDS 5
// Our functions declared below setup and loop
void drawAll();

char quote[128]; // Buffer to store quote
char author[64];

void setup()
{
    // Begin serial communitcation, sed for debugging
    Serial.begin(115200);

    // Initial display settings
    display.begin();
    display.setTextColor(BLACK);
    display.setTextWrap(false);
    display.clearDisplay();
    display.display();

    // Try connecting to a WiFi network.
    // Parameters are network SSID, password, timeout in seconds and whether to print to serial.
    // If the Inkplate isn't able to connect to a network stop further code execution and print an error message.
    if (!display.connectWiFi(ssid, pass, WIFI_TIMEOUT, true))
    {
        //Can't connect to netowrk
        // Clear display for the error message
        display.clearDisplay();
        // Set the font size;
        display.setTextSize(1);
        // Set the cursor positions and print the text.
        display.setCursor(10, display.height() / 2 - 10);
        display.print(F("Unable to connect to "));
        display.println(F(ssid));
        display.setCursor(10, display.height() / 2 + 4);
        display.println(F("Please check SSID and PASS!"));
        // Display the error message on the Inkplate and go to deep sleep
        display.display();
        esp_sleep_enable_timer_wakeup(1000000ULL * DELAY_WIFI_RETRY_SECONDS);
        (void)esp_deep_sleep_start();
    }

    Serial.print("Retrying retriving data");
    while (!network.getData(quote, author))
    {
        Serial.print('.');
        delay(1000);
    }

    display.clearDisplay();
    // Draw the quote inside a textbox element
    // FreeMonoBold9pt7b is 11 px per character and 18 px per line, so this box fits 5 lines of 25 characters
    display.drawTextBox(10, 16, display.width() - 10, 16 + 5 * 18 + 1, quote, 1, &FreeMonoBold9pt7b, 18, false, 15);

    //Print the author in the bottom right corner
    uint16_t w, h;
    int16_t x, y;
    display.getTextBounds(author, 0, 0, &x, &y, &w, &h);
    display.setCursor(display.width() - w - 20, display.height() - 6); // Set cursor to fit author name in lower right corner
    display.print("-");
    display.println(author); // Print author
    display.display();

    // Go to sleep before checking again
    esp_sleep_enable_timer_wakeup(DELAY_S);
    (void)esp_deep_sleep_start();
}

void loop()
{
    // Never here
}
