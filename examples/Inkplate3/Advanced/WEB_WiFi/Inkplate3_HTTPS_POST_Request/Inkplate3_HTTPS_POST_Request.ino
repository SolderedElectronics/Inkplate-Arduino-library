/**
 **************************************************
 * @file        Inkplate3_HTTPS_POST_Request.ino
 * @brief       HTTPS POST request example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to connect Inkplate 3 to a WiFi network and
 *              send an HTTPS POST request with a JSON payload. The example uses
 *              the JSONPlaceholder fake REST API to test request/response flow
 *              and prints the HTTP status code and response body to the Serial
 *              Monitor.
 *
 *              The example uses HTTPS without certificate validation via
 *              client.setInsecure(), which is convenient for demos and testing
 *              but not recommended for production use. JSONPlaceholder is a fake
 *              API: the response looks real, but data is not persisted. For real
 *              APIs you may need authentication headers (API keys, tokens) and
 *              additional fields. Expected output is a short message on the
 *              display prompting you to open the Serial Monitor, where the WiFi
 *              connection status, HTTP status code and response body are shown.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      Stable WiFi Internet connection
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Enter your WiFi SSID and password (ssid, pass) in the sketch.
 * 3) Upload the sketch to Inkplate 3.
 * 4) Open Serial Monitor (115200 baud).
 * 5) The board connects to WiFi and periodically sends an HTTPS POST request.
 * 6) Observe the returned status code and response payload in Serial Monitor.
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
#include "ArduinoJson.h"
#include "HTTPClient.h"
#include "Inkplate.h"
#include "WiFi.h"
#include "WiFiClientSecure.h"

// Enter your WiFi credentials
const char *ssid = "";
const char *pass = "";

// Specify the API URL to send a POST request
const char *apiUrl = "https://jsonplaceholder.typicode.com/posts";

// Specify the delay time between 2 POST requests in milliseconds
#define DELAY_BETWEEN_REQUESTS 10000 // Here is 10 seconds

// Create objects from included libraries
WiFiClientSecure client;
HTTPClient http;
Inkplate display; // Create object on Inkplate library, the panel is always 1-bit (BW)

void setup()
{
    // Init serial communication
    Serial.begin(115200);

    // Init library (you should call this function ONLY ONCE)
    display.begin();

    // Clear the display and print message
    display.clearDisplay();
    display.setTextColor(BLACK);
    display.setTextSize(2); // 24 characters per line on 296x128
    display.println("HTTPS POST Request");
    display.println("example");
    display.println();

    display.setTextSize(1); // 49 characters per line, break the message manually between words
    display.println("Open Serial Monitor at 115200 baud rate");
    display.println("to see what's happening");
    display.display();

    // Connect to WiFi
    WiFi.begin(ssid, pass);
    Serial.println("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(500);
    }
    Serial.println();
    Serial.print("Connected to WiFi with IP address ");
    Serial.println(WiFi.localIP());

    // Use https but don't use a certificate
    client.setInsecure();
}

void loop()
{
    // Init HTTP client with secure wifi client and the API URL
    http.begin(client, apiUrl);

    // Add header. In your case maybe you must add more depending on your API
    http.addHeader("Content-Type", "application/json");

    // Create a JSON document for serializing data
    const size_t CAPACITY = JSON_OBJECT_SIZE(2);
    StaticJsonDocument<CAPACITY> doc;

    // Convert the JSON document to a JSON object in order to add data
    JsonObject object = doc.to<JsonObject>();

    // Add data in the JSON object
    // Add some title
    object["title"] = "Hello Inkplate";

    // Add some random number from 0 to 100
    // In the same way, you can add some sensor readings or something similar
    object["sensor_reading"] = random(100);

    // Serialize the JSON object with your data to a JSON document for sending
    char jsonOutput[128];
    serializeJson(doc, jsonOutput);

    // Send the POST request and save returned code
    int httpCode = http.POST(String(jsonOutput));

    // If the code is smaller than 0, something went wrong
    if (httpCode > 0)
    {
        // Get the string returned by the HTTPS request and print the response
        String payload = http.getString();
        Serial.println("Status code: " + String(httpCode));
        Serial.println(payload);

        // End connection
        http.end();
    }
    else
    {
        Serial.println("Error on HTTPS request");
    }

    // Wait for sending next request
    delay(DELAY_BETWEEN_REQUESTS);
}
