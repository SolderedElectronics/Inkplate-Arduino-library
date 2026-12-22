#ifndef __INKPLATE3_PINS_H__
#define __INKPLATE3_PINS_H__
// Header guard for the Arduino include
#ifdef ARDUINO_ESP32S3_DEV

// ePaper panel (HINK-E029A01) pins, from Inkplate 3 schematic v1.0
#define EPAPER_RST_PIN   4
#define EPAPER_BS1_PIN   5
#define EPAPER_BUSY_PIN  6
#define EPAPER_DC_PIN    14
#define EPAPER_CS_PIN    42
#define EPAPER_CLK       38
#define EPAPER_DIN       40
#define EPAPER_POWER_PIN 21 // SW_C, enables the panel LDO (U6)

// User button, active low
#define INKPLATE_USER_BUTTON 2

// Qwiic / panel temperature sensor I2C bus
#define INKPLATE_I2C_SDA 8
#define INKPLATE_I2C_SCL 9

// Panel native resolution (portrait)
#define E_INK_WIDTH  128
#define E_INK_HEIGHT 296

// Landscape image rows are longer than the native panel width
#define IMAGE_ROW_MAX E_INK_HEIGHT

#define BUSY_TIMEOUT_MS 5000

#ifndef _swap_int16_t
#define _swap_int16_t(a, b)                                                                                            \
    {                                                                                                                  \
        int16_t t = a;                                                                                                 \
        a = b;                                                                                                         \
        b = t;                                                                                                         \
    }
#endif

#endif
#endif
