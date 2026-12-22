/**
 **************************************************
 * @file        Inkplate3_Dither_Kernels.ino
 * @brief       Switch dithering kernels when drawing an image on Soldered Inkplate 3.
 *
 * @details     Demonstrates how to select a different error-diffusion dithering
 *              kernel before drawing an image. The kernel controls how the
 *              error from reducing the source image to the display's black &
 *              white palette is spread to neighboring pixels - different
 *              kernels trade off sharpness, noise and speed.
 *
 *              Inkplate 3 has no microSD card slot, so the image used here is a
 *              296 x 128 px grayscale PNG stored as a byte array in pngImage.h
 *              and drawn with drawPngFromBuffer().
 *
 *              Available kernels (Image::DitherKernel enum):
 *              FloydSteinberg    - default, classic error diffusion
 *              JarvisJudiceNinke - wider diffusion, smoother, slower
 *              Atkinson          - lighter diffusion, less noise, used on classic Mac
 *              Burkes            - simplified JJN variant
 *              Stucki            - similar to JJN, sharper
 *              SierraLite        - lightweight, fast
 *              ReducedDiffusion  - minimal diffusion, faster/coarser
 *
 *              Call setDitherKernel() before drawing - it only affects draw calls
 *              made afterwards with dithering enabled. This example cycles through
 *              every kernel, redrawing the same image and refreshing the display
 *              once per kernel so the results can be compared.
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
 * 3) The image is drawn once per kernel, refreshing the display between each one.
 *    The kernel name is shown in the top left corner.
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
#include "pngImage.h" // 296 x 128 px grayscale PNG stored as a byte array (pngImage[], pngImage_len)

Inkplate display;

Image::DitherKernel kernels[] = {
    Image::FloydSteinberg, Image::JarvisJudiceNinke, Image::Atkinson,     Image::Burkes,
    Image::Stucki,         Image::SierraLite,        Image::ReducedDiffusion,
};
const char *kernelNames[] = {
    "Floyd-Steinberg", "Jarvis-Judice-Ninke", "Atkinson", "Burkes", "Stucki", "Sierra Lite", "Reduced Diffusion",
};
const uint8_t kernelCount = sizeof(kernels) / sizeof(kernels[0]);

void setup()
{
    display.begin();

    for (uint8_t i = 0; i < kernelCount; i++)
    {
        display.clearDisplay();

        // Select the kernel used for all subsequent dithered draws
        display.image.setDitherKernel(kernels[i]);

        if (!display.image.drawPngFromBuffer(pngImage, pngImage_len, 0, 0, true, false))
        {
            display.setCursor(0, 20);
            display.println("Image decode error");
        }

        // Kernel name on a white label over the image
        display.setTextColor(BLACK);
        display.setTextSize(1);
        display.fillRect(0, 0, 6 * (8 + strlen(kernelNames[i])) + 3, 11, WHITE);
        display.setCursor(2, 2);
        display.print("Kernel: ");
        display.print(kernelNames[i]);

        display.display();
        delay(5000);
    }
}

void loop()
{
    // Nothing...
}
