#include "Gui.h"
#include "Network.h"
#include "WeatherData.h"
#include <Arduino.h>
#include <Inkplate.h>

// all the weather icons, 48x48 px
#include "binary_Icons/icon_s_clear_sky.h"
#include "binary_Icons/icon_s_fog.h"
#include "binary_Icons/icon_s_gray.h"
#include "binary_Icons/icon_s_moon.h"
#include "binary_Icons/icon_s_partly_cloudy.h"
#include "binary_Icons/icon_s_rain.h"
#include "binary_Icons/icon_s_snow.h"
#include "binary_Icons/icon_s_storm.h"

// small weather icons for the weekly forecast, 24x24 px
#include "binary_Icons/icon_xs_clear_sky.h"
#include "binary_Icons/icon_xs_fog.h"
#include "binary_Icons/icon_xs_gray.h"
#include "binary_Icons/icon_xs_partly_cloudy.h"
#include "binary_Icons/icon_xs_rain.h"
#include "binary_Icons/icon_xs_snow.h"
#include "binary_Icons/icon_xs_storm.h"

// font
#include "fonts/FreeSansBold9pt7b.h"
#include "fonts/FreeSansBold12pt7b.h"

// Layout of the 296x128 screen
#define HEADER_HEIGHT 16 // Black bar with city, date and refresh time
#define FORECAST_Y    78 // Top of the weekly forecast row
#define DETAILS_X     182 // X position of the additional info column

Gui::Gui(Inkplate &inkplate) : inkplate(inkplate)
{
}

void Gui::drawBackground()
{
    inkplate.clearDisplay();

    // main info header
    inkplate.fillRect(0, 0, inkplate.width(), HEADER_HEIGHT, BLACK);

    // weekly forecast separator
    inkplate.drawFastHLine(0, FORECAST_Y - 2, inkplate.width(), BLACK);
}

void Gui::wifiError()
{
    inkplate.clearDisplay();
    inkplate.setTextColor(BLACK);
    inkplate.setFont(&FreeSansBold9pt7b);
    inkplate.setCursor(10, 50);
    inkplate.print("WiFi connection failed.");
    inkplate.setCursor(10, 80);
    inkplate.print("Check credentials or try again.");
    inkplate.display();
}

void Gui::apiError()
{
    inkplate.clearDisplay();
    inkplate.setTextColor(BLACK);
    inkplate.setFont(&FreeSansBold9pt7b);
    inkplate.setCursor(10, 50);
    inkplate.print("HTTP request failed.");
    inkplate.setCursor(10, 80);
    inkplate.print("Check API URL or try again.");
    inkplate.display();
}

// Print text in the default font, centered around centerX
void Gui::printCentered(const String &text, int centerX, int y)
{
    inkplate.setCursor(centerX - (text.length() * 6) / 2, y);
    inkplate.print(text);
}

// Weather Icons based on open-meteo api code
const uint8_t *Gui::getWeatherIcon(int code)
{
    switch (code)
    {
    case 0:
        return icon_s_clear_sky;
    case 1:
    case 2:
    case 3:
        return icon_s_partly_cloudy;
    case 45:
    case 48:
        return icon_s_fog;
    case 51:
    case 53:
    case 55:
    case 56:
    case 57:
    case 61:
    case 63:
    case 65:
    case 66:
    case 67:
    case 80:
    case 81:
    case 82:
        return icon_s_rain;
    case 71:
    case 73:
    case 75:
    case 77:
    case 85:
    case 86:
        return icon_s_snow;
    case 95:
    case 96:
    case 99:
        return icon_s_storm;
    default:
        return icon_s_gray;
    }
}

// Same as getWeatherIcon(), but returns the 24x24 px version
const uint8_t *Gui::getSmallWeatherIcon(int code)
{
    const uint8_t *icon = getWeatherIcon(code);
    if (icon == icon_s_clear_sky)
        return icon_xs_clear_sky;
    if (icon == icon_s_partly_cloudy)
        return icon_xs_partly_cloudy;
    if (icon == icon_s_fog)
        return icon_xs_fog;
    if (icon == icon_s_rain)
        return icon_xs_rain;
    if (icon == icon_s_snow)
        return icon_xs_snow;
    if (icon == icon_s_storm)
        return icon_xs_storm;
    return icon_xs_gray;
}

// --- Display All Weather Data ---
void Gui::displayWeatherData(WeatherData *weatherData, NetworkFunctions::UserInfo *userInfo)
{
    inkplate.setTextSize(1);

    // Section 1: Header with city, date and last refresh time (white on black)
    inkplate.setFont(&FreeSansBold9pt7b);
    inkplate.setTextColor(WHITE);
    inkplate.setCursor(4, 13);
    inkplate.print(userInfo->city);

    inkplate.setFont(NULL);
    String updated = userInfo->lastUpdatedDate + " " + userInfo->lastUpdatedTime;
    inkplate.setCursor(inkplate.width() - updated.length() * 6 - 4, 4);
    inkplate.print(updated);

    // Section 2: Main info, current weather icon, temperature and description
    inkplate.setTextColor(BLACK);
    // Clear sky at night shows the moon instead of the sun
    const uint8_t *mainIcon = getWeatherIcon(weatherData->weatherCode);
    if (!weatherData->isDay && mainIcon == icon_s_clear_sky)
        mainIcon = icon_s_moon;
    inkplate.drawBitmap(4, HEADER_HEIGHT + 6, mainIcon, 48, 48, BLACK);

    inkplate.setFont(&FreeSansBold12pt7b);
    inkplate.setCursor(58, 38);
    inkplate.print(weatherData->currentTemp, 1);
    inkplate.print(userInfo->temperatureLabel);

    // Description can be long, so it gets up to two lines of 20 characters
    inkplate.drawTextBox(58, 44, DETAILS_X - 4, 44 + 2 * 10 + 1, weatherData->weatherDescription.c_str(), 1, NULL,
                         10, false, 8);

    // Section 3: Day or Night indicator, inverted at night
    inkplate.setFont(NULL);
    if (weatherData->isDay)
    {
        inkplate.setTextColor(BLACK);
        inkplate.setCursor(58, 66);
        inkplate.print("Daytime");
    }
    else
    {
        inkplate.fillRoundRect(55, 64, 6 * 9 + 6, 12, 3, BLACK);
        inkplate.setTextColor(WHITE);
        inkplate.setCursor(58, 66);
        inkplate.print("Nighttime");
    }

    // Section 4: Additional Info (feels like, wind, etc.)
    inkplate.setTextColor(BLACK);

    int y = HEADER_HEIGHT + 4;
    int yGap = 9;

    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("Feels: ");
    inkplate.print(weatherData->feelsLike, 1);
    inkplate.print(userInfo->temperatureLabel);

    y += yGap;
    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("Wind: ");
    inkplate.print(weatherData->windSpeed, 1);
    inkplate.print(userInfo->speedLabel);

    y += yGap;
    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("UV index: ");
    inkplate.print(weatherData->uvIndex, 1);

    y += yGap;
    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("Precip.: ");
    inkplate.print(weatherData->precipitation, 1);
    inkplate.print(" %");

    y += yGap;
    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("Sunrise: ");
    inkplate.print(weatherData->sunrise);

    y += yGap;
    inkplate.setCursor(DETAILS_X, y);
    inkplate.print("Sunset: ");
    inkplate.print(weatherData->sunset);

    // Section 5: Weekly Forecast, 7 columns of 42 px
    int iconSize = 24;
    int dayWidth = inkplate.width() / 7;

    for (int i = 0; i < 7; i++)
    {
        int centerX = i * dayWidth + dayWidth / 2 + 1;

        // Day name
        printCentered(weatherData->dailyNames[i], centerX, FORECAST_Y + 1);

        // Weather icon
        inkplate.drawBitmap(centerX - iconSize / 2, FORECAST_Y + 10, getSmallWeatherIcon(weatherData->dailyWeatherCodes[i]),
                            iconSize, iconSize, BLACK);

        // Max / min temperature, rounded
        String temps = String((int)round(weatherData->dailyMaxTemp[i])) + "/" +
                       String((int)round(weatherData->dailyMinTemp[i]));
        printCentered(temps, centerX, FORECAST_Y + 37);

        // Thin separator between days
        if (i > 0)
            inkplate.drawFastVLine(i * dayWidth, FORECAST_Y + 2, inkplate.height() - FORECAST_Y - 4, BLACK);
    }

    // Finalize drawing
    inkplate.display();
}
