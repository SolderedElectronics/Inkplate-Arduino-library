/**
 **************************************************
 * @file        Inkplate3_Peripheral_Mode.ino
 * @brief       Enables UART-based Peripheral Mode control for Inkplate 3.
 *
 * @details     This example enables Peripheral Mode on the Inkplate 3,
 *              allowing external devices to control the e-paper display
 *              through a UART command interface instead of Arduino code.
 *
 *              In this mode, drawing commands, display updates, and other
 *              operations are sent as text commands over the serial
 *              connection. This allows Inkplate 3 to function as a
 *              display peripheral for systems such as PCs, Raspberry Pi,
 *              microcontrollers, or embedded Linux devices.
 *
 *              The sketch initializes the Inkplate display and a
 *              PeripheralMode command parser which listens for incoming
 *              UART commands and executes them in real time. It acts as a
 *              command interpreter and runs continuously, processing serial
 *              commands inside the main loop. UART pins, buffer size and
 *              timeout are set in settings.h.
 *
 *              Inkplate 3 has a 296x128 black and white panel, so colors are
 *              BLACK (1) and WHITE (0) only, and partial update is supported.
 *              It has no microSD card, RTC, battery monitor, temperature
 *              sensor or touchscreen, so those commands are not available.
 *              Images can be drawn from a web URL (after connecting to WiFi)
 *              or sent as a buffer. Because UART communication is relatively
 *              slow, sending large numbers of pixel-level commands (such as
 *              drawPixel loops) is inefficient.
 *
 *              Expected output: a "READY" message on Serial when Peripheral Mode
 *              is initialized, and the display updating according to received
 *              UART drawing commands.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      External controller device (optional)
 * - Serial:     115200 baud, standard parity, line ending "\n\r"
 *               (newline + carriage return)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB". Leave "USB CDC On Boot" disabled.
 * 2) Upload the sketch to the Inkplate 3.
 * 3) Connect to the board using a serial terminal or external device.
 * 4) Configure UART to 115200 baud with line ending "\n\r".
 * 5) Send supported Peripheral Mode commands to control the display.
 * 6) The device responds with "READY" when initialization completes.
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

// Include Inkplate library
#include "Inkplate.h"

// Include Peripheral Mode library
#include "InkplatePeripheralMode.h"

// Include the header file with sketch settings (buffer size, serial timeout, argument termination char, etc.)
#include "settings.h"

// Pointer to the singleton Peripheral Mode instance
PeripheralMode *peripheral;

// Create Inkplate 3 display object
Inkplate display;

void setup()
{
    // Initialize Inkplate library
    display.begin();

    // Create instance of Peripheral Mode object
    peripheral = PeripheralMode::getInstance();

    // Initialize Peripheral Mode (UART, display, buffer, etc.)
    if (!peripheral->begin(&Serial, &display, 115200ULL, SERIAL_UART_RX_PIN, SERIAL_UART_TX_PIN, SERIAL_BUFFER_SIZE))
    {
        // Send an error message to serial
        Serial.println("Peripheral Mode init failed!\nProgram halted!");

        // Stop program execution
        while (1);
    }

    Serial.println("READY");
}

void loop()
{
    // Check if there is incoming data on serial and process commands
    peripheral->getDataFromSerial(SERIAL_TIMEOUT_MS);
}
