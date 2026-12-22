#ifndef GUI_H
#define GUI_H

#include "Inkplate.h"
#include "Network.h"
#include "WeatherData.h"
#include <Arduino.h>

class Gui
{

public:
    Gui(Inkplate &inkplate);
    void drawBackground();
    void displayWeatherData(WeatherData *weatherData, NetworkFunctions::UserInfo *userInfo);
    void wifiError();
    void apiError();

private:
    Inkplate &inkplate;
    const uint8_t* getWeatherIcon(int code);
    const uint8_t* getSmallWeatherIcon(int code);
    void printCentered(const String &text, int centerX, int y);

};

#endif
