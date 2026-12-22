/**
 **************************************************
 *
 * @file        Inkplate3Driver.h
 * @brief       Low level driver for the Inkplate 3 e-paper panel
 *
 *              The Inkplate 3 uses a 2.9" 296x128 black and white HINK-E029A01 panel
 *              (SSD1608 class controller) driven over 4-wire SPI. The panel generates its own
 *              driving voltages, so the driver handles the panel LDO, reset, busy line and SPI.
 *
 *              This code is released under the GNU Lesser General Public License v3.0:
 *              https://www.gnu.org/licenses/lgpl-3.0.en.html Please review the LICENSE file
 *              included with this example. If you have any questions about licensing, please
 *              contact assistance@soldered.com Distributed as-is; no warranty is given.
 *
 * @authors     Josip Šimun Kuči @ Soldered
 ***************************************************/

#ifndef __INKPLATE3DRIVER_H__
#define __INKPLATE3DRIVER_H__

// Header guard for the Arduino include
#ifdef ARDUINO_ESP32S3_DEV

// Inkplate Board name.
#define INKPLATE_BOARD_NAME "Inkplate 3"

#include "Arduino.h"
#include "SPI.h"
#include "Wire.h"

#include "pins.h"

#include "../../graphics/Gif/Gif.h"
#include "../../graphics/Image/Image.h"

#include "../../graphics/GraphicsDefs.h"
#include "../../system/defines.h"

class Inkplate;

class EPDDriver
{
  public:
    void writePixelInternal(int16_t x, int16_t y, uint16_t color);
    int initDriver(Inkplate *_inkplatePtr);

    void display(bool _leaveOn = false);
    void partialUpdate(bool _forced = false, bool _leaveOn = false);
    void setFullUpdateThreshold(uint16_t _numberOfPartialUpdates);
    void clearDisplay();

    // Batch specific panel settings from the vendor
    void setVCOM(uint8_t _value);
    void setWaveform(const uint8_t *_fullLut, const uint8_t *_partialLut = NULL);

    int einkOn();
    void einkOff();
    uint8_t getPanelState();

    // Panel is 1-bit only, kept for API compatibility with other boards
    uint8_t getDisplayMode()
    {
        return INKPLATE_1BIT;
    }

    // No microSD slot on this board, kept for the shared image code
    int16_t getSdCardOk()
    {
        return 0;
    }

    Image image;
    Gif gif;

    uint8_t _beginDone = 0;

    // 1 bit per pixel, 1 = white, 0 = black, panel native orientation
    uint8_t *DMemoryNew = NULL;

  private:
    enum PanelLut
    {
        LUT_NONE = 0,
        LUT_FULL,
        LUT_PARTIAL,
    };

    void resetPanel();
    void initPanel();
    void loadLut(PanelLut _lut);
    void writeRam();
    void refresh();
    bool waitForEpd(uint32_t _timeout);
    void sendCommand(uint8_t _command);
    void sendData(const uint8_t *_data, uint32_t _n);
    void sendData(uint8_t _data);

    uint8_t _panelState = 0;
    PanelLut _loadedLut = LUT_NONE;
    uint8_t _blockPartial = 1;
    uint8_t _vcom = 0xA8;
    const uint8_t *_customLutFull = NULL;
    const uint8_t *_customLutPartial = NULL;
    uint16_t _partialUpdateLimiter = 0;
    uint16_t _partialUpdateCounter = 0;
    Inkplate *_inkplate;
};

#endif
#endif
