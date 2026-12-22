/**
 **************************************************
 * @file        Inkplate3_PNG_From_Buffer.ino
 * @brief       Display a PNG image stored in a memory buffer on Soldered Inkplate 3.
 *
 * @details     Demonstrates how to display a PNG file that is already in
 *              memory using drawPngFromBuffer(). Inkplate 3 has no microSD
 *              card slot, so here the PNG file is stored as a byte array in
 *              pngImage.h (in flash). The same technique applies to PNG data
 *              received from any source - a network socket, a serial transfer,
 *              a flash partition, etc. Just pass a pointer to the data and its
 *              length in bytes.
 *
 *              The included PNG is 296 x 128 pixels, 8-bit grayscale, so it
 *              covers the whole Inkplate 3 screen. The panel is black & white,
 *              so the image is dithered to black and white pixels while it is
 *              drawn. Dithering is enabled in this example; pass false as the
 *              fifth argument to disable it. PNG resolution should not exceed
 *              296 x 128 pixels. Expected output is the PNG image shown on the
 *              Inkplate display.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      pngImage.h (included next to this sketch)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) The PNG is decoded from the buffer and rendered on the e-paper display.
 * 4) To use your own image, convert a PNG file to a byte array (for example
 *    with "xxd -i image.png") and replace the array in pngImage.h.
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
#include "pngImage.h" // PNG file stored as a byte array (pngImage[], pngImage_len)

Inkplate display;

void setup()
{
    display.begin();
    display.clearDisplay();
    display.setTextColor(BLACK);
    display.setTextSize(2);

    // Draw the PNG from the in-memory buffer
    // Arguments are: buffer, buffer length in bytes, x, y, dither, invert
    if (!display.image.drawPngFromBuffer(pngImage, pngImage_len, 0, 0, true, false))
    {
        display.println("PNG decode error");
    }

    display.display();
}

void loop()
{
    // Nothing...
}
