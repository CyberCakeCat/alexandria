// Alexandria AXB-01 breadboard: every ESP32-S3 pin in one place.
// Same numbers as Alexandria_AXB-01_wiring.csv and the schematic PDF.
#pragma once

// 3.5" ILI9488 screen + XPT2046 touch, shared SPI bus
#define PIN_TFT_SCK    12
#define PIN_TFT_MOSI   11
#define PIN_TOUCH_MISO 13   // touch T_DO. The screen's own SDO is not connected
#define PIN_TFT_CS     10
#define PIN_TFT_DC      9
#define PIN_TFT_RST    14
#define PIN_TFT_LED    42   // backlight
#define PIN_TOUCH_CS   21
#define PIN_TOUCH_IRQ  41

// microSD slot on the screen board, its own SPI bus
// (on the AX-01 board these pins become SDMMC 1-bit/4-bit)
#define PIN_SD_SCK      7
#define PIN_SD_MOSI     6
#define PIN_SD_MISO    15
#define PIN_SD_CS       5

// D-pad, each button to GND, internal pull-up
#define PIN_BTN_LEFT   39
#define PIN_BTN_UP      4
#define PIN_BTN_OK     47
#define PIN_BTN_DOWN   16
#define PIN_BTN_RIGHT  40

// Torch: IO8 -> 1 kOhm -> NPN base, 3 white LEDs on the collector
#define PIN_TORCH       8

// Compass GY-271 (QMC5883L), I2C
#define PIN_I2C_SDA     1
#define PIN_I2C_SCL     2

// GPS GY-NEO6MV2 on UART1 (UART0 is busy with USB on the DevKit)
#define PIN_GPS_TX     17   // ESP32 TX -> GPS RX
#define PIN_GPS_RX     18   // GPS TX -> ESP32 RX
#define GPS_BAUD     9600

// Optional LoRa: Heltec WiFi LoRa 32 V3 with Meshtastic, serial module
#define PIN_LORA_TX    38   // ESP32 TX -> Heltec GPIO48
#define PIN_LORA_RX     3   // Heltec GPIO47 -> ESP32 RX (input only here)
#define LORA_BAUD  115200

// Beacon: the RGB LED on the DevKit (IO48 on v1.0 boards; some v1.1 clones use IO38)
#define PIN_BEACON     48
