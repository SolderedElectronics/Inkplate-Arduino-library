/**
 **************************************************
 * @file        Inkplate6COLOR_Desk_Calendar.ino
 * @brief       A desk calendar on the Inkplate 6COLOR: today's date in large type
 *              and the whole month beside it.
 *
 * @details     Sets the clock from the internet on power-up, then sleeps until
 *              the clock's alarm wakes it at midnight. Connection: none, the
 *              screen and the clock are on the board. Power and upload over
 *              USB-C. Needs Wi-Fi on power-up.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch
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

// Pull in Inkplate, the font file next to this sketch, Wi-Fi and the time functions
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include <WiFi.h>
#include <time.h>

// Your Wi-Fi name and password
#define ssid ""
#define pass ""

// The time zone, here Central European Time with summer time
const char *timeZone = "CET-1CEST,M3.5.0,M10.5.0/3";

Inkplate display;

const char *weekdayNames[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
const char *monthNames[] = {"January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};
const char *dayLetters[] = {"Mo", "Tu", "We", "Th", "Fr", "Sa", "Su"};

// The month grid: where it starts and how big one day is
const int gridX = 268;
const int gridY = 112;
const int cellWidth = 46;
const int cellHeight = 52;

// Set the clock on the board from the internet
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

// Everything happens in setup(), because every wake-up starts the sketch again
void setup() {
  Serial.begin(115200);
  display.begin();
  display.setFont(&SourceSans3_24);

  // The alarm that woke the board keeps the INT pin low until its flag is cleared
  display.rtc.clearAlarmFlag();

  // Only a power-up needs the internet. After the alarm the clock on the board is still right.
  if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_EXT0) {
    if (!setClockFromInternet()) {
      Serial.println("No time from the internet");
      display.clearDisplay();
      display.setTextColor(INKPLATE_BLACK);
      display.setTextSize(2);
      display.setCursor(40, 200);
      display.print("No time from the internet");
      display.display();
      esp_deep_sleep_start();
    }
  }

  // Read today's date from the clock on the board
  display.rtc.getRtcData();
  int weekday = display.rtc.getWeekday(); // 0 is Sunday
  int day = display.rtc.getDay();
  int month = display.rtc.getMonth();
  int year = display.rtc.getYear();
  Serial.printf("Drawing %s %d %s %d\n", weekdayNames[weekday], day, monthNames[month - 1], year);

  display.clearDisplay();

  // The left side: the weekday, the day in large red numbers, then the month and the year
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);
  display.setCursor(24, 112);
  display.print(weekdayNames[weekday]);

  display.setTextColor(INKPLATE_RED);
  display.setTextSize(5);
  display.setCursor(18, 155);
  display.print(day);

  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);
  display.setCursor(24, 300);
  display.print(monthNames[month - 1]);
  display.print(" ");
  display.print(year);

  // A blue line between the two sides
  display.fillRect(246, 40, 3, 368, INKPLATE_BLUE);

  // The letters of the week above the grid, Monday first, the weekend in blue
  display.setTextSize(1);
  for (int column = 0; column < 7; column++) {
    display.setTextColor(column >= 5 ? INKPLATE_BLUE : INKPLATE_BLACK);
    display.setCursor(gridX + column * cellWidth + 11, gridY - 36);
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
      display.fillCircle(x + 22, y + 15, 20, INKPLATE_RED);
      display.setTextColor(INKPLATE_WHITE);
    } else {
      display.setTextColor(column >= 5 ? INKPLATE_BLUE : INKPLATE_BLACK);
    }
    display.setCursor(x + (date < 10 ? 17 : 11), y + 5);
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

  // The alarm goes off when the clock shows 00:00:00. 99 leaves the day and the weekday out of it.
  display.rtc.setAlarm(0, 0, 0, 99, 99);

  // Sleep until the clock's alarm pulls GPIO 39 LOW
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_39, LOW);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
