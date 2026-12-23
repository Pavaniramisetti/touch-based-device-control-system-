#ifndef KPM_H
#define KPM_H

#include "types.h"

void InitKPM(void);
u8   ColScan(void);
u8   RowCheck(void);
u8   ColCheck(void);
u8   KeyScan(void);
void Input_Keypad_Password(u8 *inputBuf);

#endif // KPM_H
