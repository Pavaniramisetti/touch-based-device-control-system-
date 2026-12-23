#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "lcd.h"

// --- Hardware Pin Definitions (Match your Proteus schematic) ---
#define LCD_RS         12  // P0.12
#define LCD_RW         13  // P0.13
#define LCD_EN         14  // P0.14
#define LCD_DATA_SHIFT 20  // D4-D7 mapped to P0.20 - P0.23

static void delay_lcd(u32 count) {
    volatile u32 i;
    for (i = 0; i < count; i++);
}

// Latch a 4-bit nibble onto P0.20 - P0.23
static void Write_Nibble_LCD(u8 nibble) {
    // 1. Clear P0.20 - P0.23 first
    IOCLR0 = (0x0F << LCD_DATA_SHIFT);
    
    // 2. Write the 4-bit nibble to P0.20 - P0.23
    IOSET0 = ((nibble & 0x0F) << LCD_DATA_SHIFT);
    
    // 3. Pulse EN HIGH then LOW with settling delays
    IOSET0 = (1 << LCD_EN);
    delay_lcd(2000);
    IOCLR0 = (1 << LCD_EN);
    delay_lcd(2000);
}

void CmdLCD(u8 cmd) {
    IOCLR0 = (1 << LCD_RS) | (1 << LCD_RW); // RS=0 (Command), RW=0 (Write)
    
    Write_Nibble_LCD(cmd >> 4);   // Upper nibble
    Write_Nibble_LCD(cmd & 0x0F); // Lower nibble
    
    delay_lcd(6000);
}

void CharLCD(u8 data) {
    IOSET0 = (1 << LCD_RS); // RS=1 (Data)
    IOCLR0 = (1 << LCD_RW); // RW=0 (Write)
    
    Write_Nibble_LCD(data >> 4);   // Upper nibble
    Write_Nibble_LCD(data & 0x0F); // Lower nibble
    
    delay_lcd(6000);
}

void InitLCD(void) {
    // 1. Configure control & data pins as outputs
    IODIR0 |= (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN) | (0x0F << LCD_DATA_SHIFT);
    
    // 2. CRITICAL: Force all LCD pins LOW to start in a known state
    IOCLR0 = (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_EN) | (0x0F << LCD_DATA_SHIFT);
    
    delay_lcd(50000); // Wait >40ms after VCC reaches 2.7V
    
    // 3. HD44780 4-bit software reset sequence
    CmdLCD(0x33);
    delay_lcd(10000);
    CmdLCD(0x32);
    delay_lcd(10000);
    
    // 4. Initialization commands
    CmdLCD(0x28); // 4-bit interface, 2 lines, 5x7 font
    CmdLCD(0x08); // Display OFF, Cursor OFF
    CmdLCD(0x01); // Clear Display (requires extra delay to finish)
    delay_lcd(30000);
    CmdLCD(0x06); // Entry Mode Set: Auto-increment cursor to the right
    CmdLCD(0x0C); // Display ON, Cursor OFF
}

void StrLCD(const char *str) {
    while (*str) {
        CharLCD(*str++);
    }
}