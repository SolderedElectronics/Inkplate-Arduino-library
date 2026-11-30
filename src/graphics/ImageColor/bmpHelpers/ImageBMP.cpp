/**
 **************************************************
 * @file        ImageBMP.cpp
 * @brief       Basic functionalities to work with BMP images
 *
 *              https://github.com/SolderedElectronics/Inkplate-Arduino-library
 *              For more info about the product, please check: https://docs.soldered.com/inkplate/
 *
 *              This code is released under the GNU Lesser General Public License v3.0:
 *              https://www.gnu.org/licenses/lgpl-3.0.en.html Please review the LICENSE file
 *              included with this example. If you have any questions about licensing, please
 *              contact assistance@soldered.com Distributed as-is; no warranty is given.
 *
 * @authors     Soldered.com
 ***************************************************/
#pragma once
#if defined(ARDUINO_INKPLATE13SPECTRA) || defined(ARDUINO_INKPLATE7SPECTRA) || defined(ARDUINO_INKPLATECOLOR) ||       \
    defined(ARDUINO_INKPLATE2)
#include "Inkplate.h"
#include "../ImageColor.h"

/**
 * @brief       legalBmp function checks file header for BMP image signature
 *
 * @param       bitmspHeader bmpHeader
 *              Bitmap image header wirh signature and BMP data
 *
 * @return      1 if legal BMP, 0 if not (wrong or damaged file)
 */
bool ImageColor::legalBmp(bitmapHeader *bmpHeader)
{
    return bmpHeader->signature == 0x4D42;

    // removed
    // && bmpHeader->compression == 0 && (bmpHeader->color == 1 ||
    // bmpHeader->color == 4 || bmpHeader->color == 8 || bmpHeader->color == 16 ||
    // bmpHeader->color == 24 || bmpHeader->color == 32) because some converters
    // don't set image depth
}

/**
 * @brief       readBmpHeaderSd function saves BMP file header when file is on
 * sd card
 *
 * @param       SdFile *_f
 *              pointer to file on sd card
 * @param       bitmspHeader *_h
 *              Bitmap image header to save data to
 */
void ImageColor::readBmpHeaderSd(SdFile *_f, bitmapHeader *_h)
{
    uint8_t header[55];

    _f->rewind();
    _f->read(header, 55);

    uint32_t dibSize = READ32(header + 14);
    uint16_t color = READ16(header + 28);
    uint32_t totalColors = READ32(header + 46);

    if (color <= 8)
    {
        if (!totalColors || totalColors > 256)
            totalColors = (1UL << color);

        // Palette starts right after the DIB header, its size depends on the header version
        uint32_t len = 14 + dibSize + totalColors * 4;
        uint8_t *buff = (uint8_t *)ps_malloc(len);
        if (!buff)
        {
            _h->signature = 0;
            return;
        }

        _f->rewind();
        _f->read(buff, len);

        readBmpHeader(buff, _h);
        free(buff);
    }
    else
    {
        readBmpHeader(header, _h);
    }
}

/**
 * @brief       readBmpHeader function saves BMP file header
 *
 * @param       uint8_t *buf
 *              pointer to file on sd card
 * @param       bitmspHeader *_h
 *              Bitmap image header to save data to
 */
void ImageColor::readBmpHeader(uint8_t *buf, bitmapHeader *_h)
{
    _h->signature = READ16(buf + 0);
    _h->fileSize = READ32(buf + 2);
    _h->startRAW = READ32(buf + 10);
    _h->dibHeaderSize = READ32(buf + 14);
    _h->width = READ32(buf + 18);
    _h->height = READ32(buf + 22);
    _h->color = READ16(buf + 28);
    _h->compression = READ32(buf + 30);

    uint32_t totalColors = READ32(buf + 46);

    if (_h->color <= 8)
    {
        if (!totalColors || totalColors > 256)
            totalColors = (1UL << _h->color);

        // BGRA entries right after the DIB header (40 bytes for BITMAPINFOHEADER, 124 for V5)
        const uint8_t *pal = buf + 14 + _h->dibHeaderSize;
        memset(palette, 0, 128 * sizeof(uint8_t));

        for (uint32_t i = 0; i < totalColors; ++i)
        {
            uint8_t b = pal[i * 4];
            uint8_t g = pal[i * 4 + 1];
            uint8_t r = pal[i * 4 + 2];

            // Nearest display colour, two 4 bit indexes per byte
            palette[i >> 1] |= findClosestPalette(r, g, b) << (i & 1 ? 0 : 4);
            ditherPalette[i] = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
        }
    }
};

/**
 * @brief       drawBitmapFromSd function draws bitmap image from sd file
 *
 * @param       char *fileName
 *              pointer to BMP file
 * @param       int x
 *              x position for top left image corner
 * @param       int y
 *              y position for top left image corner
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBitmapFromSd(const char *fileName, int x, int y, bool dither, bool invert)
{
    SdFile dat;
    if (dat.open(fileName, O_RDONLY))
        return drawBitmapFromSd(&dat, x, y, dither, invert);
    else
        return 0;
}

/**
 * @brief       drawBitmapFromSd function draws bitmap image from sd file
 *
 * @param       SdFile *p
 *              pointer to BMP file on sd card
 * @param       int x
 *              x position for top left image corner
 * @param       int y
 *              y position for top left image corner
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBitmapFromSd(SdFile *p, int x, int y, bool dither, bool invert)
{
    bitmapHeader bmpHeader;

    readBmpHeaderSd(p, &bmpHeader);

    if (!legalBmp(&bmpHeader))
        return 0;

    int16_t w = bmpHeader.width;
    int8_t c = bmpHeader.color;
    bool topDown = (int32_t)bmpHeader.height < 0;
    int16_t h = abs((int32_t)bmpHeader.height);

    p->seekSet(bmpHeader.startRAW);
    if (dither)
        memset(ditherBuffer, 0, ditherBufferSizeBytes);
    for (int i = 0; i < h; ++i)
    {
        int16_t n = ROWSIZE(w, c);
        p->read(pixelBuffer, n);
        displayBmpLine(x, y + (topDown ? i : h - 1 - i), i, &bmpHeader, dither, invert);
    }
    return 1;
}

/**
 * @brief       drawBitmapFromWeb function draws bitmap image from web
 *
 * @param       char *url
 *              pointer to BMP file on web
 * @param       int x
 *              x position for top left image corner
 * @param       int y
 *              y position for top left image corner
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBitmapFromWeb(const char *url, int x, int y, bool dither, bool invert)
{
    bool ret = 0;
    int32_t defaultLen = E_INK_WIDTH * E_INK_HEIGHT * 4 + 150;
    uint8_t *buf = 0;

    if (strncmp(url, "http://", 7) == 0)
    {
        buf = _inkplate->downloadFile(url, &defaultLen);
    }
    else if (strncmp(url, "https://", 8) == 0)
    {
        buf = _inkplate->downloadFileHTTPS(url, &defaultLen);
    }

    // Image sometimes doesn't download, so
    // check if buffer is empty to avoid trying to draw an empty image
    if (!buf)
        return 0;

    ret = drawBitmapFromBuffer(buf, x, y, dither, invert);
    free(buf);

    return ret;
}

/**
 * @brief       drawBitmapFromWeb function draws bitmap image from web
 *
 * @param       WifiClient *s
 *              pointer to BMP file on web
 * @param       int x
 *              x position for top left image corner
 * @param       int y
 *              y position for top left image corner
 * @param       int32_t len
 *              image length
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBitmapFromWeb(WiFiClient *s, int x, int y, int32_t len, bool dither, bool invert)
{
    bool ret = 0;
    uint8_t *buf = _inkplate->downloadFile(s, len);

    // Image sometimes doesn't download, so
    // check if buffer is empty to avoid trying to draw an empty image
    if (!buf)
        return 0;

    ret = drawBitmapFromBuffer(buf, x, y, dither, invert);
    free(buf);

    return ret;
}

/**
 * @brief       drawBitmapFromBuffer function draws bitmap image from buffer
 *
 * @param       uint8_t *buf
 *              pointer to BMP file buffer
 * @param       int x
 *              x position for top left image corner
 * @param       int y
 *              y position for top left image corner
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBitmapFromBuffer(uint8_t *buf, int x, int y, bool dither, bool invert)
{

    bitmapHeader bmpHeader;

    readBmpHeader(buf, &bmpHeader);

    if (!legalBmp(&bmpHeader))
        return 0;

    if (dither)
        memset(ditherBuffer, 0, ditherBufferSizeBytes);

    bool topDown = (int32_t)bmpHeader.height < 0;
    int16_t h = abs((int32_t)bmpHeader.height);

    uint8_t *bufferPtr = buf + bmpHeader.startRAW;
    for (int i = 0; i < h; ++i)
    {
        memcpy(pixelBuffer, bufferPtr, ROWSIZE(bmpHeader.width, bmpHeader.color));
        displayBmpLine(x, y + (topDown ? i : h - 1 - i), i, &bmpHeader, dither, invert);
        bufferPtr += ROWSIZE(bmpHeader.width, bmpHeader.color);
    }
    return 1;
}

/**
 * @brief       displayBmpLine function writes one line of horizontal pixels
 *
 * @param       int16_t x
 *              x position of the line start
 * @param       int16_t y
 *              screen row of this line
 * @param       int16_t ditherRow
 *              row index in read order, keeps the dither buffer rows sequential
 * @param       bitmapHeader *bmpHeader
 *              bitmap header with image data
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 */
void ImageColor::displayBmpLine(int16_t x, int16_t y, int16_t ditherRow, bitmapHeader *bmpHeader, bool dither,
                                bool invert)
{
    int16_t w = bmpHeader->width;
    int8_t c = bmpHeader->color;

    for (int j = 0; j < w; ++j)
    {
        int16_t idx = -1; // palette index for 1, 4 and 8 bit images
        uint32_t rgb = 0;

        switch (c)
        {
        case 1:
            idx = (pixelBuffer[j >> 3] >> (7 - (j & 7))) & 1;
            break;

        case 4:
            idx = (j & 1) ? (pixelBuffer[j >> 1] & 0x0F) : (pixelBuffer[j >> 1] >> 4);
            break;

        case 8:
            idx = pixelBuffer[j];
            break;

        case 16: {
            uint16_t px = ((uint16_t)pixelBuffer[(j << 1) | 1] << 8) | pixelBuffer[(j << 1)];

            // RGB555 to RGB888 by replicating the high bits, so saturated colours reach 255.
            uint8_t r = (uint8_t)(((px & 0x7C00) >> 7) | ((px & 0x7000) >> 12));
            uint8_t g = (uint8_t)(((px & 0x03E0) >> 2) | ((px & 0x0380) >> 7));
            uint8_t b = (uint8_t)(((px & 0x001F) << 3) | ((px & 0x001C) >> 2));
            rgb = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
            break;
        }

        case 24:
            rgb = ((uint32_t)pixelBuffer[j * 3 + 2] << 16) | ((uint32_t)pixelBuffer[j * 3 + 1] << 8) |
                  pixelBuffer[j * 3];
            break;

        case 32:
            rgb = ((uint32_t)pixelBuffer[j * 4 + 2] << 16) | ((uint32_t)pixelBuffer[j * 4 + 1] << 8) |
                  pixelBuffer[j * 4];
            break;

        default:
            return;
        }

        uint8_t val;
        if (idx >= 0 && !dither && !invert)
        {
            // Precomputed nearest display colour
            val = (palette[idx >> 1] >> (idx & 1 ? 0 : 4)) & 0x0F;
        }
        else
        {
            if (idx >= 0)
                rgb = ditherPalette[idx];

            // Invert the source colour, then match it like any other colour
            if (invert)
                rgb ^= 0xFFFFFF;

            if (dither)
                val = ditherGetPixelBmp(rgb, j, ditherRow, w, 0);
            else
                val = findClosestPalette(RED8(rgb), GREEN8(rgb), BLUE8(rgb));
        }

        _inkplate->drawPixel(x + j, y, val);
    }
}

/**
 * @brief       drawBmpFromWebAtPosition function draws bitmap image from web at
 * screen position
 *
 * @param       char *url
 *              pointer to BMP file on web
 * @param       Position &position
 *              Image position (center, topLeft, bottomLeft, topRight,
 * bottomRight, _npos)
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBmpFromWebAtPosition(const char *url, const Position &position, const bool dither,
                                          const bool invert)
{
    bool ret = 0;
    int32_t defaultLen = E_INK_WIDTH * E_INK_HEIGHT * 4 + 150;
    uint8_t *buf = _inkplate->downloadFileHTTPS(url, &defaultLen);

    // Image sometimes doesn't download, so
    // check if buffer is empty to avoid trying to draw an empty image
    if (!buf)
        return 0;

    bitmapHeader bmpHeader;
    readBmpHeader(buf, &bmpHeader);

    uint16_t posX, posY;
    getPointsForPosition(position, bmpHeader.width, abs((int32_t)bmpHeader.height), _inkplate->width(),
                         _inkplate->height(), &posX, &posY);
    ret = drawBitmapFromBuffer(buf, posX, posY, dither, invert);
    free(buf);

    return ret;
}

/**
 * @brief       drawBmpFromSdAtPosition function draws bitmap image from sd card
 * at screen position
 *
 * @param       char *fileName
 *              pointer to BMP file on web
 * @param       Position &position
 *              Image position (center, topLeft, bottomLeft, topRight,
 * bottomRight, _npos)
 * @param       bool dither
 *              1 if using dither, 0 if not
 * @param       bool invert
 *              1 if using invert, 0 if not
 *
 * @return      1 if drawn successfully, 0 if not
 */
bool ImageColor::drawBmpFromSdAtPosition(const char *fileName, const Position &position, const bool dither,
                                         const bool invert)
{
    SdFile dat;
    if (!dat.open(fileName, O_RDONLY))
        return 0;
    bitmapHeader bmpHeader;

    readBmpHeaderSd(&dat, &bmpHeader);

    if (!legalBmp(&bmpHeader))
        return 0;

    int16_t w = bmpHeader.width;
    int8_t c = bmpHeader.color;
    bool topDown = (int32_t)bmpHeader.height < 0;
    int16_t h = abs((int32_t)bmpHeader.height);

    dat.seekSet(bmpHeader.startRAW);
    if (dither)
        memset(ditherBuffer, 0, ditherBufferSizeBytes);

    // Use the rotated screen size, Spectra boards default to rotation 1
    uint16_t posX, posY;
    getPointsForPosition(position, w, h, _inkplate->width(), _inkplate->height(), &posX, &posY);

    for (int i = 0; i < h; ++i)
    {
        int16_t n = ROWSIZE(w, c);
        dat.read(pixelBuffer, n);
        displayBmpLine(posX, posY + (topDown ? i : h - 1 - i), i, &bmpHeader, dither, invert);
    }

    return 1;
}
#endif