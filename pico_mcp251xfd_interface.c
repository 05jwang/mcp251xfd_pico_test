#include "pico_mcp251xfd_interface.h"

/**
 * @brief Initializes the SPI interface on the Raspberry Pi Pico.
 * This function will be assigned to the fnSPI_Init pointer [7].
 */
eERRORRESULT pico_spi_init(void* pIntDev, uint8_t chipSelect, const uint32_t sckFreq)
{
    // The driver passes a pointer to the SPI peripheral, but the Pico SDK uses a global instance.
    // We can ignore pIntDev if we only use one SPI port.

    // Initialize SPI port at the requested frequency
    spi_init(SPI_PORT, sckFreq);

    // Set SPI format
    spi_set_format(SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // Set the GPIO function for SPI pins
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    // Initialize the Chip Select pin
    gpio_init(chipSelect);
    gpio_set_dir(chipSelect, GPIO_OUT);
    gpio_put(chipSelect, 1); // Deselect chip

    return ERR_OK;
}

/**
 * @brief Transfers data to and from the MCP251XFD via SPI.
 * This function will be assigned to the fnSPI_Transfer pointer [8].
 */
eERRORRESULT pico_spi_transfer(void* pIntDev, uint8_t chipSelect, uint8_t* txData, uint8_t* rxData, size_t size)
{
    // The driver expects you to handle chip select
    gpio_put(chipSelect, 0); // Select chip

    if (rxData != NULL) {
        // If rxData is provided, perform a read/write operation
        spi_write_read_blocking(SPI_PORT, txData, rxData, size);
    } else {
        // Otherwise, just write the data
        spi_write_blocking(SPI_PORT, txData, size);
    }

    gpio_put(chipSelect, 1); // Deselect chip

    return ERR_OK;
}

/**
 * @brief Gets the current system time in milliseconds.
 * This function is required for operations with timeouts [9].
 */
uint32_t pico_get_ms(void)
{
    return to_ms_since_boot(get_absolute_time());
}
