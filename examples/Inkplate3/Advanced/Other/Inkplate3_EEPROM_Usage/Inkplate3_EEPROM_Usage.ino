/**
 **************************************************
 * @file        Inkplate3_EEPROM_Usage.ino
 * @brief       EEPROM read/write example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to use the EEPROM on Inkplate 3 to store data
 *              that persists across resets and power cycles. The example shows
 *              how to clear, write, and read user data from EEPROM.
 *
 *              On the ESP32-S3 the EEPROM library emulates EEPROM in a flash
 *              partition, so the data survives resets and power cycles. The
 *              Inkplate library does not store any data in EEPROM on
 *              Inkplate 3 (the panel waveform is stored in the library
 *              itself), so the whole EEPROM area can be used by your sketch.
 *              Expected output is a set of messages indicating EEPROM clearing,
 *              writing and reading, followed by a list of values read back from
 *              EEPROM shown on the display.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      None
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) The display will first clear user EEPROM data.
 * 4) Sample data is written to EEPROM.
 * 5) Stored data is read back and shown on the display.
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

#include "EEPROM.h"   // Include ESP32 EEPROM library
#include "Inkplate.h" // Include Inkplate library to the sketch

#define EEPROM_SIZE 128 // How much data to write to EEPROM in this example

Inkplate display; // Create object on Inkplate library, Inkplate 3 is always in monochrome mode

void setup()
{
    display.begin(); // Init library (you should call this function ONLY ONCE)

    // Init EEPROM library with 128 of EEPROM size.
    EEPROM.begin(EEPROM_SIZE);

    // Smallest text size, so all 128 values fit on the 296x128 screen
    display.setTextSize(1);                // Set text size
    display.setTextColor(BLACK, WHITE);    // Set text color
    display.println("Clearing EEPROM..."); // Print message
    display.display();                     // Full refresh the display
    clearEEPROM();                         // Clear user EEPROM data
    delay(500);                            // Wait a little bit...

    display.println("Writing data to EEPROM..."); // Print message
    display.partialUpdate();                      // Use partial updates for refreshing the display
    writeEEPROM();                                // Write some data to EEPROM
    delay(500);                                   // Wait a little bit...

    display.println("Reading data from EEPROM:"); // Print message
    display.partialUpdate();                      // Use partial updates for refreshing the display
    printEEPROM();                                // Read data from EEPROM and display it on screen
}

void loop()
{
    // Empty...
}

// Function for clearing EEPROM data
void clearEEPROM()
{
    // Go through each address and clear it (write 0)
    for (int i = 0; i < EEPROM_SIZE; i++)
    {
        EEPROM.write(i, 0);
    }
    EEPROM.commit();
}

// Function writes data to EEPROM
void writeEEPROM()
{
    // Go through each address and write current index
    for (int i = 0; i < EEPROM_SIZE; i++)
    {
        EEPROM.write(i, i);
    }
    EEPROM.commit();
}

// Function reads back previously written data and displays it on screen
void printEEPROM()
{
    // Go through each address and read a value from it
    for (int i = 0; i < EEPROM_SIZE; i++)
    {
        // Print read value in decimal
        display.print(EEPROM.read(i), DEC);

        // Print a comma after each number except the last one
        if (i != EEPROM_SIZE - 1)
            display.print(", ");
    }
    display.partialUpdate();
}
