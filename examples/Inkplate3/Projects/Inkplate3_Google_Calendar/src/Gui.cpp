#include "Gui.h"
#include <ctime>

// font
#include "fonts/FreeSans9pt7b.h"
#include "fonts/FreeSansBold9pt7b.h"
#include "fonts/FreeSansBold18pt7b.h"

// Layout of the event list on the 296x128 screen
#define HEADER_HEIGHT 32  // Height of the black header bar
#define ROW_HEIGHT    23  // Height of one event row
#define DATE_X        2   // X position of the date column
#define MARGIN_X      30  // X position of the vertical margin line
#define SUMMARY_X     36  // X position of the event title
#define TIME_X        262 // X position of the start / end time

Gui::Gui(Inkplate &inkplate) : inkplate(inkplate) {}

String Gui::getDayName(int dayIndex)
{
    const char *days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
    return days[dayIndex];
}

String Gui::getMonthName(int monthIndex)
{
    const char *months[] = {"January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};
    return months[monthIndex];
}

String Gui::formatHour(const String &isoDateTime)
{
    if (isoDateTime.length() < 16)
        return "";
    return isoDateTime.substring(11, 16); // "HH:MM" from ISO 8601
}

String Gui::formatDate(const String &isoDateTime)
{
    if (isoDateTime.length() < 10)
        return "";
    return isoDateTime.substring(8, 10); // "YYYY-MM-DD"
}

// Cut the text so it fits into maxWidth pixels with the current font
String Gui::fitText(String text, int maxWidth)
{
    int16_t x1, y1;
    uint16_t w, h;
    inkplate.getTextBounds(text.c_str(), 0, 0, &x1, &y1, &w, &h);
    if (w <= maxWidth)
        return text;

    while (text.length() > 0)
    {
        text.remove(text.length() - 1);
        String candidate = text + "...";
        inkplate.getTextBounds(candidate.c_str(), 0, 0, &x1, &y1, &w, &h);
        if (w <= maxWidth)
            return candidate;
    }
    return text;
}

void Gui::wifiError()
{
    inkplate.clearDisplay();
    inkplate.setTextColor(BLACK);
    inkplate.setFont(&FreeSans9pt7b);
    inkplate.setCursor(10, 50);
    inkplate.print("WiFi connection failed.");
    inkplate.setCursor(10, 80);
    inkplate.print("Check credentials or try again.");
    inkplate.display();
}

void Gui::drawHeader(const String &title)
{
    inkplate.clearDisplay();
    inkplate.setFont(NULL);
    inkplate.setTextSize(2);
    inkplate.setTextColor(BLACK);
    inkplate.setCursor(4, 4);
    inkplate.println(title);
}

String Gui::getShortDayName(int dayIndex)
{
    const char *shortDays[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    return shortDays[dayIndex];
}

bool Gui::isCurrentEvent(const String &startTimeStr, const String &endTimeStr)
{
    struct tm timeInfo;
    if (!getLocalTime(&timeInfo))
        return false;
    time_t now = mktime(&timeInfo);

    struct tm startTm = {}, endTm = {};
    startTm.tm_year = startTimeStr.substring(0, 4).toInt() - 1900;
    startTm.tm_mon = startTimeStr.substring(5, 7).toInt() - 1;
    startTm.tm_mday = startTimeStr.substring(8, 10).toInt();
    startTm.tm_hour = startTimeStr.substring(11, 13).toInt();
    startTm.tm_min = startTimeStr.substring(14, 16).toInt();

    endTm.tm_year = endTimeStr.substring(0, 4).toInt() - 1900;
    endTm.tm_mon = endTimeStr.substring(5, 7).toInt() - 1;
    endTm.tm_mday = endTimeStr.substring(8, 10).toInt();
    endTm.tm_hour = endTimeStr.substring(11, 13).toInt();
    endTm.tm_min = endTimeStr.substring(14, 16).toInt();

    time_t start = mktime(&startTm);
    time_t end = mktime(&endTm);

    return (now >= start && now <= end);
}

void Gui::showCalendar(calendarData *calendar)
{
    inkplate.clearDisplay();
    inkplate.setTextSize(1);

    // === Top Section (Black Header Box) ===
    inkplate.fillRect(0, 0, inkplate.width(), HEADER_HEIGHT, BLACK);

    // Get current time
    struct tm timeInfo;
    if (!getLocalTime(&timeInfo))
    {
        showError("Time not available");
        return;
    }

    // === Big Date Number (white) ===
    inkplate.setFont(&FreeSansBold18pt7b);
    inkplate.setTextColor(WHITE);
    inkplate.setCursor(4, 27);
    inkplate.print(timeInfo.tm_mday);

    // === Day of the Week (white) ===
    inkplate.setFont(&FreeSansBold9pt7b);
    inkplate.setCursor(50, 14);
    inkplate.print(getDayName(timeInfo.tm_wday));

    // === Month + Year (white) ===
    inkplate.setFont(&FreeSans9pt7b);
    inkplate.setCursor(50, 29);
    inkplate.print(getMonthName(timeInfo.tm_mon) + " " + String(1900 + timeInfo.tm_year));

    // === Last Updated Section (Top Right) ===
    inkplate.setFont(NULL);
    inkplate.setCursor(220, 4);
    inkplate.print("Last update");

    char timeString[6]; // HH:MM
    sprintf(timeString, "%02d:%02d", timeInfo.tm_hour, timeInfo.tm_min);

    inkplate.setTextSize(2);
    inkplate.setCursor(230, 15);
    inkplate.print(timeString);
    inkplate.setTextSize(1);

    // === Calendar Events ===
    Event *events = calendar->getEvents();
    int eventCount = calendar->getEventCount();
    int y = HEADER_HEIGHT + 2; // Top of the current event row

    String lastDate = "";

    int counter = -1;

    for (int i = 0; i < eventCount; i++)
    {
        // Stop drawing if out of vertical space
        if (y + ROW_HEIGHT > inkplate.height())
        {
            break;
        }

        inkplate.setTextColor(BLACK); // black text again

        String eventDate = formatDate(events[i].startTime);

        // Draw date header if date changes
        if (eventDate != lastDate)
        {
            // Get day of week from date string (assumes format "YYYY-MM-DD")
            struct tm timeStruct = {};
            timeStruct.tm_year = timeInfo.tm_year;  // use current year as fallback
            timeStruct.tm_mon = timeInfo.tm_mon;    // use current month as fallback
            timeStruct.tm_mday = eventDate.toInt(); // parse day from string
            mktime(&timeStruct);                    // normalize to fill in wday

            // Date
            inkplate.setFont(&FreeSans9pt7b);
            inkplate.setCursor(DATE_X, y + 13);
            inkplate.print(eventDate);

            // Short Day (under date)
            inkplate.setFont(NULL);
            inkplate.setCursor(DATE_X, y + 15);
            inkplate.print(getShortDayName(timeStruct.tm_wday));

            lastDate = eventDate;
        }

        // Highlight if it's happening now, the row is drawn inverted
        bool isNow = isCurrentEvent(events[i].startTime, events[i].endTime);
        if (isNow)
        {
            inkplate.fillRoundRect(SUMMARY_X - 3, y, inkplate.width() - SUMMARY_X + 2, ROW_HEIGHT - 1, 4, BLACK);
            inkplate.setTextColor(WHITE);
        }

        // Draw event summary
        inkplate.setFont(&FreeSans9pt7b);
        String summary = events[i].summary;
        if (summary.length() > MAX_SUMMARY_LENGTH)
        {
            summary = summary.substring(0, MAX_SUMMARY_LENGTH) + "...";
        }
        summary = fitText(summary, TIME_X - SUMMARY_X - 4);
        inkplate.setCursor(SUMMARY_X, y + 16);
        inkplate.print(summary);

        // Start time above, end time below
        inkplate.setFont(NULL);
        inkplate.setCursor(TIME_X, y + 2);
        inkplate.print(formatHour(events[i].startTime));
        inkplate.setCursor(TIME_X, y + 12);
        inkplate.print(formatHour(events[i].endTime));

        // margin drawing
        inkplate.drawLine(MARGIN_X, y, MARGIN_X, y + ROW_HEIGHT - 1, BLACK);
        inkplate.drawLine(MARGIN_X - 1, y, MARGIN_X - 1, y + ROW_HEIGHT - 1, BLACK);

        y += ROW_HEIGHT;
        counter = i;
    }

    // Show end message if all events were drawn and there is space left
    inkplate.setFont(NULL);
    inkplate.setTextColor(BLACK);
    if (counter == eventCount - 1 && y + 10 <= inkplate.height())
    {
        inkplate.setCursor(SUMMARY_X, y + 2);
        inkplate.print("No more events in the next 2 weeks!");
    }

    inkplate.display();
}

// Shows an error message on the display
void Gui::showError(const String &message)
{
    inkplate.clearDisplay();
    inkplate.setFont(NULL);
    inkplate.setTextSize(2);
    inkplate.setTextColor(BLACK);
    inkplate.setCursor(4, 4);
    inkplate.println("Error:");
    inkplate.println(message);
    inkplate.display();
}
