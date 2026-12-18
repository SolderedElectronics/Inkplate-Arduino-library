/**
 **************************************************
 * @file        Inkplate13SPECTRA_Moon_Poster.ino
 * @brief       A moon poster on the Inkplate 13: today's moon on a night sky, how
 *              much of it is lit, the next full and new moon, and the moon for
 *              each of the next seven days.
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

// Days from one new moon to the next, on average
#define MOON_MONTH 29.530589

Inkplate display;

const char *phaseNames[] = {"New moon", "Waxing crescent", "First quarter", "Waxing gibbous",
                            "Full moon", "Waning gibbous", "Last quarter", "Waning crescent"};
const char *weekdayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
const char *monthNames[] = {"January", "February", "March", "April", "May", "June",
                            "July", "August", "September", "October", "November", "December"};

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

// Turn a date and a time into seconds, so that two moments can be subtracted
time_t toSeconds(int year, int month, int day, int hour, int minute) {
  struct tm moment = {};
  moment.tm_year = year - 1900;
  moment.tm_mon = month - 1;
  moment.tm_mday = day;
  moment.tm_hour = hour;
  moment.tm_min = minute;
  return mktime(&moment);
}

// The moon's age in days: how long ago the last new moon was
double moonAge(time_t seconds) {
  // A new moon that astronomers timed exactly: 6 January 2000 at 18:14
  time_t knownNewMoon = toSeconds(2000, 1, 6, 18, 14);
  double days = (seconds - knownNewMoon) / 86400.0;
  return fmod(days, MOON_MONTH);
}

// Draw the moon as a dark disc, then paint the lit part of every row white
void drawMoon(int centreX, int centreY, int radius, double age) {
  display.fillCircle(centreX, centreY, radius, INKPLATE_BLACK);
  // Where the edge of the light sits, from 1 (none lit) through 0 (half) to -1 (all lit)
  double edge = cos(2 * PI * age / MOON_MONTH);
  for (int dy = -radius; dy <= radius; dy++) {
    double halfWidth = sqrt(radius * radius - dy * dy);
    double lightEdge = halfWidth * edge;
    int length = (int)(halfWidth - lightEdge);
    if (length <= 0) {
      continue;
    }
    // Before full moon the right side is lit, after it the left side
    int startX;
    if (age < MOON_MONTH / 2) {
      startX = (int)(centreX + lightEdge);
    } else {
      startX = (int)(centreX - halfWidth);
    }
    display.fillRect(startX, centreY + dy, length, 1, INKPLATE_WHITE);
  }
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

  // Read today's date from the clock on the board, and take noon of today as the moment to draw
  display.rtc.getRtcData();
  int weekday = display.rtc.getWeekday();  // 0 is Sunday
  int day = display.rtc.getDay();
  int month = display.rtc.getMonth();
  int year = display.rtc.getYear();
  time_t noon = toSeconds(year, month, day, 12, 0);
  double age = moonAge(noon);

  // 0 to 7: which eighth of the moon's month today falls in
  int phase = (int)(age / MOON_MONTH * 8 + 0.5) % 8;
  int litPercent = (int)((1 - cos(2 * PI * age / MOON_MONTH)) / 2 * 100 + 0.5);

  // Days until the next full moon (age half a month) and the next new moon (age 0)
  double daysToFull = fmod(MOON_MONTH / 2 - age + MOON_MONTH, MOON_MONTH);
  double daysToNew = MOON_MONTH - age;
  time_t fullMoment = noon + (time_t)(daysToFull * 86400);
  time_t newMoment = noon + (time_t)(daysToNew * 86400);
  struct tm fullDate = *localtime(&fullMoment);
  struct tm newDate = *localtime(&newMoment);

  // The night sky: blue, with small stars in random places
  randomSeed(esp_random());
  display.fillScreen(INKPLATE_BLUE);
  for (int i = 0; i < 150; i++) {
    int starColour = random(0, 4) == 0 ? INKPLATE_YELLOW : INKPLATE_WHITE;
    display.fillCircle(random(0, 1600), random(0, 800), random(1, 4), starColour);
  }

  // Today's moon, large, on the left
  drawMoon(450, 450, 330, age);

  // The text on the right
  display.setTextColor(INKPLATE_WHITE);
  display.setTextSize(2);
  display.setCursor(900, 110);
  display.print(weekdayNames[weekday]);
  display.print(", ");
  display.print(day);
  display.print(" ");
  display.print(monthNames[month - 1]);
  display.print(" ");
  display.print(year);

  display.setTextColor(INKPLATE_YELLOW);
  display.setTextSize(3);
  display.setCursor(900, 220);
  display.print(phaseNames[phase]);

  display.setTextColor(INKPLATE_WHITE);
  display.setTextSize(2);
  display.setCursor(900, 380);
  display.print(litPercent);
  display.print("% of it is lit");
  display.setCursor(900, 460);
  display.print("Day ");
  display.print((int)age);
  display.print(" of 29.5");
  display.setCursor(900, 580);
  display.print("Next full moon: ");
  display.print(fullDate.tm_mday);
  display.print(" ");
  display.print(monthNames[fullDate.tm_mon]);
  display.setCursor(900, 660);
  display.print("Next new moon: ");
  display.print(newDate.tm_mday);
  display.print(" ");
  display.print(monthNames[newDate.tm_mon]);

  // A line, and under it the moon for each of the next seven days, at noon
  display.fillRect(60, 840, 1480, 3, INKPLATE_WHITE);
  for (int ahead = 1; ahead <= 7; ahead++) {
    time_t moment = noon + ahead * 86400L;
    struct tm date = *localtime(&moment);
    int x = 140 + (ahead - 1) * 220;
    drawMoon(x, 960, 70, moonAge(moment));
    display.setCursor(x - 60, 1060);
    display.print(weekdayNames[date.tm_wday]);
    display.print(" ");
    display.print(date.tm_mday);
  }

  // A full refresh. The poster stays on the screen while the board sleeps.
  display.display();

  // Sleep until a few seconds past midnight, then draw the next day
  display.rtc.getRtcData();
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
