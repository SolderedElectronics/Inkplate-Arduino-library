/**
 **************************************************
 * @file        Inkplate3_TextBox.ino
 * @brief       TextBox usage example for Soldered Inkplate 3.
 *
 * @details     Demonstrates how to use the drawTextBox() function to render
 *              multi-line text inside a defined rectangular area.
 *              The example shows:
 *              - A basic TextBox with default parameters.
 *              - A fully customized TextBox using a custom font,
 *                text scaling, spacing, and optional border.
 *
 *              If a word does not fit at the end of a row, it automatically
 *              wraps to the next line. If the text exceeds the lower boundary
 *              of the box, it ends with three dots (...) to indicate that
 *              not all text is displayed.
 *
 *              Inkplate 3 has a black & white 296x128 panel, so both boxes
 *              are placed side by side and a small font (FreeSans9pt7b, copied from
 *              the library's Fonts folder) is used. Some custom fonts are
 *              drawn bottom-to-top and may require a vertical offset for
 *              correct positioning. Always call display.display() after
 *              drawing operations to update the physical e-paper screen.
 *              Expected result is two text boxes rendered on the screen: a
 *              default TextBox and a custom styled TextBox using the FreeSans
 *              font.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      Custom font file (e.g. FreeSans9pt7b.h, next to this sketch)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) Both text boxes are drawn and shown after the display refreshes.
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

#include "Inkplate.h" //Include Inkplate library to the sketch
#include "FreeSans9pt7b.h" // Copied from the library Fonts folder
Inkplate display; // Create an object on Inkplate library, Inkplate 3 is always in 1 Bit mode (BW)

// Define the text you will show in the text box
const char* text="This is an example of a text written in a textbox. When a word doesn't fit into the current row, it goes to the next one."\
" If the text reaches the lower bound, it ends with three dots (...) to mark that the text isnt displayed fully";

void setup()
{
    display.begin();        // Init Inkplate library (you should call this function ONLY ONCE)
    display.clearDisplay(); // Clear frame buffer of display
    display.display();      // Put clear image on display

    // Create a text box without any optional parameters
    // x0- x coordinate of upper left corner
    // y0- y coordinate of upper left corner
    // x1- x coordinate of bottom right corner
    // y1- y coordinate of bottom right corner
    // text - text we want to display
    display.drawTextBox(4,4,124,124,text);

    // Create a text box with all parameters
    // x0- x coordinate of upper left corner
    // y0- y coordinate of upper left corner
    // x1- x coordinate of bottom right corner
    // y1- y coordinate of bottom right corner
    // text - text we want to display
    // textSizeMultiplier - by what factor we want to enlarge the size of a font
    // font - address of selected custom font
    // verticalSpacing - how many pixels between each row of text
    // showBorder - Create a visible rectangle around the box
    // fontSize - size of the used font in pt, used to estimate how many characters fit in a row.
    //            FreeSans glyphs are wider than that estimate, so a slightly bigger value (12) is
    //            passed here for the 9 pt font to keep each row inside the box.
    int offset=13; // Note - some custom fonts are drawn from bottom-to-top which requires an offset, use an offset that best suits the font you use
    display.drawTextBox(132,4+offset,292,124,text,1,&FreeSans9pt7b,17,false,12);

    // Display both text boxes
    display.display();
}

void loop()
{
    // Nothing...
}
