/**
 **************************************************
 * @file        Inkplate3_Game_Of_Life.ino
 * @brief       Conway's Game of Life animation (community example) for Soldered Inkplate 3.
 *
 * @details     Community-created example that runs Conway's Game of Life on the
 *              Inkplate 3 e-paper display. A random initial grid is generated,
 *              then the cellular automaton evolves over time. The animation is
 *              drawn using rectangle fills per cell and updated using partial
 *              updates for speed, with an occasional full refresh to reduce
 *              ghosting and maintain image quality.
 *
 *              Inkplate 3 has a 296x128 black and white panel, so the cell size
 *              is picked randomly between 4 and 16 pixels (a 74x32 grid at most).
 *              A full refresh is performed periodically (FULLREFRESH) to reduce
 *              ghosting. Expected output is a continuously updating Game of Life
 *              animation with a periodic full refresh, re-randomizing
 *              automatically when the simulation becomes too static.
 *
 * Requirements:
 * - Board:      ESP32S3 Dev Module (PSRAM: OPI PSRAM, Flash Size: 8MB)
 * - Hardware:   Inkplate 3, USB cable
 * - Extra:      None
 * - Serial:     115200 baud (optional)
 *
 * How to use:
 * 1) Select "ESP32S3 Dev Module" from Tools -> Board, set PSRAM to "OPI PSRAM"
 *    and Flash Size to "8MB".
 * 2) Upload the sketch to Inkplate 3.
 * 3) The program generates a random initial state and starts the simulation.
 * 4) Watch the Game of Life evolve on the e-paper display.
 *
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 * @note        Original community author: claud9999
 *              (https://github.com/claud9999)
 *
 * @author      claud9999 (community), adapted for Soldered examples
 * @date        2026-12-22
 * @license     GNU GPL V3
 **************************************************/

// Precaution, the example also works without it
#ifndef ARDUINO_ESP32S3_DEV
#error "Wrong board selection for this example, please select ESP32S3 Dev Module in the boards menu."
#endif

#include "Inkplate.h"

Inkplate display;

// Screen size in the default landscape rotation
#define SCREEN_W 296
#define SCREEN_H 128

#define FULLREFRESH 40

#define MIN_CELLSZ 4
#define MAX_CELLSZ 16

// Initialize dimensions to the minimum size cell, maximum size arrays
int cell_size = 0, cols = 0, rows = 0, cell_maxage = 0, offset_x = 0, offset_y = 0;

char grid_a[(SCREEN_W / MIN_CELLSZ) * (SCREEN_H / MIN_CELLSZ)], grid_b[(SCREEN_W / MIN_CELLSZ) * (SCREEN_H / MIN_CELLSZ)];

char *grid_curr = grid_a, *grid_next = grid_b, *grid_tmp = NULL, cell_curr, cell_next;

int dx = 0, dy = 0, nx = 0, ny = 0, neighbors = 0, cell_delta = 0, frame_count = 0;

void randomize()
{
    cell_size = random(MIN_CELLSZ, MAX_CELLSZ + 1);

    // Compute the (rounded-down) number of rows and columns
    cols = SCREEN_W / cell_size;
    rows = SCREEN_H / cell_size;

    cell_maxage = (cell_size / 2) - 1;
    // Compute the "extra" space not covered by this grid, offset by half
    offset_x = (SCREEN_W - cols * cell_size) / 2;
    offset_y = (SCREEN_H - rows * cell_size) / 2;

    display.display();

    display.clearDisplay();

    // Compute a random density...
    int density = random(5, 15);

    // And for that density, populate the initial grid
    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
            grid_curr[j + i * cols] = random(density) == 0;
    }

    frame_count = 0;
}

void setup()
{
    Serial.begin(115200);
    display.begin();
    randomize();
}

void loop()
{
    cell_delta = 0;
    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            // Count neighboring cells
            neighbors = 0;
            for (dx = -1; dx < 2; dx++)
            {
                for (dy = -1; dy < 2; dy++)
                {
                    if (dx == 0 && dy == 0)
                        continue; // Skip "me"

                    nx = j + dx;
                    if (nx < 0)
                        nx = cols - 1;
                    else if (nx >= cols)
                        nx = 0;
                    ny = i + dy;
                    if (ny < 0)
                        ny = rows - 1;
                    else if (ny >= rows)
                        ny = 0;

                    if (grid_curr[nx + ny * cols])
                        neighbors++;
                }
            }

            cell_curr = grid_curr[j + i * cols];
            cell_next = 0;
            switch (neighbors)
            {
            case 2: // Alive with 2 neighbors remains alive
                if (!cell_curr)
                    break;
                // Else cell is alive drop through
            case 3: // 3 neighbors == alive
                cell_next = cell_curr + 1;
                if (cell_next > cell_maxage)
                    cell_next = cell_maxage;
            }

            if ((cell_next != 0 && cell_curr == 0) || (cell_next == 0 && cell_curr != 0))
                cell_delta++;

            if (cell_next)
            {
                // If this is a new cell, paint it black
                if (cell_next == 1)
                    display.fillRect(j * cell_size + offset_x, i * cell_size + offset_y, cell_size, cell_size, BLACK);
                // Otherwise paint the inside white depending on how old it is
                else
                    display.fillRect(j * cell_size + cell_size / 2 - cell_next + offset_x,
                                     i * cell_size + cell_size / 2 - cell_next + offset_y, cell_next * 2, cell_next * 2,
                                     WHITE);
            }
            else if (cell_curr)
            {
                // Otherwise it's died, paint the whole cell white
                display.fillRect(j * cell_size + offset_x, i * cell_size + offset_y, cell_size, cell_size, WHITE);
            }

            grid_next[j + i * cols] = cell_next;
        }
    }
    // Swap which grid is current
    grid_tmp = grid_next;
    grid_next = grid_curr;
    grid_curr = grid_tmp;

    // The longer this goes, the more cells this has,
    // The more change is required or we reset
    if (cell_delta * cell_size < frame_count)
        randomize();
    else
        frame_count++;

    // Update whole screen after FULLREFRESH partials
    if (frame_count % FULLREFRESH == 0)
        display.display();
    else
        display.partialUpdate();
}
