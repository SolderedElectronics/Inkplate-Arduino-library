/**
 **************************************************
 * @file        Inkplate6COLOR_Phone_Note.ino
 * @brief       Send a note from your phone to the Inkplate 6COLOR.
 *
 * @details     The board runs a small web page with a text field and a choice of
 *              colour, and draws every note it receives across the screen.
 *              Connection: none. Needs a Wi-Fi network, and a phone or computer
 *              on the same network.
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

// Pull in Inkplate, the font file next to this sketch, Wi-Fi and the web server
#include "Inkplate.h"
#include "SourceSans3_24.h"
#include <WiFi.h>
#include <WebServer.h>

// The name and the password of your Wi-Fi network
#define ssid ""
#define pass ""

// The page the phone opens: a text field, a choice of colour and a button.
// The numbers are the library's colour numbers.
const char *page =
  "<!DOCTYPE html><html><head><meta charset='utf-8'>"
  "<meta name='viewport' content='width=device-width, initial-scale=1'>"
  "<title>Inkplate note</title></head><body style='font-family:sans-serif;margin:24px'>"
  "<h2>Send a note to the Inkplate</h2>"
  "<form action='/show'>"
  "<p><textarea name='text' rows='4' cols='30' maxlength='160'></textarea></p>"
  "<p><select name='colour'><option value='0'>Black</option><option value='4'>Red</option>"
  "<option value='3'>Blue</option><option value='2'>Green</option><option value='6'>Orange</option></select> "
  "<button>Send</button></p></form></body></html>";

// The note area: where it starts, how wide a line can be, and how many lines fit
#define NOTE_X 30
#define NOTE_Y 30
#define NOTE_WIDTH 540
#define LINE_HEIGHT 52
#define MAX_LINES 7

Inkplate display;

// The last note that arrived, waiting to be drawn
String noteText;
int noteColour;
bool noteWaiting = false;
unsigned long noteArrived;

// Port 80 is the one a browser uses when the address has no port in it
WebServer server(80);

// How wide a piece of text is on the screen, in pixels, in the current font and size
int textWidth(String text) {
  int16_t left, top;
  uint16_t width, height;
  display.getTextBounds(text, 0, 0, &left, &top, &width, &height);
  return width;
}

// Write text in lines no wider than NOTE_WIDTH, breaking each line between two words
void drawWrapped(String text) {
  String line = "";
  int lineNumber = 0;
  text.trim();

  while (text.length() > 0) {
    // Take the next word off the front of the text
    String word;
    int space = text.indexOf(' ');
    if (space < 0) {
      word = text;
      text = "";
    } else {
      word = text.substring(0, space);
      text = text.substring(space + 1);
      text.trim();
    }

    // The word goes on this line if the line is still empty or the word fits
    String longer = word;
    if (line.length() > 0) {
      longer = line + " " + word;
    }
    if (line.length() == 0 || textWidth(longer) <= NOTE_WIDTH) {
      line = longer;
    } else {
      // It does not fit: write the line, and the word starts the next one
      display.setCursor(NOTE_X, NOTE_Y + lineNumber * LINE_HEIGHT);
      display.print(line);
      lineNumber++;
      line = word;
      if (lineNumber == MAX_LINES) {
        return;
      }
    }
  }

  // The last line
  display.setCursor(NOTE_X, NOTE_Y + lineNumber * LINE_HEIGHT);
  display.print(line);
}

// Draw a note across the screen, with the board's address at the bottom
void drawNote(String text, int colour) {
  display.clearDisplay();
  display.setTextColor(colour);
  display.setTextSize(2);
  drawWrapped(text);

  display.setTextColor(INKPLATE_BLACK);
  display.setTextSize(1);
  display.setCursor(30, 412);
  display.print("Send a note: http://");
  display.print(WiFi.localIP());
  display.display();
}

// The phone asks for "/": answer with the page
void handleRoot() {
  server.send(200, "text/html", page);
}

// The phone sends the form to "/show": keep the note and answer at once.
// loop() draws it after the answer has gone, because a refresh takes half a minute.
void handleShow() {
  noteText = server.arg("text");
  noteColour = server.arg("colour").toInt();
  noteWaiting = true;
  noteArrived = millis();
  server.send(200, "text/html", "<p style='font-family:sans-serif'>On its way to the screen. <a href='/'>Another note</a></p>");
}

void setup() {
  Serial.begin(115200);
  display.begin();
  display.setFont(&SourceSans3_24);

  // Join the Wi-Fi network
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.print("Open http://");
  Serial.println(WiFi.localIP());

  // Which function answers which address
  server.on("/", handleRoot);
  server.on("/show", handleShow);
  server.begin();

  // The first screen says where to send a note
  drawNote("Send me a note from your phone.", INKPLATE_BLUE);
}

// Answer whoever is asking, over and over, and draw a note when one has arrived
void loop() {
  server.handleClient();

  // Wait half a second after a note arrives, so the answer to the phone has left the board
  if (noteWaiting && millis() - noteArrived > 500) {
    noteWaiting = false;
    Serial.print("Note in colour ");
    Serial.print(noteColour);
    Serial.print(": ");
    Serial.println(noteText);
    drawNote(noteText, noteColour);
  }
}
