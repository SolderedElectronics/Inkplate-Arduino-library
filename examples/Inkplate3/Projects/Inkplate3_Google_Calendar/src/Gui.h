#pragma once

#include <Inkplate.h>
#include "calendarData.h"

// Upper limit for the event title, it is also cut to fit the screen width
#define MAX_SUMMARY_LENGTH 26

class Gui {
public:
    Gui(Inkplate &inkplate);
    void showCalendar(calendarData *calendar);
    void showError(const String &message);
    void wifiError();

private:
    Inkplate &inkplate;
    void drawHeader(const String &title);
    String getDayName(int dayIndex);
    String getMonthName(int monthIndex);
    String formatHour(const String &isoDateTime);
    String formatDate(const String &isoDateTime);
    String getShortDayName(int dayIndex);
    bool isCurrentEvent(const String& startTimeStr, const String& endTimeStr);
    String fitText(String text, int maxWidth);
};
