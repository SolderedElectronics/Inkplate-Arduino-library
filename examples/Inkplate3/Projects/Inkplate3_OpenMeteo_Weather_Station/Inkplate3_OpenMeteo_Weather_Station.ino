/**
 **************************************************
 * @file        Inkplate3_OpenMeteo_Weather_Station.ino
 * @brief       Fetches weather data from the Open-Meteo API and displays a
 *              weather-station style dashboard, then deep-sleeps.
 *
 * @details     This example demonstrates how to build a low-power weather
 *              dashboard on Inkplate 3 using Open-Meteo as the data source.
 *              On boot, the ESP32 attempts to connect to WiFi (with a timeout).
 *              If the connection succeeds, the device sets local time via NTP
 *              (configTime) using a configurable UTC offset, then requests
 *              current/forecast weather data for the configured latitude and
 *              longitude.
 *
 *              The fetched data is rendered using a GUI helper (Gui) that draws
 *              a background and places weather values into a layout made for
 *              the 296x128 screen: a header with the city and last refresh
 *              time, the current weather with a 48x48 icon, additional info
 *              (feels like, wind, UV, precipitation, sunrise, sunset) and a
 *              7-day forecast row with 24x24 icons. If WiFi or API access
 *              fails, the GUI displays a dedicated error screen instead of the
 *              dashboard.
 *
 *              The panel is black/white and every update is a full refresh.
 *              After drawing, the ESP32 enters deep sleep for a fixed interval
 *              to save power. Deep sleep resets the ESP32, so the sketch reruns
 *              setup() and fetches fresh data after every wake-up.
 *
 *              The WiFi connection uses a fixed timeout, so poor signal or
 *              captive portals can prevent connection and trigger the WiFi error
 *              screen. NTP time uses a simple UTC offset (timeZone) and daylight
 *              saving time is not automatically handled unless your
 *              configuration accounts for it. API and JSON handling is
 *              implemented in the provided src/ modules; very large responses or
 *              connectivity issues may require tuning timeouts/buffers.
 *
 *              Expected output: a weather dashboard showing weather values for
 *              the configured coordinates plus the city name; a WiFi error
 *              screen if WiFi fails; an API error screen if the API request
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
 * 2) Enter your WiFi SSID/password and set your location (timeZone UTC offset,
 *    latitude, longitude). Optionally set myCity (display only), metricUnits
 *    (true for metric, false for Imperial) and ntpServer.
 * 3) Upload the sketch to Inkplate 3 and open Serial Monitor (115200) for logs.
 * 4) On boot, the device connects to WiFi, syncs time via NTP, fetches weather,
 *    and renders the dashboard.
 * 5) The board deep-sleeps for ~30 minutes, then wakes and refreshes the data.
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

#include "src/includes.h" // Include necessary libraries and dependencies for Inkplate and networking

// --- WiFi Configuration ---
const char *ssid = "your ssid";
const char *password = "your password";

// --- User and Location Info ---
String myCity = "Osijek";       // City name to be displayed on screen
int timeZone =
    2; // timeZone is the number in (UTC + number) in your time zone UTC + 2 for Osijek, UTC - 4 for New York City
float latitude = 45.5550;  // Latitude of the city
float longitude = 18.6955; // Longitude of the city

bool metricUnits = true;  // set this to false if you wish to use Imperial units

const char* ntpServer = "pool.ntp.org";  // in case you want to use a different one

// --- Device and Data Objects ---
Inkplate inkplate;                   // Create Inkplate display object (black and white panel)
NetworkFunctions network;            // Network utility for weather fetching
NetworkFunctions::UserInfo userInfo; // Structure to hold user info (city, last updated, etc.)
WeatherData weatherData;             // Structure to hold fetched weather data
Gui gui(inkplate);                   // Drawing visuals and info

// --- Deep Sleep Configuration ---
#define uS_TO_S_FACTOR 1000000ULL // Convert microseconds to seconds
#define TIME_TO_SLEEP  1800    // Sleep time: 1800 seconds = 30 minutes

// --- Main Setup: Runs Once on Boot ---
void setup()
{
    Serial.begin(115200);    // Initialize serial monitor for debugging
    inkplate.begin();        // Start the Inkplate display
    inkplate.clearDisplay(); // Clear the screen

    // Attempt to connect to WiFi
    const unsigned long timeout = 30000;
    unsigned long startTime = millis();
    bool connected = false;

    while (!connected && (millis() - startTime) < timeout)
    {
        connected = inkplate.connectWiFi(ssid, password, 10, true);
    }

    // If WiFi failed, display error message
    if (!connected)
    {
        gui.wifiError();
    }
    else
    {
        configTime(timeZone * 3600, 0, ntpServer); // Set local time via NTP server
        // Gather city info (Inkplate 3 has no battery measurement)
        userInfo.city = myCity;
        userInfo.useMetric = metricUnits;

        // Fetch weather data for specified coordinates
        network.fetchWeatherData(&weatherData, &userInfo, &latitude, &longitude);

        // Display if weather API call fails
        if (userInfo.apiError)
        {
            gui.apiError();
        }
        else
        {
            // Success: draw UI and data
            gui.drawBackground();
            gui.displayWeatherData(&weatherData, &userInfo);
        }
    }

    // Sleep to save power; wakes every 30 minutes
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP *
                                  uS_TO_S_FACTOR); // Activate wake-up timer -- wake up after 30mins here
    esp_deep_sleep_start();                        // Put ESP32 into deep sleep.
}

void loop()
{
    // Nothing to do here - main logic runs once in setup()
}
