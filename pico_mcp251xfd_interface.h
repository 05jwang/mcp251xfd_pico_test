#ifndef PICO_MCP251XFD_INTERFACE_H
#define PICO_MCP251XFD_INTERFACE_H

#include "MCP251XFD.h" // Assumes the driver's main header is available
#include "hardware/spi.h"
#include "hardware/timer.h"
#include "pico/stdlib.h"

// Function prototypes for our Pico-specific implementations
eERRORRESULT pico_spi_init(void* pIntDev, uint8_t chipSelect, const uint32_t sckFreq);
eERRORRESULT pico_spi_transfer(void* pIntDev, uint8_t chipSelect, uint8_t* txData, uint8_t* rxData, size_t size);
uint32_t pico_get_ms(void);

// --- Define your Pico's SPI and GPIO pins ---
// This is not from the sources and must match your hardware wiring.
#define SPI_CLK_SPEED 1000000
#define SPI_PORT spi0
#define PIN_MISO 4
#define PIN_CS 5
#define PIN_SCK 2
#define PIN_MOSI 3

#endif /* PICO_MCP251XFD_INTERFACE_H */