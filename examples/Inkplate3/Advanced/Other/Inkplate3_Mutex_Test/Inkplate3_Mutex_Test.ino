/**
 **************************************************
 * @file        Inkplate3_Mutex_Test.ino
 * @brief       Two-task display mutex test for Inkplate 3.
 *
 * @details     Spawns two FreeRTOS tasks that independently draw and
 *              partial-update opposite sides of the screen. Each task
 *              acquires the display mutex before touching the framebuffer
 *              or calling partialUpdate(), preventing interleaved writes
 *              that would corrupt the output.
 *
 *              Left task:  bouncing square on the left half  (x 0..147)
 *              Right task: bouncing square on the right half (x 149..295)
 *
 *              To observe what happens without locking, comment out the
 *              display.displayLock() / displayUnlock() calls.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) Both squares bounce on their own half of the screen without corrupting
 *    each other's output.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Soldered
 * @date        2026-12-22
 * @license     GNU GPL V3
 ***************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h"

Inkplate display;

// Square size and bounce step (pixels)
static const int SQ  = 40;
static const int DY  = 4;

// Centre divider position, splits the 296 px wide screen in two halves
static const int MID = 148;

// ----------------------------------------------------------------
// Left task: square bounces vertically on the left half of screen
// ----------------------------------------------------------------
void taskLeft(void *pvParameters)
{
    int y  = 10;
    int dy = DY;

    while (true)
    {
        display.displayLock();

        // Erase the column used by this task, then draw the square
        display.fillRect(0, 0, MID, display.height(), WHITE);
        display.fillRect((MID - SQ) / 2, y, SQ, SQ, BLACK);
        display.partialUpdate(false, true);

        display.displayUnlock();

        y += dy;
        if (y < 0 || y + SQ > display.height())
            dy = -dy;

        vTaskDelay(pdMS_TO_TICKS(150));
    }
}

// ----------------------------------------------------------------
// Right task: square bounces vertically on the right half of screen
// ----------------------------------------------------------------
void taskRight(void *pvParameters)
{
    int y  = display.height() / 2;
    int dy = -DY;

    while (true)
    {
        display.displayLock();

        // Erase the column used by this task (the divider stays), then draw the square
        display.fillRect(MID + 1, 0, display.width() - MID - 1, display.height(), WHITE);
        display.fillRect(MID + (MID - SQ) / 2, y, SQ, SQ, BLACK);
        display.partialUpdate(false, true);

        display.displayUnlock();

        y += dy;
        if (y < 0 || y + SQ > display.height())
            dy = -dy;

        vTaskDelay(pdMS_TO_TICKS(150));
    }
}

void setup()
{
    Serial.begin(115200);

    display.begin();
    display.clearDisplay();

    // Draw a centre divider so the two task regions are visible
    display.drawFastVLine(MID, 0, display.height(), BLACK);
    display.display();

    // Pin tasks to different cores to maximise contention
    xTaskCreatePinnedToCore(taskLeft,  "TaskLeft",  4096, NULL, 1, NULL, 0);
    xTaskCreatePinnedToCore(taskRight, "TaskRight", 4096, NULL, 1, NULL, 1);
}

void loop()
{
    // Both tasks run independently; nothing to do in loop
    //vTaskDelay(pdMS_TO_TICKS(1000));
}
