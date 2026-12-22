/**
 **************************************************
 * @file        Inkplate3_GPIO.ino
 * @brief       Basic GPIO control example: blink an external LED using
 *              ESP32 GPIO on Inkplate 3.
 *
 * @details     This example demonstrates how to use general-purpose I/O (GPIO)
 *              pins available on the Inkplate 3 header. An external LED is
 *              connected to ESP32 GPIO15 through a current-limiting resistor.
 *              The sketch configures the selected pin as an OUTPUT and toggles
 *              it every second, creating a visible blink.
 *
 *              The e-paper display is used only to show instructions, with a
 *              single full refresh during setup. Use only GPIO pins that are
 *              exposed on the Inkplate 3 header and not reserved for internal
 *              hardware: IO15, IO16, IO17, IO18, IO39, IO41, IO47, IO48 and IO1
 *              are free. Avoid the strapping pins IO0, IO3, IO45 and IO46, and
 *              IO2 which is the user button. Ensure correct polarity of the LED
 *              and always use a resistor to avoid damaging the GPIO pin.
 *
 *              Expected output: "Blink example" and wiring instructions on the
 *              display, and the LED connected to GPIO15 blinking continuously
 *              (1 s ON, 1 s OFF).
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      LED, ~330 Ohm resistor, jumper wires, breadboard
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Connect the LED anode to GPIO15 through a 330 Ohm resistor and the LED
 *    cathode to GND.
 * 3) Upload the sketch to Inkplate 3.
 * 4) After reset, read the instructions on the display.
 * 5) Observe the LED blinking once per second.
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

#include "Inkplate.h"

// LED is connected to ESP32 GPIO 15
#define PIN_LED 15

// Initialize Inkplate object
Inkplate display;

void setup()
{
    // Initialize Inkplate
    display.begin();
    display.clearDisplay();

    display.setTextColor(BLACK, WHITE);
    display.setTextSize(2);    // Set text size
    display.setCursor(10, 20); // Set cursor position
    display.println("Blink example");
    display.setTextSize(1);
    display.setCursor(10, 50); // Set cursor position
    display.println("Connect LED to ESP32 GPIO15 and");
    display.setCursor(10, 62);
    display.println("LED will blink once every two seconds.");

    // Display to screen
    display.display();

    // Set LED GPIO to be output pin
    pinMode(PIN_LED, OUTPUT);
}

void loop()
{
    digitalWrite(PIN_LED, HIGH); // Turn on LED
    delay(1000);                 // Wait a bit
    digitalWrite(PIN_LED, LOW);  // Turn off LED
    delay(1000);                 // Wait a bit
}
