#ifndef TOUCH_H
#define TOUCH_H

#include "types.h"

// --- UART0 Configuration for Sunrom 1255 Touchscreen ---
#define TOUCH_BAUD_RATE    9600

// --- Touchscreen Bounding Box Calibration (1000 x 1000 Coordinate Space) ---
// Calibrated for 4 ASCII digit coordinate output (0000 to 0999) 
#define ZONE_LED1_X_MIN    37
#define ZONE_LED1_X_MAX    47
#define ZONE_LED1_Y_MIN    49
#define ZONE_LED1_Y_MAX    59

#define ZONE_LED2_X_MIN    48
#define ZONE_LED2_X_MAX    58
#define ZONE_LED2_Y_MIN    140
#define ZONE_LED2_Y_MAX    150

#define ZONE_BUZZ_X_MIN    187
#define ZONE_BUZZ_X_MAX    255
#define ZONE_BUZZ_Y_MIN    69
#define ZONE_BUZZ_Y_MAX    78

#define ZONE_DIS_X_MIN     126
#define ZONE_DIS_X_MAX     131
#define ZONE_DIS_Y_MIN     124
#define ZONE_DIS_Y_MAX     134

// --- Function Prototypes ---
void Init_UART0_Touch(void);
u8   Get_Touch_Coordinates(u16 *x, u16 *y);
u8   Process_Touch_Input(u16 x, u16 y);

#endif // TOUCH_H
