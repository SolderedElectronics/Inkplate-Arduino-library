/**
 **************************************************
 * @file        Inkplate3_HTTP_Web_Server.ino
 * @brief       Standalone WiFi web server example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to use Inkplate 3 as a simple standalone
 *              WiFi access point and HTTP web server. After connecting a PC,
 *              smartphone, or other WiFi-capable device to the Inkplate's
 *              access point, a web page can be opened in a browser where text
 *              can be entered and sent directly to the Inkplate e-paper display.
 *
 *              Inkplate operates as a WiFi Access Point (AP); the SSID and
 *              password can be changed in the code via #define macros. This is a
 *              basic demonstration intended for simple interaction and
 *              prototyping - more advanced web interfaces and logic can be built
 *              on top of it. Expected output is the Inkplate display showing its
 *              IP address and the received text, with the web page allowing
 *              custom text to be sent to the display. The 296x128 screen shows up
 *              to 72 characters of user text, so the web page limits the input
 *              to 72 characters (htmlCode.h).
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      WiFi-capable device with a web browser (PC, laptop, smartphone)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) Connect your device to the Inkplate WiFi access point.
 * 4) Open the IP address shown on the Inkplate display in a web browser.
 * 5) Enter text into the web page and press "Send to display".
 * 6) The submitted text appears on the Inkplate display.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Soldered
 * @date        2026-12-22
 * @license     GNU GPL V3
 **************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h"   //Include Inkplate library to the sketch
#include "htmlCode.h"   //Include .h file where we stored out html code of our web page
#include <WebServer.h>  //Include ESP32 library for Web server
#include <WiFi.h>       //Include ESP32 WiFi library
#include <WiFiClient.h> //Include ESP32 WiFi library for AP
#include <uri/UriBraces.h>

#define ssid "Inkplate 3"
#define pass "Soldered"

Inkplate display; // Create an object on Inkplate library, the panel is always 1-bit (BW)
WebServer server(80);            // Create Web server on port 80 (HTTP port number)

IPAddress serverIP;
String txt;

void setup()
{
    display.begin();                    // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay();             // Clear frame buffer of display
    display.display();                  // Put clear image on display
    display.setTextSize(1);             // Default 6x8 px font, the screen is only 296x128 px
    display.setTextColor(BLACK, WHITE); // Set text color to black and background color to white
    display.setTextWrap(true);          // If text does not fit on screen, send it to new line

    WiFi.begin();            // Init. WiFi library
    WiFi.mode(WIFI_AP);      // Set WiFi to Access point mode
    WiFi.softAP(ssid, pass); // Set SSID (WiFi name) and password for Access point

    serverIP = WiFi.softAPIP(); // Get the server IP address

    server.on("/", handleRoot); // If you open homepage, go to handle root function
    server.on(UriBraces("/string/{}"),
              handleString); // If you send some text to Inkplate, go to handleString function. Note that {} brackets at
                             // the end of address. That means that web address has some arguments (our text!).
    server.begin();          // Start the web server
    updatePaper();
}

void loop()
{
    server.handleClient(); // You have to constantly read if there is any new client connected to web server
}

void updateHTML()
{ // This function will send response to client and send HTML code of our web page
    server.send(200, "text/html", s);
}

void handleRoot()
{ // This function will send response to client if client open a root (homepage) of our web page
    updateHTML();
}

void handleString()
{ // This function will send response to client, send HTML code of web page, get the text from argument sent in web page
  // address and refresh screen with new text
    txt = server.arg(0);
    updateHTML();
    updatePaper();
}

void updatePaper()
{                             // This function updates screen with new data (text)
    display.clearDisplay();   // Clear everything from epaper frame buffer
    display.setTextSize(1);   // Small font for the instructions
    display.setCursor(4, 4);  // Print out instruction on how to connect to Inkplate WiFi and how to open a web page
    display.print("Connect to ");
    display.print(ssid);
    display.println(" WiFi with pass:");
    display.setCursor(4, 16);
    display.println(pass);
    display.setCursor(4, 28);
    display.print("Open your web browser and open");
    display.setCursor(4, 40);
    display.print("http://");
    display.print(serverIP);
    display.println('/');
    display.fillRect(0, 52, display.width(), 2, BLACK);
    display.setCursor(4, 58);
    display.println("User text:"); // Print out what user typed in web page
    display.setTextSize(2);        // 3 lines of 24 characters fit below, the web page limits input to 72 characters
    display.setCursor(0, 70);
    display.print(txt);
    display.display(); // Send everything to screen (refresh the screen)
}
