#ifndef LCD_H
#define LCD_H

#include "types.h"

void InitLCD(void);
void CmdLCD(u8 cmd);
void CharLCD(u8 data);
void StrLCD(const char *str);
void U32LCD(u32 num);

#endif // LCD_H
