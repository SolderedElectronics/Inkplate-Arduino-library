/**
 **************************************************
 * @file        Inkplate13SPECTRA_Desk_Calendar.ino
 * @brief       A desk calendar on the Inkplate 13: today's date in large type and
 *              the whole month beside it.
 *
 * @details     Sets the clock from the internet on power-up, then sleeps until
 *              midnight and draws the next day. Connection: none, the screen is
 *              on the board. Power and upload over USB-C. Needs Wi-Fi on
 *              power-up.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 13SPECTRA
 * - Hardware:   Inkplate 13SPECTRA, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate Boards, select "Soldered Inkplate 13SPECTRA"
 *    from Tools -> Board.
 * 2) Upload the sketch to Inkplate 13SPECTRA.
 * 3) The sketch runs as described above.
 *
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/13spectra/quick-start-guide/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-03
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATE13SPECTRA
#error "Wrong board selection for this example, please select Soldered Inkplate 13SPECTRA in the boards menu."
#endif

// Pull in the Inkplate library, the font file next to this sketch, Wi-Fi and the time functions
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include <WiFi.h>
#include <time.h>

// Your Wi-Fi name and password
#define ssid ""
#define pass ""

// The time zone, here Central European Time with summer time
const char *timeZone = "CET-1CEST,M3.5.0,M10.5.0/3";

// Microseconds in one second
#define uS_TO_S_FACTOR 1000000ULL

Inkplate display;

const char *weekdayNames[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
const char *monthNames[] = {"January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};
const char *dayLetters[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};

// The month grid: where it starts and how big one day is
const int gridX = 820;
const int gridY = 300;
const int cellWidth = 110;
const int cellHeight = 140;

// Set the clock on the board from the internet, as in "Set the clock from the internet"
bool setClockFromInternet() {
  WiFi.begin(ssid, pass);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 60) {
    delay(500);
    tries++;
  }
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  configTzTime(timeZone, "pool.ntp.org", "time.google.com");
  struct tm now;
  bool ok = getLocalTime(&now, 10000);
  if (ok) {
    display.rtc.setTime(now.tm_hour, now.tm_min, now.tm_sec);
    display.rtc.setDate(now.tm_wday, now.tm_mday, now.tm_mon + 1, now.tm_year + 1900);
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  return ok;
}

// How many days a month has. February has 29 in a leap year.
int daysInMonth(int month, int year) {
  const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == 2 && year % 4 == 0) {
    return 29;
  }
  return days[month - 1];
}

void setup() {
  display.begin();
  display.setFont(&SourceSans3_24);

  // Only a power-up needs the internet. After a timer wake-up the clock on the board still runs.
  if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_TIMER) {
    if (!setClockFromInternet()) {
      display.clearDisplay();
      display.setTextColor(INKPLATE_BLACK);
      display.setTextSize(3);
      display.setCursor(80, 200);
      display.print("No time from the internet");
      display.display();
      esp_deep_sleep_start();
    }
  }

  // Read today's date from the clock on the board
  display.rtc.getRtcData();
  int weekday = display.rtc.getWeekday();  // 0 is Sunday
  int day = display.rtc.getDay();
  int month = display.rtc.getMonth();
  int year = display.rtc.getYear();        // the whole year, such as 2026

  display.clearDisplay();

  // The left half: the weekday, the day in large red numbers, then the month and the year
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(5);
  display.setCursor(80, 220);
  display.print(weekdayNames[weekday]);

  display.setTextColor(INKPLATE_RED);
  display.setTextSize(16);
  display.setCursor(60, 360);
  display.print(day);

  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(4);
  display.setCursor(80, 820);
  display.print(monthNames[month - 1]);
  display.print(" ");
  display.print(year);

  // A blue line between the two halves
  display.fillRect(760, 80, 6, 1040, INKPLATE_BLUE);

  // The letters of the week above the grid, Monday first
  display.setTextSize(2);
  for (int column = 0; column < 7; column++) {
    display.setTextColor(column >= 5 ? INKPLATE_BLUE : INKPLATE_BLACK);
    display.setCursor(gridX + column * cellWidth + 20, gridY - 70);
    display.print(dayLetters[column]);
  }

  // Which weekday the 1st falls on, counted from Monday (0) to Sunday (6)
  int firstWeekday = (weekday - (day - 1) % 7 + 7) % 7;
  int column = (firstWeekday + 6) % 7;
  int row = 0;

  for (int date = 1; date <= daysInMonth(month, year); date++) {
    int x = gridX + column * cellWidth;
    int y = gridY + row * cellHeight;

    // Today gets a red circle with a white number on it
    if (date == day) {
      display.fillCircle(x + 45, y + 55, 50, INKPLATE_RED);
      display.setTextColor(INKPLATE_WHITE);
    } else {
      display.setTextColor(column >= 5 ? INKPLATE_BLUE : INKPLATE_BLACK);
    }
    display.setCursor(x + (date < 10 ? 32 : 18), y + 31);
    display.print(date);

    // The next day goes one column on, and after Sunday a new row starts
    column++;
    if (column == 7) {
      column = 0;
      row++;
    }
  }

  // A full refresh. The calendar stays on the screen while the board sleeps.
  display.display();

  // Sleep until a few seconds past midnight, then draw the next day
  int hour = display.rtc.getHour();
  int minute = display.rtc.getMinute();
  int second = display.rtc.getSecond();
  long secondsToMidnight = (23 - hour) * 3600L + (59 - minute) * 60L + (60 - second) + 5;
  esp_sleep_enable_timer_wakeup(secondsToMidnight * uS_TO_S_FACTOR);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
