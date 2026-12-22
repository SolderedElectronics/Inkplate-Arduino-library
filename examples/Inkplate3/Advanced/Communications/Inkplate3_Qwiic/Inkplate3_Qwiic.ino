/**
 **************************************************
 * @file        Inkplate3_Qwiic.ino
 * @brief       I2C (Qwiic) scanner example for Soldered Inkplate 3.
 *
 * @details     Scans the I2C bus for connected Qwiic/I2C devices and displays
 *              detected device addresses both on the Serial Monitor and on
 *              the Inkplate 3 e-paper display. Useful for validating proper
 *              wiring and confirming device communication.
 *
 *              The Qwiic connector on Inkplate 3 uses SDA = GPIO8 and
 *              SCL = GPIO9 (INKPLATE_I2C_SDA / INKPLATE_I2C_SCL). Valid I2C
 *              addresses range from 0x01 to 0x7E and the scan repeats every
 *              5 seconds. Expected output is a list of detected I2C device
 *              addresses on the Inkplate display, with scanning progress and
 *              addresses logged in the Serial Monitor.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable, optional Qwiic/I2C device
 * - Extra:      None
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Connect a Qwiic/I2C device to the Inkplate.
 * 3) Upload the sketch to Inkplate 3.
 * 4) Open the Serial Monitor (115200 baud).
 * 5) Detected I2C addresses will be shown on both the display and Serial.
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
#include "Wire.h"

// Create Inkplate object
Inkplate display;

// Found addresses are listed in columns to fit the small screen
#define LIST_START_Y 24
#define LINE_HEIGHT  10
#define COLUMN_WIDTH 74

void setup()
{
    // Initialize Inkplate
    display.begin();
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(BLACK);
    display.setCursor(0, 0);
    display.println("Inkplate I2C Scanner");
    display.display();

    // Initialize I2C on the Qwiic pins and Serial
    Wire.begin(INKPLATE_I2C_SDA, INKPLATE_I2C_SCL);
    Serial.begin(115200);

    Serial.println("\nSoldered Inkplate I2C Scanner!");
}

void loop()
{
    byte error, address;
    int nDevices = 0;
    int xCursor = 0;            // Horizontal position of the current column
    int yCursor = LIST_START_Y; // Vertical position for listing devices

    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.println("Scanning I2C...");
    display.setTextSize(1);

    Serial.println("Scanning...");

    for (address = 1; address < 127; address++)
    {
        Wire.beginTransmission(address);
        error = Wire.endTransmission();

        if (error == 0)
        {
            Serial.print("I2C device found at address 0x");
            if (address < 16)
                Serial.print("0");
            Serial.print(address, HEX);
            Serial.println(" !");

            // Only draw if there is still room on the screen
            if (xCursor + COLUMN_WIDTH <= display.width())
            {
                display.setCursor(xCursor, yCursor);
                display.print("Found: 0x");
                if (address < 16)
                    display.print("0");
                display.print(address, HEX);
            }

            // Move to the next line, or the next column if this one is full
            yCursor += LINE_HEIGHT;
            if (yCursor + LINE_HEIGHT > display.height())
            {
                yCursor = LIST_START_Y;
                xCursor += COLUMN_WIDTH;
            }
            nDevices++;
        }
        else if (error == 4)
        {
            Serial.print("Unknown error at address 0x");
            if (address < 16)
                Serial.print("0");
            Serial.println(address, HEX);
        }
    }

    if (nDevices == 0)
    {
        Serial.println("No I2C devices found\n");
        display.setCursor(0, yCursor);
        display.println("No devices found.");
    }
    else
    {
        Serial.println("Done.\n");
    }

    display.display();

    delay(5000);
}
