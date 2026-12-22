/**
 **************************************************
 * @file        Inkplate3_Bluetooth_Serial.ino
 * @brief       BLE UART serial bridge example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to use Bluetooth Low Energy on the Inkplate 3
 *              to exchange text data between the board and a smartphone.
 *              The ESP32-S3 has no classic Bluetooth (SPP), so this example
 *              uses the Nordic UART Service (NUS), the common BLE serial
 *              profile supported by most BLE terminal apps. Text received from
 *              the phone is shown on the Inkplate display and logged to the
 *              Serial Monitor, while text sent from the Inkplate (via Serial
 *              Monitor) is forwarded to the connected phone.
 *
 *              NUS service: 6E400001-B5A3-F393-E0A9-E50E24DCCA9E
 *              RX (phone -> Inkplate, write): 6E400002-B5A3-F393-E0A9-E50E24DCCA9E
 *              TX (Inkplate -> phone, notify): 6E400003-B5A3-F393-E0A9-E50E24DCCA9E
 *
 *              Expected output is text received over BLE shown on the Inkplate
 *              display, with sent and received messages logged in the Serial
 *              Monitor. After a disconnect, the board starts advertising again
 *              so the phone can reconnect. Works on Android and iOS.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      BLE UART terminal app (e.g. nRF Connect, nRF Toolbox UART,
 *               Serial Bluetooth Terminal in BLE mode)
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) Open a BLE UART terminal app on your phone and connect to "Inkplate3".
 *    No pairing in the phone Bluetooth settings is needed.
 *    In nRF Connect, open the Nordic UART Service, enable notifications on
 *    TX and write text to RX.
 * 4) Send text from the phone and verify it appears on the Inkplate display
 *    and in the Serial Monitor.
 * 5) Send text from the Serial Monitor and verify it appears in the phone app.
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

// You can change the Bluetooth device name if you want
const char *btDeviceName = "Inkplate3";

// Include Inkplate library to the sketch
#include "Inkplate.h"

// BLE library bundled with the esp32 Arduino core. Its API changed in core 4.x,
// so pick the right implementation for the installed core.
#if ESP_ARDUINO_VERSION_MAJOR >= 4
#include <BLE.h>
#else
#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#endif

Inkplate display; // Create an object on Inkplate library

// Font scale for the text on the screen (default font is 6x8 px)
#define BIG_TEXT_SCALE   2
#define SMALL_TEXT_SCALE 1

// Nordic UART Service UUIDs
#define NUS_SERVICE_UUID "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_RX_UUID      "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_TX_UUID      "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

#if ESP_ARDUINO_VERSION_MAJOR >= 4
// Core 4.x has a ready made NUS Stream (auto advertising on disconnect)
BLEStream SerialBLE;

bool bleBegin(const char *_name)
{
    return (bool)SerialBLE.begin(_name);
}

int bleAvailable()
{
    return SerialBLE.available();
}

int bleRead()
{
    return SerialBLE.read();
}

void bleWrite(const uint8_t *_data, size_t _len)
{
    if (SerialBLE.connected())
        SerialBLE.write(_data, _len);
}
#else
// Core 2.x / 3.x: build the NUS service by hand
BLECharacteristic *txCharacteristic = NULL;
volatile bool bleConnected = false;

// Small ring buffer for the data received from the phone
#define RX_BUFFER_SIZE 512
volatile uint8_t rxBuffer[RX_BUFFER_SIZE];
volatile uint16_t rxHead = 0;
volatile uint16_t rxTail = 0;

class ServerCallbacks : public BLEServerCallbacks
{
    void onConnect(BLEServer *_server)
    {
        bleConnected = true;
    }

    void onDisconnect(BLEServer *_server)
    {
        bleConnected = false;
        // Start advertising again so the phone can reconnect
        _server->startAdvertising();
    }
};

class RxCallbacks : public BLECharacteristicCallbacks
{
    void onWrite(BLECharacteristic *_characteristic)
    {
        auto value = _characteristic->getValue();
        for (size_t i = 0; i < value.length(); i++)
        {
            uint16_t next = (rxHead + 1) % RX_BUFFER_SIZE;
            // Drop data if the buffer is full
            if (next == rxTail)
                break;
            rxBuffer[rxHead] = value[i];
            rxHead = next;
        }
    }
};

bool bleBegin(const char *_name)
{
    BLEDevice::init(_name);
    BLEServer *server = BLEDevice::createServer();
    if (server == NULL)
        return false;
    server->setCallbacks(new ServerCallbacks());

    BLEService *service = server->createService(NUS_SERVICE_UUID);

    txCharacteristic = service->createCharacteristic(NUS_TX_UUID, BLECharacteristic::PROPERTY_NOTIFY);
    txCharacteristic->addDescriptor(new BLE2902());

    BLECharacteristic *rxCharacteristic = service->createCharacteristic(
        NUS_RX_UUID, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
    rxCharacteristic->setCallbacks(new RxCallbacks());

    service->start();

    BLEAdvertising *advertising = BLEDevice::getAdvertising();
    advertising->addServiceUUID(NUS_SERVICE_UUID);
    advertising->setScanResponse(true);
    BLEDevice::startAdvertising();
    return true;
}

int bleAvailable()
{
    return (rxHead + RX_BUFFER_SIZE - rxTail) % RX_BUFFER_SIZE;
}

int bleRead()
{
    if (rxHead == rxTail)
        return -1;
    uint8_t c = rxBuffer[rxTail];
    rxTail = (rxTail + 1) % RX_BUFFER_SIZE;
    return c;
}

void bleWrite(const uint8_t *_data, size_t _len)
{
    if (!bleConnected || txCharacteristic == NULL)
        return;

    // Default BLE payload is 20 bytes, send in chunks
    while (_len)
    {
        size_t n = _len > 20 ? 20 : _len;
        txCharacteristic->setValue((uint8_t *)_data, n);
        txCharacteristic->notify();
        _data += n;
        _len -= n;
        delay(10);
    }
}
#endif

void setup()
{
    display.begin();                     // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay();              // Clear frame buffer of display
    display.setTextColor(BLACK, WHITE);  // Set text color to black on white background
    display.setTextSize(BIG_TEXT_SCALE); // Scale text to be 2 times bigger then original (5x7 px)
    display.println("BLE Serial Example");
    display.setTextSize(SMALL_TEXT_SCALE);
    display.println();
    display.display(); // Display on the screen

    // Init BLE UART
    if (!bleBegin(btDeviceName))
    {
        // Something goes wrong, print an error message
        display.println("An error occurred initializing BLE");
    }
    else
    {
        // BLE started successfully, print the messages on the screen
        display.println("Connect to \"Inkplate3\" with a BLE UART");
        display.println("app (e.g. nRF Connect) and send messages");
        display.println();
    }

    // Init serial communication
    Serial.begin(115200);

    // Display messages on the screen
    display.partialUpdate();
}

void loop()
{
    // If you type something on the serial port, send that data via BLE to the connected phone
    if (Serial.available())
    {
        // Load the whole message and send it
        uint8_t buffer[128];
        size_t n = 0;
        while (Serial.available() && n < sizeof(buffer))
        {
            buffer[n++] = Serial.read();
        }
        bleWrite(buffer, n);
    }

    // If there are bytes available to read in the BLE port, display those data on the screen
    if (bleAvailable())
    {
        // Check if the content fits on the screen expecting one line of the text
        if (display.getCursorY() + SMALL_TEXT_SCALE * 8 > display.height())
        {
            // Clear the frame buffer of the display and set cursor to the beginning of the screen
            display.setCursor(0, 0);
            display.clearDisplay();

            // Do a full refresh
            display.display();
        }

        // Load the whole message and print it on the screen
        while (bleAvailable())
        {
            int c = bleRead();
            if (c < 0)
                break;
            display.print((char)c);
            Serial.write((uint8_t)c);
        }

        // Actually display the message
        display.partialUpdate();
    }

    // Wait a bit
    delay(20);
}
