/**
 **************************************************
 * @file        Inkplate6COLOR_Weather_Station_Sleep.ino
 * @brief       Show the current weather and the battery voltage on the Inkplate
 *              6COLOR, then sleep for an hour and update it again.
 *
 * @details     The WakeUp button updates it straight away. Connection: none, the
 *              screen is on the board. Power over USB-C or a Li-ion battery.
 *              Needs Wi-Fi.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch, and
 *               the ArduinoJson library from the Library Manager
 * - Serial:     Required, 115200 baud
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate Boards, select "Soldered Inkplate 6COLOR"
 *    from Tools -> Board.
 * 2) Upload the sketch to Inkplate 6COLOR.
 * 3) The sketch runs as described above.
 *
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/6color/quick-start-guide/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-17
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATECOLOR
#error "Wrong board selection for this example, please select Soldered Inkplate 6COLOR in the boards menu."
#endif

// Pull in Inkplate, the font file next to this sketch, Wi-Fi, web requests and JSON
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Your Wi-Fi name and password
#define ssid ""
#define pass ""

// The city to show the weather for. Use only its name, without spaces.
const char *city = "Osijek";

// Microseconds in one second
#define uS_TO_S_FACTOR 1000000ULL

// Seconds between two updates: one hour
#define TIME_TO_SLEEP 3600

// RTC memory keeps its content through deep sleep. It counts the updates.
RTC_DATA_ATTR int updates = 0;

Inkplate display;

// Turn the weather code of Open-Meteo into a few words
const char *describe(int code) {
  if (code == 0) return "Clear sky";
  if (code <= 3) return "Partly cloudy";
  if (code <= 48) return "Fog";
  if (code <= 57) return "Drizzle";
  if (code <= 67) return "Rain";
  if (code <= 77) return "Snow";
  if (code <= 82) return "Rain showers";
  if (code <= 86) return "Snow showers";
  return "Thunderstorm";
}

// Turn off the Wi-Fi and sleep until the next update or a press of the WakeUp button. The sketch ends here.
void goToSleep() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_36, LOW);
  esp_deep_sleep_start();
}

// Show a message, then sleep and try again at the next update
void fail(const char *message) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(30, 200);
  display.print(message);
  display.display();
  goToSleep();
}

// Ask a web address for JSON, as in "Show the weather"
bool getJson(String address, JsonDocument &document) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, address);
  if (http.GET() != 200) {
    http.end();
    return false;
  }
  DeserializationError error = deserializeJson(document, http.getString());
  http.end();
  return !error;
}

// Everything happens in setup(), because every wake-up starts the sketch again
void setup() {
  Serial.begin(115200);
  display.begin();
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  updates++;

  // Read the battery first, while the Wi-Fi is still off and draws no current
  float volts = display.readBattery();

  // Try the Wi-Fi for up to 30 seconds
  WiFi.begin(ssid, pass);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 60) {
    delay(500);
    tries++;
  }
  if (WiFi.status() != WL_CONNECTED) {
    fail("No Wi-Fi");
  }

  // Find the city, then ask for its weather
  JsonDocument place;
  if (!getJson("https://geocoding-api.open-meteo.com/v1/search?count=1&name=" + String(city), place) ||
      place["results"].isNull()) {
    fail("Could not look up the city");
  }
  float latitude = place["results"][0]["latitude"];
  float longitude = place["results"][0]["longitude"];

  JsonDocument weather;
  String weatherUrl = "https://api.open-meteo.com/v1/forecast?latitude=" + String(latitude, 4) +
                      "&longitude=" + String(longitude, 4) +
                      "&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code&timezone=auto";
  if (!getJson(weatherUrl, weather)) {
    fail("Could not get the weather");
  }
  float temperature = weather["current"]["temperature_2m"];
  int humidity = weather["current"]["relative_humidity_2m"];
  float wind = weather["current"]["wind_speed_10m"];
  int code = weather["current"]["weather_code"];

  // The time of this update, as Open-Meteo gives it: "2026-12-16T14:30". The last five characters are the time.
  String time = weather["current"]["time"];
  String updated = time.substring(time.length() - 5);
  Serial.printf("Update %d at %s: %.1f C, %s, battery %.2f V\n", updates, updated.c_str(), temperature, describe(code), volts);

  // The weather, as in "Show the weather", the city in blue
  display.clearDisplay();
  display.setTextSize(3);
  display.setTextColor(INKPLATE_BLUE);
  display.setCursor(40, 34);
  display.print(city);

  display.setTextSize(2);
  display.setTextColor(INKPLATE_BLACK);
  display.setCursor(40, 120);
  display.print("Temperature: ");
  display.print(temperature, 1);
  display.print(" C");
  display.setCursor(40, 174);
  display.print(describe(code));
  display.setCursor(40, 228);
  display.print("Humidity: ");
  display.print(humidity);
  display.print(" %");
  display.setCursor(40, 282);
  display.print("Wind: ");
  display.print(wind, 1);
  display.print(" km/h");

  // A strip at the bottom: the battery in green, or red when it is low, and the time of the update
  display.fillRect(0, 360, 600, 3, INKPLATE_BLACK);
  display.setTextSize(1);
  display.setTextColor(volts < 3.4 ? INKPLATE_RED : INKPLATE_GREEN);
  display.setCursor(40, 396);
  display.print("Battery: ");
  display.print(volts, 2);
  display.print(" V");
  display.setTextColor(INKPLATE_BLACK);
  display.setCursor(320, 396);
  display.print("Updated ");
  display.print(updated);
  display.print(" (");
  display.print(updates);
  display.print(")");

  display.display();
  goToSleep();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
