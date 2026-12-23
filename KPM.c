#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "KPM_defines.h"
#include "KPM.h"
#include "lcd.h"

#define PASS_LEN 4

// Lookup table mapping matrix intersections to ASCII characters
u8 KpmLUT[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

void InitKPM(void)
{
    // Configure row pins (P1.16 to P1.19) as outputs
    WRITENIBBLE(IODIR1, ROW0, 15);
}

u8 ColScan(void)
{
    // Check if any column pin (P1.20 to P1.23) is pulled low
    if (READNIBBLE(IOPIN1, COL0) < 15)
        return 0; // Key pressed
    else 
        return 1; // No key pressed
}

u8 RowCheck(void)
{
    u8 rno;
    for (rno = 0; rno <= 3; rno++)
    {
        WRITENIBBLE(IOPIN1, ROW0, ~(1 << rno));
        if (ColScan() == 0)
        {
            break;
        }
    }
    WRITENIBBLE(IOPIN1, ROW0, 0x0); // Ground all rows again
    return rno;
}

u8 ColCheck(void)
{
    u8 cno;
    for (cno = 0; cno <= 3; cno++)
    {
        if (STATUSBIT(IOPIN1, (COL0 + cno)) == 0)
        {
            break;
        }
    }
    return cno;
}

u8 KeyScan(void)
{
    u8 keyv, rno, cno;
    
    // Wait for key press
    while (ColScan());
    // Identify pressed row and column
    rno = RowCheck();
    cno = ColCheck();
    
    // Retrieve ASCII character from lookup table
    keyv = KpmLUT[rno][cno];
    
    // Wait for key release
    while (!ColScan());
    
    return keyv;
}

// Helper function to collect a 4-character password and display '*' on LCD
void Input_Keypad_Password(u8 *inputBuf)
{
    u8 count = 0;
    while (count < PASS_LEN)
    {
        u8 key = KeyScan();
        if (key != 0)
        {
            inputBuf[count++] = key;
            CharLCD((u8)key); // Mask password on display
        }
    }
    inputBuf[PASS_LEN] = '\0'; // Null-terminate string for strcmp and EEPROM
}
