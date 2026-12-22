/**
 **************************************************
 * @file        Inkplate3_News.ino
 * @brief       Fetches latest news via NewsAPI.org over WiFi, renders headlines
 *              and descriptions in a newspaper layout, then deep-sleeps.
 *
 * @details     This example demonstrates a complete online-to-ePaper workflow
 *              on Inkplate 3. After boot, the ESP32 connects to WiFi, syncs
 *              time using NTP (required for timestamps and network services),
 *              then calls NewsAPI.org to retrieve a list of news items.
 *
 *              Parsed news entries (title + description) are laid out on the
 *              display using multiple fonts and text boxes: a centered "World
 *              News" header, a date/time row ("Date" and "Last update"), and a
 *              sequence of article blocks below. On the 296x128 screen there is
 *              room for two articles, each with a one line headline and a two
 *              line description. The panel is black/white and is updated with a
 *              full refresh; partial updates are not used.
 *
 *              After rendering, the ESP32 enters deep sleep for a fixed period
 *              (DELAY_MS). Deep sleep resets the ESP32, so the sketch restarts
 *              from setup() on every wake-up and fetches fresh headlines again.
 *
 *              Network reliability matters: API requests can fail due to
 *              connectivity, rate limits, or invalid credentials, and
 *              NewsAPI.org has usage limits depending on plan, so frequent
 *              polling may hit rate limits. Handle API key secrecy
 *              appropriately. TLS/HTTPS behavior depends on the networking
 *              implementation in src/Network.h; if certificates are not
 *              validated, treat it as demo-only and prefer proper certificate
 *              validation/pinning for production deployments.
 *
 *              Expected output: the e-paper display shows a "World News" page
 *              with current date / last update time and two news items
 *              (headline + description), while the Serial Monitor logs WiFi
 *              connection, time sync, fetch status and drawing progress for each
 *              news item.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      WiFi Internet connection, NewsAPI.org API key
 * - Library:    ArduinoJson (install via Library Manager if not present)
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Create an account at NewsAPI.org and generate an API key.
 * 3) Enter your WiFi SSID, password, API key and timeZone (UTC offset) in the
 *    "CHANGE HERE" section of the sketch.
 * 4) Upload the sketch and open Serial Monitor at 115200 baud.
 * 5) On boot, the device connects to WiFi, syncs time, fetches news, and draws
 *    the newspaper-style page.
 * 6) The board deep-sleeps for ~1 hour, then wakes and repeats the process.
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

// ---------- CHANGE HERE -------------
// Adjust your timezone (e.g., 2 means UTC+2)
int timeZone = 2;

// WiFi credentials (replace with your WiFi network details)
char ssid[] = "YourWiFiSSID";       // Replace with your WiFi SSID
char pass[] = "YourWiFiPassword";   // Replace with your WiFi password

// News API key (get one from https://newsapi.org/)
char api_key_news[] = "YourNewsAPIKey"; // Replace with your News API key
// ------------------------------------

// Include necessary libraries
#include "Inkplate.h"
#include "src/Network.h"

// Include necessary libraries for fonts
#include "Fonts/FreeSansBold9pt7b.h"
#include "Fonts/FreeSerifItalic12pt7b.h"

// Create network and display objects
NetworkFunctions network;
Inkplate inkplate; // Inkplate 3 is a black and white panel

// Constants for delays and refreshes
#define DELAY_MS (uint32_t)60 * 60 * 1000 // Delay between API calls (1 hour)
#define DELAY_WIFI_RETRY_SECONDS 10       // Delay for WiFi retry
#define DELAY_API_RETRY_SECONDS 10        // Delay for API retry

// Function declarations
void setTime();
void drawNews(struct news *entities);

void setup()
{
    // Initialize serial communication for debugging
    Serial.begin(115200);
    Serial.println(F("Starting Inkplate3_News example..."));

    // Initialize the display
    inkplate.begin();
    inkplate.setTextWrap(false);
    Serial.println(F("Display initialized."));

    // Connect to WiFi
    Serial.println(F("Setting WiFi credentials..."));
    network.setCredentials(ssid, pass, api_key_news);
    network.setTimeZone(timeZone);
    Serial.println(F("Connecting to WiFi..."));
    network.begin();

    // Set the current time
    Serial.println(F("Setting time..."));
    setTime();

    // Fetch news data and display it
    Serial.println(F("Fetching news data..."));
    struct news *entities = network.getData(inkplate);
    if (entities != nullptr)
    {
        Serial.println(F("News data fetched successfully. Drawing news..."));
        drawNews(entities);
    }
    else
    {
        Serial.println(F("Failed to fetch news data."));
        // Display an error message if fetching news fails
        inkplate.clearDisplay();
        inkplate.setCursor(10, 50);
        inkplate.setTextSize(2);
        inkplate.println(F("Failed to fetch news"));
        inkplate.display();
    }

    // Update the display
    Serial.println(F("Updating display..."));
    inkplate.display();

    // Enter deep sleep until the next update
    Serial.println(F("Entering deep sleep..."));
    esp_sleep_enable_timer_wakeup(1000 * DELAY_MS);
    esp_deep_sleep_start();
}

// Function to draw news items on the display
void drawNews(struct news *entities)
{
    inkplate.setRotation(1); // Landscape mode (296x128), use 3 if it's upside down

    // Display the title "World News", centered
    int16_t x1, y1;
    uint16_t w, h;
    inkplate.setFont(&FreeSerifItalic12pt7b);
    inkplate.getTextBounds("World News", 0, 0, &x1, &y1, &w, &h);
    inkplate.setCursor((inkplate.width() - w) / 2 - x1, 18);
    inkplate.print("World News");

    // Draw a dividing line below the title
    int xStart = inkplate.width() * 0.05;
    int xEnd = inkplate.width() * 0.95;
    for (int lineY = 22; lineY < 24; lineY++)
    {
        inkplate.drawLine(xStart, lineY, xEnd, lineY, BLACK);
    }

    // Display the current date and time
    struct tm timeInfo;
    time_t nowSec;
    inkplate.getNTPEpoch(&nowSec, timeZone);
    while (nowSec < 8 * 3600 * 2)
    {
        delay(500);
        yield();
        nowSec = time(nullptr);
    }
    localtime_r(&nowSec, &timeInfo); // Local time, timeZone is applied by getNTPEpoch()

    // Prepare date and time strings
    char dateStr[20];
    char updateStr[20];
    sprintf(dateStr, "Date : %02d.%02d.%04d",
            timeInfo.tm_mday,
            timeInfo.tm_mon + 1,
            timeInfo.tm_year + 1900);

    sprintf(updateStr, "Last update : %02d:%02d",
            timeInfo.tm_hour,
            timeInfo.tm_min);

    // Default 6x8 px font for the date row
    inkplate.setFont(NULL);
    inkplate.setTextSize(1);

    // Y position for the row (top of the text)
    int yPos = 27;

    // Print date left-aligned
    inkplate.setCursor(xStart, yPos);
    inkplate.print(dateStr);

    // Default font is 6 px per character, use it for right alignment
    int updateStrWidth = strlen(updateStr) * 6;
    int xRight = xEnd - updateStrWidth;

    // Print 'Last update' right-aligned
    inkplate.setCursor(xRight, yPos);
    inkplate.print(updateStr);

    // Draw a line below the date
    for (int lineY = 37; lineY < 39; lineY++)
    {
        inkplate.drawLine(xStart, lineY, xEnd, lineY, BLACK);
    }

    // Render news items
    int startY = 42;     // Top of the first news item
    int boxHeight = 34;  // One headline line + two description lines
    int boxSpacing = 6;  // Space between news items
    int leftMargin = 8;
    int rightMargin = 8;
    int maxBoxes = (inkplate.height() - startY) / (boxHeight + boxSpacing);

    for (int i = 0; i < maxBoxes && entities[i].title != nullptr && entities[i].description != nullptr; i++)
    {
        Serial.printf("Drawing news item %d...\n", i + 1);
        Serial.printf("Title: %s\n", entities[i].title);
        Serial.printf("Description: %s\n", entities[i].description);

        int y0 = startY + i * (boxHeight + boxSpacing);

        // Draw the title, one line, the cursor is the text baseline for this font
        inkplate.drawTextBox(leftMargin, y0 + 12, inkplate.width() - rightMargin, y0 + 12 + 16 + 1,
                             entities[i].title, 1, &FreeSansBold9pt7b, 16, false, 14);

        // Draw the description, two lines in the default 6x8 px font
        inkplate.drawTextBox(leftMargin, y0 + 16, inkplate.width() - rightMargin, y0 + 16 + 2 * 10 + 1,
                             entities[i].description, 1, NULL, 10, false, 8);
    }
}

void setTime()
{
    struct tm timeInfo;
    time_t nowSec;
    inkplate.getNTPEpoch(&nowSec, timeZone);
    while (nowSec < 8 * 3600 * 2)
    {
        delay(500);
        yield();
        nowSec = time(nullptr);
    }
    localtime_r(&nowSec, &timeInfo); // Local time, timeZone is applied by getNTPEpoch()
    Serial.print(F("Current time: "));
    Serial.print(asctime(&timeInfo));
}

void loop()
{
    // Not used
}
