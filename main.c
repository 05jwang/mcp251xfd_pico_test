#include "MCP251XFD.h" // The main driver library header
#include "pico/stdlib.h"
#include "pico_mcp251xfd_interface.h" // Our Pico-specific functions

#include <stdio.h>

// Define a handle for our CAN device for easier access [11].
extern MCP251XFD MCP251XFD_Dev;
#define CAN_DEV &MCP251XFD_Dev

// --- 1. Device Configuration ---
// This structure tells the driver HOW to communicate with the device [5, 10].
MCP251XFD MCP251XFD_Dev = {
    .UserDriverData = NULL, // Optional user data pointer, not used by driver [19, 20]

    // --- Driver behavior configuration ---
    // For this test, we use normal communication without CRC [10, 21].
    .DriverConfig = MCP251XFD_DRIVER_NORMAL_USE,

    // --- IO configuration ---
    .SPI_ChipSelect = PIN_CS, // Use the CS pin defined in the interface file
    .InterfaceDevice = SPI_PORT, // Pico SDK uses a global instance, this is for reference

    // --- Interface function pointers ---
    // Point to our Pico-specific hardware functions [5, 22].
    .fnSPI_Init = pico_spi_init,
    .fnSPI_Transfer = pico_spi_transfer,
    .fnGetCurrentms = pico_get_ms,
    .fnComputeCRC16 = NULL, // Not needed for MCP251XFD_DRIVER_NORMAL_USE [9, 22]

    // --- Clock configuration ---
    // Set the desired SPI clock speed in Hz. Max is SYSCLK/2 [22, 23].
    .SPIClockSpeed = 10000000, // 10 MHz
};

// --- 2. Controller and CAN Configuration ---
// This structure configures the MCP251XFD's internal clocks and CAN controller settings [11].
// It is used only during initialization [11].
MCP251XFD_Config MCP251XFD_Dev_Config = {
    // --- Controller clocks ---
    // IMPORTANT: You must set this to match your hardware's crystal or oscillator [24].
    // Assuming a 40MHz external oscillator is connected to OSC1 [24].
    .XtalFreq = 0,
    .OscFreq = 40000000,
    .SysclkConfig = MCP251XFD_SYSCLK_IS_CLKIN, // Use CLKIN directly as SYSCLK [25]

    // --- CAN configuration ---
    // These are not critical for a register read test, but must be defined.
    .NominalBitrate = 1000000, // 1 Mbps [26]
    .DataBitrate = 0, // Set to 0 for CAN 2.0 only mode [26]

    // Minimal CAN control flags
    .ControlFlags = MCP251XFD_CAN_RESTRICTED_RETRANS_ATTEMPTS | MCP251XFD_CANFD_BITRATE_SWITCHING_DISABLE,

    // --- Pin Modes ---
    // Configure GPIO/INT pins. For this test, we'll set them as standard GPIOs [29].
    .GPIO0PinMode = MCP251XFD_PIN_AS_GPIO0_OUT,
    .GPIO1PinMode = MCP251XFD_PIN_AS_GPIO1_IN,
    .INTsOutMode = MCP251XFD_PINS_PUSHPULL_OUT,

    // --- Interrupts ---
    // Disable all system-level interrupts for this simple test [33].
    .SysInterruptFlags = MCP251XFD_INT_NO_EVENT,
};

int main()
{
    // Initialize USB serial for printing output
    stdio_init_all();
    sleep_ms(2000); // Wait for serial connection
    printf("MCP251XFD Register Read Test\n");

    // --- 3. Initialize the MCP251XFD device ---
    // This function must be called after power-on [12, 13].
    // A 3ms delay is recommended for the clock to stabilize before this call [35].
    sleep_ms(10);
    eERRORRESULT err = Init_MCP251XFD(CAN_DEV, &MCP251XFD_Dev_Config);

    if (err != ERR_OK) {
        printf("Initialization failed with error code: %d\n", err);
        while (1)
            ; // Halt on error
    }
    printf("Device initialized successfully!\n");

    // The device is now in Configuration Mode [36].

    // --- 4. Read from Registers ---

    // Test 1: Get the Device ID. This is a great first test.
    eMCP251XFD_Devices deviceType;
    uint8_t deviceId, deviceRev;
    err = MCP251XFD_GetDeviceID(CAN_DEV, &deviceType, &deviceId, &deviceRev);

    if (err == ERR_OK) {
        printf("Device ID read successfully:\n");
        printf("  - Type: %s\n", (deviceType == MCP2517FD) ? "MCP2517FD" : "MCP2518FD");
        printf("  - ID: 0x%02X, Revision: 0x%02X\n", deviceId, deviceRev);
    } else {
        printf("Failed to read Device ID. Error: %d\n", err);
    }

    // Test 2: Read a specific register using a low-level function.
    // Let's read the Oscillator Control Register (address 0xE00) to confirm our clock settings.
    uint8_t osc_reg_value;
    err = MCP251XFD_ReadSFR8(CAN_DEV, 0xE00, &osc_reg_value);

    printf("Test complete.\n");
    while (1) {
        if (err == ERR_OK) {
            printf("Read OSC Register (0xE00) successfully.\n");
            printf("  - Value: 0x%02X\n", osc_reg_value);

        } else {
            printf("Failed to read OSC Register. Error: %d\n", err);
        }
        sleep_ms(1000);
    }
}