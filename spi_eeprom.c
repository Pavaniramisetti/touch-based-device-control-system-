#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "spi_eeprom.h"

// --- SPI EEPROM Pin & Command Definitions ---
#define EEPROM_CS   7          // Chip Select connected to P0.7
#define CMD_WREN    0x06       // Write Enable Command
#define CMD_WRITE   0x02       // Write Byte Command
#define CMD_READ    0x03       // Read Byte Command
#define CMD_RDSR    0x05       // Read Status Register Command

// Helper: Assert/Deassert Chip Select
#define CS_LOW()    SCLRBIT(IOCLR0, EEPROM_CS)
#define CS_HIGH()   SSETBIT(IOSET0, EEPROM_CS)

// Send/Receive a single byte over SPI0
static u8 SPI_Transfer(u8 data)
{
    S0SPDR = data;
    while (!(S0SPSR & (1 << 7))); // Wait for SPI Transfer Complete flag (SPIF)
    return S0SPDR;
}

// Wait until EEPROM Write-In-Progress (WIP) bit clears
static void EEPROM_Wait_Busy(void)
{
    u8 status;
    CS_LOW();
    SPI_Transfer(CMD_RDSR);
    do {
        status = SPI_Transfer(0xFF);
    } while (status & 0x01);      // WIP bit is bit 0
    CS_HIGH();
}

void Init_SPI(void)
{
    // 1. Configure P0.4 (SCK0), P0.5 (MISO0), P0.6 (MOSI0) as SPI pins
    //    Configure P0.7 as GPIO output for EEPROM Chip Select
    PINSEL0 = (PINSEL0 & ~(0x0000FF00)) | 0x00001500;
    
    SETBIT(IODIR0, EEPROM_CS);
    CS_HIGH();                    // Deselect EEPROM initially
    
    // 2. Configure SPI0: Master mode, 8-bit data, Mode 0 (CPOL=0, CPHA=0)
    S0SPCR = (1 << 5);            // MSTR = 1
    S0SPCCR = 8;                  // SPI Clock Divider (must be even >= 8)
}

u8 Read_Byte_EEPROM(u16 addr)
{
    u8 data;
    
    CS_LOW();
    SPI_Transfer(CMD_READ);               // Send Read Command
    SPI_Transfer((u8)(addr >> 8));        // Send Upper Address Byte
    SPI_Transfer((u8)(addr & 0xFF));      // Send Lower Address Byte
    data = SPI_Transfer(0xFF);            // Receive Data Byte
    CS_HIGH();
    
    return data;
}

void Write_Byte_EEPROM(u16 addr, u8 data)
{
    // 1. Send Write Enable (WREN) command
    CS_LOW();
    SPI_Transfer(CMD_WREN);
    CS_HIGH();
    
    // 2. Send Write Command, Address, and Data
    CS_LOW();
    SPI_Transfer(CMD_WRITE);              // Send Write Command
    SPI_Transfer((u8)(addr >> 8));        // Send Upper Address Byte
    SPI_Transfer((u8)(addr & 0xFF));      // Send Lower Address Byte
    SPI_Transfer(data);                   // Send Data Byte
    CS_HIGH();
    
    // 3. Wait for internal EEPROM write cycle to complete
    EEPROM_Wait_Busy();
}
