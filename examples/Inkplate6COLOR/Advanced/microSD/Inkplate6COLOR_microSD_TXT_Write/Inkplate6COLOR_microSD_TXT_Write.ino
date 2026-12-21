/**
 **************************************************
 * @file        Inkplate6COLOR_microSD_TXT_Write.ino
 * @brief       Add a line to a log file on the microSD card every time the board
 *              starts, then show how many lines the file has, how big the card is
 *              and which files are on it.
 *
 * @details     Connection: a microSD card in the slot on the board.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6COLOR
 * - Hardware:   Inkplate 6COLOR, USB cable, microSD card
 * - Extra:      A microSD card in the slot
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

// The object that stands for the screen
Inkplate display;

// One object for the log file, and one for the root folder of the card
SdFile file;
SdFile root;

// The name of the log file and the line added to it on every start
const char *fileName = "example.txt";
const char *logLine = "Hello from Inkplate!\n";

// Stop with a message on the screen, and put the card to sleep
void fail(const char *message) {
  display.println(message);
  display.display();
  display.sdCardSleep();
  while (true);
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin();
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);
  display.setCursor(20, 20);

  // Start the card. If it fails, say so, and stop.
  if (!display.sdCardInit()) {
    fail("SD card error!");
  }

  // Open the file for writing. O_APPEND adds to the end instead of starting over, and
  // O_CREAT creates the file the first time.
  if (!file.open(fileName, O_WRONLY | O_CREAT | O_APPEND)) {
    fail("Could not open the file!");
  }
  file.write(logLine);
  file.close();  // close it, so the data reaches the card

  // Open the file again for reading, and count the lines by counting the line ends
  if (!file.open(fileName, O_RDONLY)) {
    fail("Could not read the file!");
  }
  int lines = 0;
  while (file.available()) {
    if (file.read() == '\n') {
      lines++;
    }
  }
  int bytes = file.fileSize();
  file.close();

  // The size of the card: sectors of 512 bytes, shown in megabytes
  uint32_t cardMegabytes = display.getSdFat().card()->sectorCount() / 2048;

  // Show the results, one line at a time. Every line starts at x = 20, 30 pixels below the last.
  int y = 20;
  display.setCursor(20, y);
  display.print("Card size: ");
  display.print(cardMegabytes);
  display.print(" MB");

  y = y + 30;
  display.setCursor(20, y);
  display.print(fileName);
  display.print(": ");
  display.print(lines);
  if (lines == 1) {
    display.print(" line, ");
  } else {
    display.print(" lines, ");
  }
  display.print(bytes);
  display.print(" bytes");

  // An empty line, then the list of files
  y = y + 60;
  display.setCursor(20, y);
  display.print("Files on the card:");

  // Go through the root folder, one entry at a time
  root.open("/");
  SdFile entry;
  while (entry.openNext(&root, O_RDONLY)) {
    char name[40];
    entry.getName(name, sizeof(name));
    y = y + 30;
    display.setCursor(20, y);
    display.print("  ");
    display.print(name);
    display.print("  ");
    display.print(entry.fileSize());
    display.print(" bytes");
    entry.close();
  }
  root.close();

  // Send the frame buffer to the screen, then let the card sleep
  display.display();
  display.sdCardSleep();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}
