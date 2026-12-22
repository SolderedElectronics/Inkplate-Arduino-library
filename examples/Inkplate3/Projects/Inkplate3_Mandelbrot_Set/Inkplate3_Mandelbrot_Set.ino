/**
 **************************************************
 * @file        Inkplate3_Mandelbrot_Set.ino
 * @brief       Renders the Mandelbrot set on Inkplate 3 using per-pixel
 *              iteration in 1-bit black/white mode.
 *
 * @details     This example demonstrates CPU-based rendering of the Mandelbrot
 *              fractal directly into the Inkplate framebuffer. For each pixel
 *              on the 296x128 e-paper panel, the sketch maps screen
 *              coordinates to a region of the complex plane and iterates the
 *              Mandelbrot function up to MAXITERATIONS. Pixels that do not
 *              diverge within the iteration limit are drawn as black; others
 *              are white, producing a 1-bit (BW) fractal image.
 *
 *              Rendering is intentionally done in a simple nested loop. The
 *              Inkplate 3 panel is small, so the render takes only a few
 *              seconds before the final full refresh is sent to the panel.
 *              Progress is printed to Serial (one line per rendered row).
 *
 *              The panel is black and white only. Partial updates are possible,
 *              but this example performs a full-frame render followed by a full
 *              refresh. Rendering speed is limited by per-pixel double-precision
 *              math and the selected iteration count, so increasing
 *              MAXITERATIONS increases runtime. The vertical range (yFrom/yTo)
 *              is computed from the horizontal range so the fractal keeps its
 *              aspect ratio on the wide 296x128 screen. For a full-set view, a
 *              reference mapping is included in commented code. Expected output
 *              is a black/white Mandelbrot fractal image on the display plus
 *              Serial output showing the current rendered row index (0..127).
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      none
 * - Serial:     115200 baud
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Optionally adjust xFrom/xTo/yCenter to explore different regions and
 *    MAXITERATIONS to trade detail vs. render time.
 * 3) Upload the sketch to Inkplate 3.
 * 4) Open Serial Monitor at 115200 baud to watch rendering progress.
 * 5) Wait for the frame to finish rendering.
 * 6) The image stays on the display, the sketch does nothing more.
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

// Include Inkplate library to the sketch
#include "Inkplate.h"

#define MAXITERATIONS 150

// Create object on Inkplate library (Inkplate 3 is always black and white)
Inkplate display;

// Explore different positions to draw
// Some interesting ones can be found here http://www.cuug.ab.ca/dewara/mandelbrot/Mandelbrowser.html
double xFrom = -0.7423, xTo = -0.8463;
double yCenter = 0.1597;

// Vertical range, computed in setup() to keep the aspect ratio of the screen
double yFrom, yTo;

void setup()
{
    // Init serial communication to see rendering progress
    Serial.begin(115200);

    // Init library (you should call this function ONLY ONCE)
    display.begin();

    int w = display.width();  // 296
    int h = display.height(); // 128

    // Same scale on both axes, so the fractal is not stretched
    double ySpan = fabs(xTo - xFrom) * (double)h / (double)w;
    yFrom = yCenter - ySpan / 2.0;
    yTo = yCenter + ySpan / 2.0;

    // Clear the display and draw the set
    display.clearDisplay();
    for (int j = 0; j < h; ++j)
    {
        for (int i = 0; i < w; ++i)
        {
            display.drawPixel(i, j, colorAt(xFrom + (double)i * (xTo - xFrom) / (double)w,
                                            yFrom + (double)j * (yTo - yFrom) / (double)h));

            // For whole set (cropped at the top and bottom on this wide screen):
            // display.drawPixel(i, j, colorAt(-2.0 + (3.0 * (double)i / w), -0.65 + 1.3 * (double)j / h));
        }

        // Print rendering progress on the Serial Monitor
        Serial.println(j);
    }

    // When it gets to the last row, it's over. Print a message and display the set
    Serial.println("That's it!");
    display.display();
}

void loop()
{
    // Empty...
}

struct complex
{
    double re;
    double im;
};

void addComplex(struct complex *z, struct complex *c)
{
    z->re += c->re;
    z->im += c->im;
}

void squareComplex(struct complex *z)
{
    double re = z->re;
    double im = z->im;
    z->re = re * re - im * im;
    z->im = 2 * re * im;
}

double modulusComplexSqr(struct complex *z)
{
    return z->re * z->re + z->im * z->im;
}

uint8_t colorAt(double x, double y)
{
    struct complex z = {0.0, 0.0};
    struct complex c = {x, y};

    int i;
    for (i = 0; i < MAXITERATIONS && modulusComplexSqr(&z) <= 4.0; ++i)
    {
        squareComplex(&z);
        addComplex(&z, &c);
    }
    return (i == MAXITERATIONS) ? BLACK : WHITE;
}
