/**
 **************************************************
 *
 * @file        Inkplate3Driver.cpp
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

// Header guard for the Arduino include
#ifdef ARDUINO_ESP32S3_DEV
#include "Inkplate3Driver.h"
#include "Inkplate.h"
#include "../../system/inkplateSemaphore.h"
#include "driver/gpio.h"
#include "esp_system.h"

// Panel has its own SPI bus, keep the default SPI free for the header pins
static SPIClass epdSPI(HSPI);

// Datasheet minimum SCLK cycle is 250 ns
static SPISettings epdSpiSettings(4000000UL, MSBFIRST, SPI_MODE0);

#define EPD_FRAMEBUFFER_SIZE (E_INK_WIDTH * E_INK_HEIGHT / 8)

// Size of the LUT register 0x32
#define EPD_LUT_SIZE 30

// Panel OTP has no usable waveform, so the LUT is always written over SPI.
// Default LUTs are the common 2.9" SSD1608 (Waveshare v1) tables, setWaveform() can override them.
static const uint8_t lutFullDefault[EPD_LUT_SIZE] = {0x02, 0x02, 0x01, 0x11, 0x12, 0x12, 0x22, 0x22, 0x66, 0x69,
                                                     0x69, 0x59, 0x58, 0x99, 0x99, 0x88, 0x00, 0x00, 0x00, 0x00,
                                                     0xF8, 0xB4, 0x13, 0x51, 0x35, 0x51, 0x51, 0x19, 0x01, 0x00};

static const uint8_t lutPartialDefault[EPD_LUT_SIZE] = {0x10, 0x18, 0x18, 0x08, 0x18, 0x18, 0x08, 0x00, 0x00, 0x00,
                                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                        0x13, 0x14, 0x44, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/**
 * @brief       writePixelInternal sets pixel data for (x, y) pixel position
 *
 * @param       int16_t x0
 *              x position, will be changed depending on rotation
 * @param       int16_t y0
 *              y position, will be changed depending on rotation
 * @param       uint16_t color
 *              BLACK (1) or WHITE (0)
 *
 * @note        If x0 or y0 are out of screen borders, function will exit.
 */
void EPDDriver::writePixelInternal(int16_t x0, int16_t y0, uint16_t color)
{
    if (x0 > _inkplate->width() - 1 || y0 > _inkplate->height() - 1 || x0 < 0 || y0 < 0)
        return;

    switch (_inkplate->getRotation())
    {
    case 1:
        _swap_int16_t(x0, y0);
        x0 = E_INK_WIDTH - x0 - 1;
        break;
    case 2:
        x0 = E_INK_WIDTH - x0 - 1;
        y0 = E_INK_HEIGHT - y0 - 1;
        break;
    case 3:
        _swap_int16_t(x0, y0);
        y0 = E_INK_HEIGHT - y0 - 1;
        break;
    }

    // Panel is mounted rotated 180 degrees
    x0 = E_INK_WIDTH - x0 - 1;
    y0 = E_INK_HEIGHT - y0 - 1;

    // One byte holds 8 horizontal pixels, MSB is the leftmost one
    uint32_t _pos = (E_INK_WIDTH / 8) * y0 + (x0 >> 3);
    uint8_t _mask = 0x80 >> (x0 & 7);

    if (color & 1)
        DMemoryNew[_pos] &= ~_mask;
    else
        DMemoryNew[_pos] |= _mask;
}

/**
 * @brief       initDriver allocates the frame buffer and checks the panel
 *
 * @param       Inkplate *_inkplatePtr
 *              Pointer to the main Inkplate object
 *
 * @return      1 if initialization is successful, 0 if it failed
 */
int EPDDriver::initDriver(Inkplate *_inkplatePtr)
{
    if (!_beginDone)
    {
        _inkplate = _inkplatePtr;

        image.begin(_inkplatePtr);
        gif.begin(_inkplatePtr);

        DMemoryNew = (uint8_t *)malloc(EPD_FRAMEBUFFER_SIZE);
        if (DMemoryNew == NULL)
            return 0;

        clearDisplay();

        // Panel LDO is held on through ESP32 deep sleep so the panel keeps its last frame.
        // Only power cycle the panel on a cold boot.
        gpio_hold_dis((gpio_num_t)EPAPER_POWER_PIN);
        pinMode(EPAPER_POWER_PIN, OUTPUT);
        if (esp_reset_reason() != ESP_RST_DEEPSLEEP)
        {
            digitalWrite(EPAPER_POWER_PIN, LOW);
            delay(10);
        }
        else
        {
            digitalWrite(EPAPER_POWER_PIN, HIGH);
        }

        pinMode(INKPLATE_USER_BUTTON, INPUT_PULLUP);

        // Landscape by default
        _inkplate->setRotation(1);

        _beginDone = 1;
    }

    // Check that the panel responds, then put it to sleep
    if (!einkOn())
        return 0;
    einkOff();

    return 1;
}

/**
 * @brief       clearDisplay clears the frame buffer to white
 *
 * @note        This does not clear the screen, call display() after it.
 */
void EPDDriver::clearDisplay()
{
    memset(DMemoryNew, 0xFF, EPD_FRAMEBUFFER_SIZE);
}

/**
 * @brief       display does a full refresh of the panel from the frame buffer
 *
 * @param       bool _leaveOn
 *              If true, panel is not put into deep sleep after the update, so the
 *              next update starts faster.
 */
void EPDDriver::display(bool _leaveOn)
{
    displayStart();

    if (getPanelState() || einkOn())
    {
        loadLut(LUT_FULL);
        writeRam();
        refresh();

        // Controller swaps RAM banks after an update, fill the other one too
        writeRam();

        _blockPartial = 0;
        _partialUpdateCounter = 0;

        if (!_leaveOn)
            einkOff();
    }

    displayEnd();
}

/**
 * @brief       partialUpdate refreshes the panel without the full flashing waveform
 *
 * @param       bool _forced
 *              Do a partial update even if no full update was done since begin()
 * @param       bool _leaveOn
 *              If true, panel is not put into deep sleep after the update
 *
 * @note        First update after begin() is always a full one unless forced, since the
 *              panel RAM content is unknown.
 */
void EPDDriver::partialUpdate(bool _forced, bool _leaveOn)
{
    if (_blockPartial && !_forced)
    {
        display(_leaveOn);
        return;
    }

    if (_partialUpdateLimiter != 0 && _partialUpdateCounter >= _partialUpdateLimiter)
    {
        display(_leaveOn);
        return;
    }

    displayStart();

    if (getPanelState() || einkOn())
    {
        loadLut(LUT_PARTIAL);
        writeRam();
        refresh();
        writeRam();

        if (_partialUpdateLimiter != 0)
            _partialUpdateCounter++;

        if (!_leaveOn)
            einkOff();
    }

    displayEnd();
}

/**
 * @brief       Set the number of partial updates after which a full update is done
 *
 * @param       uint16_t _numberOfPartialUpdates
 *              0 disables automatic full updates
 */
void EPDDriver::setFullUpdateThreshold(uint16_t _numberOfPartialUpdates)
{
    _partialUpdateLimiter = _numberOfPartialUpdates;
    _partialUpdateCounter = 0;
}

/**
 * @brief       einkOn powers the panel, resets and initializes the controller
 *
 * @return      1 if the panel responded, 0 on busy timeout
 */
int EPDDriver::einkOn()
{
    if (getPanelState())
        return 1;

    // Panel LDO on
    gpio_hold_dis((gpio_num_t)EPAPER_POWER_PIN);
    pinMode(EPAPER_POWER_PIN, OUTPUT);
    digitalWrite(EPAPER_POWER_PIN, HIGH);

    pinMode(EPAPER_CS_PIN, OUTPUT);
    pinMode(EPAPER_DC_PIN, OUTPUT);
    pinMode(EPAPER_RST_PIN, OUTPUT);
    pinMode(EPAPER_BS1_PIN, OUTPUT);
    pinMode(EPAPER_BUSY_PIN, INPUT);

    digitalWrite(EPAPER_CS_PIN, HIGH);
    // BS1 low selects 4-wire SPI
    digitalWrite(EPAPER_BS1_PIN, LOW);

    epdSPI.begin(EPAPER_CLK, -1, EPAPER_DIN, -1);

    delay(10);

    resetPanel();
    if (!waitForEpd(BUSY_TIMEOUT_MS))
        return 0;

    initPanel();
    _loadedLut = LUT_NONE;
    _panelState = 1;

    return 1;
}

/**
 * @brief       einkOff puts the panel controller into deep sleep
 *
 * @note        Panel LDO stays on, and is held on through ESP32 deep sleep, so the panel
 *              RAM keeps the last image for partial updates.
 */
void EPDDriver::einkOff()
{
    if (!getPanelState())
        return;

    sendCommand(0x10); // Deep sleep
    sendData(0x01);
    delay(1);

    epdSPI.end();

    // Keep the LDO enable latched high if the ESP32 goes to deep sleep
    gpio_hold_en((gpio_num_t)EPAPER_POWER_PIN);

    _panelState = 0;
    _loadedLut = LUT_NONE;
}

/**
 * @brief       Returns the current panel state
 *
 * @return      1 if the panel is awake, 0 if it is in deep sleep or off
 */
uint8_t EPDDriver::getPanelState()
{
    return _panelState;
}

/**
 * @brief       Hardware reset of the panel controller
 */
void EPDDriver::resetPanel()
{
    digitalWrite(EPAPER_RST_PIN, LOW);
    delay(10);
    digitalWrite(EPAPER_RST_PIN, HIGH);
    delay(10);
}

/**
 * @brief       Sends the panel init sequence
 */
void EPDDriver::initPanel()
{
    // Driver output control, MUX = 296 gates, GD = 0, SM = 0, TB = 0
    sendCommand(0x01);
    sendData((E_INK_HEIGHT - 1) & 0xFF);
    sendData((E_INK_HEIGHT - 1) >> 8);
    sendData(0x00);

    // Booster soft start
    sendCommand(0x0C);
    sendData(0xD7);
    sendData(0xD6);
    sendData(0x9D);

    // 50 Hz frame rate, values from the A1 reference flow
    sendCommand(0x3A);
    sendData(0x1A);
    sendCommand(0x3B);
    sendData(0x08);

    // Border follows LUT transition 11 (white to white), POR value leaves it floating (HiZ)
    sendCommand(0x3C);
    sendData(0x03);

    // X increment, Y increment, address counter moves in X
    sendCommand(0x11);
    sendData(0x03);

    // VCOM is not taken from OTP, always write it
    sendCommand(0x2C);
    sendData(_vcom);
}

/**
 * @brief       Writes the full or partial LUT into the LUT register (0x32)
 *
 * @param       PanelLut _lut
 *              LUT_FULL or LUT_PARTIAL
 */
void EPDDriver::loadLut(PanelLut _lut)
{
    if (_lut == _loadedLut)
        return;

    const uint8_t *_data;
    if (_lut == LUT_FULL)
        _data = _customLutFull ? _customLutFull : lutFullDefault;
    else
        _data = _customLutPartial ? _customLutPartial : lutPartialDefault;

    sendCommand(0x32);
    sendData(_data, EPD_LUT_SIZE);
    _loadedLut = _lut;
}

/**
 * @brief       Sets the VCOM register value (0x2C)
 *
 * @param       uint8_t _value
 *              VCOM value for the panel batch, supplied by the panel vendor

 */
void EPDDriver::setVCOM(uint8_t _value)
{
    _vcom = _value;
    if (getPanelState())
    {
        sendCommand(0x2C);
        sendData(_vcom);
    }
}

/**
 * @brief       Uses custom LUTs instead of the built-in ones (register 0x32, 30 bytes each)
 *
 * @param       const uint8_t *_fullLut
 *              Full refresh LUT, NULL uses the built-in one
 * @param       const uint8_t *_partialLut
 *              Partial refresh LUT, NULL uses the built-in one
 *
 * @note        Arrays are not copied, they must stay valid.
 */
void EPDDriver::setWaveform(const uint8_t *_fullLut, const uint8_t *_partialLut)
{
    _customLutFull = _fullLut;
    _customLutPartial = _partialLut;
    _loadedLut = LUT_NONE;
}

/**
 * @brief       Writes the whole frame buffer into panel RAM
 */
void EPDDriver::writeRam()
{
    // RAM window covers the whole panel, X is in bytes
    sendCommand(0x44);
    sendData(0x00);
    sendData((E_INK_WIDTH / 8) - 1);

    // Y runs from gate 0 up to the last gate
    sendCommand(0x45);
    sendData(0x00);
    sendData(0x00);
    sendData((E_INK_HEIGHT - 1) & 0xFF);
    sendData((E_INK_HEIGHT - 1) >> 8);

    // Address counter to the start of the window
    sendCommand(0x4E);
    sendData(0x00);
    sendCommand(0x4F);
    sendData(0x00);
    sendData(0x00);

    sendCommand(0x24);
    sendData(DMemoryNew, EPD_FRAMEBUFFER_SIZE);
}

/**
 * @brief       Starts the display update with the LUT register and waits for it to finish
 */
void EPDDriver::refresh()
{
    // Clock and CP on, display from LUT register, CP and clock off
    sendCommand(0x22);
    sendData(0xC7);
    sendCommand(0x20);
    sendCommand(0xFF);
    waitForEpd(BUSY_TIMEOUT_MS);
}

/**
 * @brief       Waits for the panel to release the busy line
 *
 * @param       uint32_t _timeout
 *              Timeout in milliseconds
 *
 * @return      true if the panel is idle, false on timeout
 */
bool EPDDriver::waitForEpd(uint32_t _timeout)
{
    // BUSY is high while the controller is working
    unsigned long _time = millis();
    while (digitalRead(EPAPER_BUSY_PIN) && ((millis() - _time) < _timeout))
        delay(1);

    return !digitalRead(EPAPER_BUSY_PIN);
}

/**
 * @brief       Sends one command byte to the panel
 *
 * @param       uint8_t _command
 *              Command byte
 */
void EPDDriver::sendCommand(uint8_t _command)
{
    spiStart();
    epdSPI.beginTransaction(epdSpiSettings);
    digitalWrite(EPAPER_DC_PIN, LOW);
    digitalWrite(EPAPER_CS_PIN, LOW);
    epdSPI.transfer(_command);
    digitalWrite(EPAPER_CS_PIN, HIGH);
    epdSPI.endTransaction();
    spiEnd();
}

/**
 * @brief       Sends a block of data bytes to the panel
 *
 * @param       const uint8_t *_data
 *              Pointer to the data
 * @param       uint32_t _n
 *              Number of bytes
 */
void EPDDriver::sendData(const uint8_t *_data, uint32_t _n)
{
    spiStart();
    epdSPI.beginTransaction(epdSpiSettings);
    digitalWrite(EPAPER_DC_PIN, HIGH);
    digitalWrite(EPAPER_CS_PIN, LOW);
    epdSPI.writeBytes(_data, _n);
    digitalWrite(EPAPER_CS_PIN, HIGH);
    epdSPI.endTransaction();
    spiEnd();
}

/**
 * @brief       Sends one data byte to the panel
 *
 * @param       uint8_t _data
 *              Data byte
 */
void EPDDriver::sendData(uint8_t _data)
{
    sendData(&_data, 1);
}

#endif
