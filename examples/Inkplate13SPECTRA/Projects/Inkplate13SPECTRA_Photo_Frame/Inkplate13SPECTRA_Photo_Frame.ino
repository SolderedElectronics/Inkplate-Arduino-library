/*
 * Show the JPG pictures on the microSD card one after another, a new one every three hours.
 * The WakeUp button skips to the next picture.
 * Connection: a microSD card with JPG pictures, 1600 x 1200 pixels or smaller. Power and upload over USB-C.
 * Board:      Soldered Inkplate 13SPECTRA
 * Library:    InkplateLibrary, install it from the Arduino Library Manager
 */

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include "Inkplate.h"
#include "SourceSans3_24.h"

// Microseconds in one second
#define uS_TO_S_FACTOR 1000000ULL

// Seconds between two pictures: three hours
#define TIME_TO_SLEEP 10800

Inkplate display;

// Which picture comes next. It lives in RTC memory, so it survives deep sleep.
RTC_DATA_ATTR int pictureNumber = 0;

// True when the file name ends in .jpg or .JPG
bool isPicture(const char *name) {
  int length = strlen(name);
  return length > 4 && strcasecmp(name + length - 4, ".jpg") == 0;
}

// Go through the files on the card and find picture number "wanted".
// Returns how many pictures there are, and copies the name of the wanted one into "found".
int findPicture(int wanted, char *found) {
  SdFile root;
  SdFile entry;
  int pictures = 0;

  root.open("/");
  while (entry.openNext(&root, O_RDONLY)) {
    char name[64];
    entry.getName(name, sizeof(name));
    if (!entry.isDir() && isPicture(name)) {
      if (pictures == wanted) {
        strcpy(found, name);
      }
      pictures++;
    }
    entry.close();
  }
  root.close();
  return pictures;
}

// Write a message on a white screen
void showMessage(const char *message) {
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(2);
  display.setCursor(50, 80);
  display.print(message);
}

void setup() {
  display.begin();

  char name[64] = "";

  if (!display.sdCardInit()) {
    showMessage("SD card error!");
  } else {
    // Count the pictures. If the number has run past the last one, start again from the first.
    int pictures = findPicture(pictureNumber, name);
    if (pictures == 0) {
      showMessage("No JPG pictures on the card");
    } else {
      if (pictureNumber >= pictures) {
        pictureNumber = 0;
        findPicture(pictureNumber, name);
      }

      // Draw the picture with dithering, then move on to the next one for the next wake-up
      display.clearDisplay();
      if (!display.image.draw(name, 0, 0, true)) {
        showMessage("Could not open the picture");
      }
      pictureNumber++;
    }
  }

  display.display();
  display.sdCardSleep();

  // Wake after three hours, or when the WakeUp button on GPIO 18 goes LOW
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_18, LOW);
  esp_deep_sleep_start();
}

// Never reached. Deep sleep restarts the sketch from the top on every wake-up.
void loop() {
}
