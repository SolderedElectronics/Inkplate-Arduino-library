/**
 **************************************************
 * @file        Inkplate6COLOR_RTC_Simple.ino
 * @brief       Show a clock on the Inkplate 6COLOR, using the real-time clock on
 *              the board.
 *
 * @details     The clock is set to the time at which the sketch was compiled.
 *              Connection: none. The RTC is on the board.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable
 * - Extra:      None
 * - Serial:     Not required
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
 * @date        2026-12-15
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef ARDUINO_INKPLATECOLOR
#error "Wrong board selection for this example, please select Soldered Inkplate 6COLOR in the boards menu."
#endif

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include "Inkplate.h"
#include "SourceSans3_24.h"

// The time library, to turn the compile date and time into numbers
#include <time.h>

// The object that stands for the screen
Inkplate display;

// The names of the weekdays, in the same order as the numbers: 0 is Sunday
const char *weekdayNames[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();

  // Black text in the font from T1, three times its normal size
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(3);

  // The compiler fills __DATE__ and __TIME__ with the moment the sketch was compiled,
  // for example "Dec 14 2026" and "14:05:09". Turn them into numbers.
  struct tm compiled;
  strptime(__DATE__ " " __TIME__, "%b %d %Y %H:%M:%S", &compiled);

  // mktime() works out the weekday from the date
  mktime(&compiled);

  // Send the time and the date to the RTC. The year is the last two digits.
  display.rtc.setTime(compiled.tm_hour, compiled.tm_min, compiled.tm_sec);
  display.rtc.setDate(compiled.tm_wday, compiled.tm_mday, compiled.tm_mon + 1, compiled.tm_year - 100);
}

// loop() runs over and over
void loop() {
  // Read the time and date back from the RTC
  display.rtc.getRtcData();

  display.clearDisplay();

  // The time, in hours and minutes
  display.setCursor(120, 60);
  printTwoDigits(display.rtc.getHour());
  display.print(':');
  printTwoDigits(display.rtc.getMinute());

  // The weekday
  display.setCursor(120, 180);
  display.print(weekdayNames[display.rtc.getWeekday()]);

  // The date
  display.setCursor(120, 300);
  printTwoDigits(display.rtc.getDay());
  display.print('.');
  printTwoDigits(display.rtc.getMonth());
  display.print(".20");
  printTwoDigits(display.rtc.getYear());

  // Send the frame buffer to the screen
  display.display();

  // Keep asking the RTC until the minute has changed, then draw again
  int shownMinute = display.rtc.getMinute();
  while (display.rtc.getMinute() == shownMinute) {
    delay(500);
    display.rtc.getRtcData();
  }
}

// Print a number with a leading zero, so 7 shows as 07
void printTwoDigits(uint8_t value) {
  if (value < 10) {
    display.print('0');
  }
  display.print(value);
}
