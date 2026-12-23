#ifndef SPI_EEPROM_H
#define SPI_EEPROM_H

#include "types.h"

// --- SPI EEPROM (AT25LC512) Function Prototypes ---
void Init_SPI(void);
u8   Read_Byte_EEPROM(u16 addr);
void Write_Byte_EEPROM(u16 addr, u8 data);

#endif // SPI_EEPROM_H
