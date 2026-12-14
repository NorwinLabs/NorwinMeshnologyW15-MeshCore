#ifndef Pins_Arduino_h
#define Pins_Arduino_h

// Meshnology W15 ESP32-S3 LR2021 Dev Kit
// ESP32-S3R8 (8 MB OPI PSRAM, 8 MB QIO flash) + AM36 (LR2021) module + SSD1315 OLED

#include <stdint.h>

static const uint8_t LED_BUILTIN = -1;  // on-board LED is a NeoPixel on GPIO48
#define BUILTIN_LED  LED_BUILTIN // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN

static const uint8_t TX = 43;
static const uint8_t RX = 44;

// OLED I2C bus
static const uint8_t SDA = 5;
static const uint8_t SCL = 4;

// LR2021 SPI bus
static const uint8_t SS    = 39;
static const uint8_t MOSI  = 41;
static const uint8_t MISO  = 42;
static const uint8_t SCK   = 40;

static const uint8_t A0 = 1;
static const uint8_t A1 = 2;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 5;
static const uint8_t A5 = 6;
static const uint8_t A6 = 7;
static const uint8_t A7 = 8;
static const uint8_t A8 = 9;
static const uint8_t A9 = 10;
static const uint8_t A10 = 11;
static const uint8_t A11 = 12;
static const uint8_t A12 = 13;
static const uint8_t A13 = 14;
static const uint8_t A14 = 15;
static const uint8_t A15 = 16;
static const uint8_t A16 = 17;
static const uint8_t A17 = 18;
static const uint8_t A18 = 19;
static const uint8_t A19 = 20;

static const uint8_t T1 = 1;
static const uint8_t T2 = 2;
static const uint8_t T3 = 3;
static const uint8_t T4 = 4;
static const uint8_t T5 = 5;
static const uint8_t T6 = 6;
static const uint8_t T7 = 7;
static const uint8_t T8 = 8;
static const uint8_t T9 = 9;
static const uint8_t T10 = 10;
static const uint8_t T11 = 11;
static const uint8_t T12 = 12;
static const uint8_t T13 = 13;
static const uint8_t T14 = 14;

static const uint8_t Vext = 45;
static const uint8_t LED  = -1;
static const uint8_t SCL_OLED = 4;
static const uint8_t SDA_OLED = 5;

static const uint8_t RST_LoRa  = 38;
static const uint8_t BUSY_LoRa = 17;
static const uint8_t DIO0      = 21;  // LR2021 DIO7 (IRQ)

#endif /* Pins_Arduino_h */
