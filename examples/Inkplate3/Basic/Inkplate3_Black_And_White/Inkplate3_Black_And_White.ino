/**
 **************************************************
 * @file        Inkplate3_Black_And_White.ino
 * @brief       Black & white drawing demo using Adafruit GFX on Soldered Inkplate 3.
 *
 * @details     Demonstrates basic drawing and text rendering on the Inkplate 3
 *              (black & white panel) using Adafruit GFX-compatible
 *              functions. The example draws pixels, lines, shapes, polygons,
 *              and text in multiple sizes, and also shows how to render a
 *              monochrome bitmap (e.g. Soldered logo) using the Inkplate image
 *              helpers.
 *
 *              Expected output is a sequence of graphics demos: pixels, lines,
 *              rectangles, circles, triangles, rounded rectangles, ellipses,
 *              polygons, bitmap drawing and text rendering, with the final part
 *              continuously rotating and displaying text. The Inkplate 3 panel
 *              supports only BLACK and WHITE colors. Avoid refreshing the full
 *              display too often; the long delays here exist for demo clarity.
 *              For faster updates use partial update (see partial update
 *              examples).
 *
 *              Inkplate 3 has a 2.9" 296x128 panel. The library starts in
 *              landscape orientation, so display.width() is 296 and
 *              display.height() is 128.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      Optional bitmap header file (e.g. logo.h)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) The example cycles through multiple drawing demonstrations, each rendered
 *    to the framebuffer and then pushed to the e-paper display.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 * @note        Adafruit GFX reference:
 *              https://learn.adafruit.com/adafruit-gfx-graphics-library
 * @note        Image converter tool:
 *              https://tools.soldered.com/tools/image-converter/
 *
 * @author      Soldered
 * @date        2026-12-22
 * @license     GNU GPL V3
 **************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h" // Include Inkplate library to the sketch
#include "logo.h"     // Include header file for Soldered logo. You can see it in next tab inside Arduino IDE
Inkplate display;     // Create object on Inkplate library, Inkplate 3 is always in black & white mode

// Delay in milliseconds between screen refresh. Refreshing e-paper screens more often than 5s is not recommended
#define DELAY_MS 5000
// Want to refresh faster? Use partial update! Find example in "Inkplate3_Partial_Update"

void setup()
{
    display.begin();        // Init library (you should call this function ONLY ONCE)
    display.clearDisplay(); // Clear any data that may have been in (software) frame buffer.
    //(NOTE! This does not clean image on screen, it only clears it in the frame buffer inside ESP32).
    display.setCursor(16, 56);
    display.setTextColor(BLACK, WHITE); // Set black text with white background
    display.setTextSize(2);             // Set text size 2 times bigger than original (5 x 7 px)
    display.print("Welcome to Inkplate 3!");
    display.display(); // Write hello message on the screen
    delay(5000);       // Wait a little bit
}

void loop()
{
    // Screen size in the current rotation (296 x 128 in landscape)
    int w = display.width();
    int h = display.height();

    // Example will demostrate funcionality one by one. You always first set everything in the frame buffer and
    // afterwards you show it on the screen using display.display().

    // Let's start by drawing a pixel in the middle of the screen
    display.clearDisplay(); // Clear everytning that is inside frame buffer in ESP32
    displayCurrentAction(
        "Drawing a pixel"); // Function which writes small text at bottom left indicating what's currently done
                            // NOTE: you do not need displayCurrentAction function to use Inkplate!
    display.drawPixel(w / 2, h / 2, BLACK); // Draw one black pixel at X = 148, Y = 64 position in BLACK color
    display.display(); // Send image to display. You need to call this one each time you want to transfer frame buffer
                       // to the screen.
    delay(DELAY_MS);   // Wait a little bit

    // Now, let's draw some random pixels!
    display.clearDisplay(); // Clear everything that is inside frame buffer in ESP32
    for (int i = 0; i < 300; i++)
    {
        // Write 300 black pixels at random locations
        display.drawPixel(random(0, w), random(0, h), BLACK);
    }
    displayCurrentAction("Drawing 300 random pixels");
    display.display(); // Write everything from frame buffer to screen
    delay(DELAY_MS);   // Wait

    // Draw two diagonal lines accros screen
    display.clearDisplay();
    display.drawLine(0, 0, w - 1, h - 1, BLACK); // All of those drawing fuctions originate from Adafruit GFX library,
                                                 // so maybe you are already familiar
    display.drawLine(w - 1, 0, 0, h - 1, BLACK); // with those. Arguments are: start X, start Y, ending X, ending Y,
                                                 // color.
    displayCurrentAction("Drawing two diagonal lines");
    display.display();
    delay(DELAY_MS);

    // And again, let's draw some random lines on screen!
    display.clearDisplay();
    for (int i = 0; i < 30; i++)
    {
        display.drawLine(random(0, w), random(0, h), random(0, w), random(0, h), BLACK);
    }
    displayCurrentAction("Drawing 30 random lines");
    display.display();
    delay(DELAY_MS);

    // Let's draw some random thick lines on the screen!
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.drawThickLine(random(0, w), random(0, h), random(0, w), random(0, h), BLACK, (float)random(1, 8));
    }
    displayCurrentAction("Drawing 20 random thick lines");
    display.display();
    delay(DELAY_MS);

    // Now draw a horizontal...
    display.clearDisplay();
    display.drawFastHLine(55, 59, 186, BLACK); // Arguments are: starting X, starting Y, length, color
    displayCurrentAction("Drawing one horizontal line");
    display.display();
    delay(DELAY_MS);

    //... and one vertical line
    display.clearDisplay();
    display.drawFastVLine(148, 15, 95, BLACK); // Arguments are: starting X, starting Y, length, color
    displayCurrentAction("Drawing one vertical line");
    display.display();
    delay(DELAY_MS);

    // Now, let' make a grid using only horizontal and vertical lines
    display.clearDisplay();
    for (int i = 0; i < w; i += 8)
    {
        display.drawFastVLine(i, 0, h, BLACK);
    }
    for (int i = 0; i < h; i += 8)
    {
        display.drawFastHLine(0, i, w, BLACK);
    }
    displayCurrentAction("Grid of horizontal and vertical lines");
    display.display();
    delay(DELAY_MS);

    // Draw a rectangle in the center of the screen with a size of 160 x 80 pixels
    display.clearDisplay();
    display.drawRect(68, 20, 160, 80, BLACK); // Arguments are: start X, start Y, size X, size Y, color
    displayCurrentAction("Drawing rectangle");
    display.display();
    delay(DELAY_MS);

    // Draw rectangles on random location, size 30x40 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.drawRect(random(0, w), random(0, h), 30, 40, BLACK);
    }
    displayCurrentAction("Drawing many rectangles");
    display.display();
    delay(DELAY_MS);

    // Draw filled black rectangle at X = 68, Y = 20, size of 160x80 pixels
    display.clearDisplay();
    display.fillRect(68, 20, 160, 80, BLACK); // Arguments are: start X, start Y, size X, size Y, color
    displayCurrentAction("Drawing black rectangle");
    display.display();
    delay(DELAY_MS);

    // Draw filled black rectangles on random location, size of 15x15 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.fillRect(random(0, w), random(0, h), 15, 15, BLACK);
    }
    displayCurrentAction("Drawing many filled rectangles randomly");
    display.display();
    delay(DELAY_MS);

    // Draw circle at center of a screen with radius of 40 pixels
    display.clearDisplay();
    display.drawCircle(w / 2, h / 2, 40, BLACK); // Arguments are: start X, start Y, radius, color
    displayCurrentAction("Drawing a circle");
    display.display();
    delay(DELAY_MS);

    // Draw some circles at random location with radius of 12 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.drawCircle(random(0, w), random(0, h), 12, BLACK);
    }
    displayCurrentAction("Drawing many circles randomly");
    display.display();
    delay(DELAY_MS);

    // Draw black filled circle at center of a screen with radius of 40 pixels
    display.clearDisplay();
    display.fillCircle(w / 2, h / 2, 40, BLACK); // Arguments are: start X, start Y, radius, color
    displayCurrentAction("Drawing black-filled circle");
    display.display();
    delay(DELAY_MS);

    // Draw some black filled circles at random location with radius of 8 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.fillCircle(random(0, w), random(0, h), 8, BLACK);
    }
    displayCurrentAction("Drawing many filled circles randomly");
    display.display(); // To show stuff on screen, you always need to call display.display();
    delay(DELAY_MS);

    // Draw rounded rectangle at X = 68, Y = 20 and size of 160x80 pixels and radius of 10 pixels
    display.clearDisplay();
    display.drawRoundRect(68, 20, 160, 80, 10, BLACK); // Arguments are: start X, start Y, size X, size Y, radius, color
    displayCurrentAction("Drawing rectangle with rounded edges");
    display.display();
    delay(DELAY_MS);

    // Draw rounded rectangles on random location, size 30x40 pixels, radius of 5 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.drawRoundRect(random(0, w), random(0, h), 30, 40, 5, BLACK);
    }
    displayCurrentAction("Drawing many rounded edges rectangles");
    display.display();
    delay(DELAY_MS);

    // Draw filled black rect at X = 68, Y = 20, size of 160x80 pixels and radius of 10 pixels
    display.clearDisplay();
    display.fillRoundRect(68, 20, 160, 80, 10, BLACK); // Arguments are: start X, start Y, size X, size Y, radius, color
    displayCurrentAction("This is filled rectangle with rounded edges");
    display.display();
    delay(DELAY_MS);

    // Draw filled black rects on random location, size of 15x15 pixels, radius of 3 pixels
    display.clearDisplay();
    for (int i = 0; i < 20; i++)
    {
        display.fillRoundRect(random(0, w), random(0, h), 15, 15, 3, BLACK);
    }
    displayCurrentAction("Random rounded edge filled rectangles");
    display.display();
    delay(DELAY_MS);

    // Draw simple triangle
    display.clearDisplay();
    display.drawTriangle(88, 110, 148, 10, 208, 110, BLACK); // Arguments are: X1, Y1, X2, Y2, X3, Y3, color
    displayCurrentAction("Drawing triangle");
    display.display();
    delay(DELAY_MS);

    // Draw filled triangle inside simple triangle (so no display.clearDisplay() this time)
    display.fillTriangle(113, 98, 148, 38, 183, 98, BLACK); // Arguments are: X1, Y1, X2, Y2, X3, Y3, color
    displayCurrentAction("Drawing triangle inside exsisting one");
    display.display();
    delay(DELAY_MS);

    // Display some bitmap on screen. We are going to display Soldered logo on display at location X = 8, Y = 30
    // Image is 280x56 pixels and we want to every pixel of this bitmap to be black.
    display.clearDisplay();
    display.image.draw(logo, 8, 30, logo_w, logo_h,
                       BLACK); // Arguments are: array variable name, start X, start Y, size X, size Y, color
    displayCurrentAction("Drawing Soldered logo");
    display.display();
    delay(DELAY_MS);

    // Write some text on screen with different sizes
    // Text height is 8 px times the text size, so sizes 1 to 3 fit twice on the screen
    int textY[] = {2, 12, 30};
    display.clearDisplay();
    for (int i = 0; i < 3; i++)
    {
        display.setTextSize(i + 1);     // textSize parameter starts at 1 and goes up to 3 here
        display.setCursor(4, textY[i]); // setCursor works as same as on LCD displays - sets "the cursor" at
                                        // the place you want to write someting next
        display.print("INKPLATE 3!");   // The actual text you want to show on e-paper as String
    }
    displayCurrentAction("Text in different sizes");
    display.display(); // To show stuff on screen, you always need to call display.display();
    delay(DELAY_MS);

    // Write same text on different location, but now invert colors (text is white, text background is black), without
    // cleaning the previous text
    display.setTextColor(WHITE, BLACK); // First argument is text color, while second argument is background color. In
                                        // BW, there are only two options: BLACK & WHITE
    for (int i = 0; i < 3; i++)
    {
        display.setTextSize(i + 1);
        display.setCursor(4, textY[i] + 56);
        display.print("INKPLATE 3!");
    }
    display.setTextColor(BLACK, WHITE); // Back to black text for the next demos
    display.display();
    delay(DELAY_MS);

    // Draws an elipse with x radius, y radius, center x, center y and color
    display.clearDisplay();
    display.drawElipse(100, 45, w / 2, 58, BLACK);
    displayCurrentAction("Drawing an elipse");
    display.display();

    delay(DELAY_MS);

    // Fills an elipse with x radius, y radius, center x, center y and color
    display.clearDisplay();
    display.fillElipse(100, 45, w / 2, 58, BLACK);
    displayCurrentAction("Drawing a filled elipse");
    display.display();

    delay(DELAY_MS);

    // Code block for generating random points and sorting them in a counter
    // clockwise direction.
    int xt[10];
    int yt[10];
    int n = 10;
    for (int i = 0; i < n; ++i)
    {
        xt[i] = random(10, w - 10);
        yt[i] = random(5, 110);
    }
    int k;
    for (int i = 0; i < n - 1; ++i)
        for (int j = i + 1; j < n; ++j)
            if (atan2(yt[j] - 58, xt[j] - 148) < atan2(yt[i] - 58, xt[i] - 148))
            {
                k = xt[i], xt[i] = xt[j], xt[j] = k;
                k = yt[i], yt[i] = yt[j], yt[j] = k;
            }

    // Draws a polygon, from x and y coordinate arrays of n points in color c
    display.clearDisplay();
    display.drawPolygon(xt, yt, n, BLACK);
    displayCurrentAction("Drawing a polygon");
    display.display();

    delay(DELAY_MS);

    // Fills a polygon, from x and y coordinate arrays of n points in color c,
    // Points need to be counter clockwise sorted
    // Method can be quite slow for now, probably will improve
    display.clearDisplay();
    display.fillPolygon(xt, yt, n, BLACK);
    displayCurrentAction("Drawing a filled polygon");
    display.display();

    delay(DELAY_MS);

    // Write text and rotate it by 90 deg. forever
    // Size 2 is used so the text also fits in portrait (128 px wide)
    int r = 0;
    display.setTextSize(2);
    display.setTextColor(WHITE, BLACK);
    while (true)
    {
        display.setCursor(4, 4);
        display.clearDisplay();
        display.setRotation(
            r % 4); // Set rotation will sent rotation for the entire display, so you can use it sideways or upside-down
        display.print("INKPLATE 3");
        display.display();
        r++;
        delay(DELAY_MS);
    }
}

// Small function that will write on the screen what function is currently in demonstration.
void displayCurrentAction(String text)
{
    display.setTextSize(1);
    display.setCursor(2, 119);
    display.print(text);
}
