#ifndef DEVICES_H
#define DEVICES_H

#include <lpc21xx.h>
#include "defines.h"

// --- GPIO Pin Configuration  ---
#define DEV1_LED    10  // Device-1 connected to P0.10 
#define DEV2_LED    11  // Device-2 connected to P0.11 
#define BUZZER_PIN  15  // Buzzer connected to P0.15 

// --- Actuator Initialization ---
static __inline void Init_Devices(void)
{
    // Configure Device-1, Device-2, and Buzzer pins as output
    SETBIT(IODIR0, DEV1_LED);
    SETBIT(IODIR0, DEV2_LED);
    SETBIT(IODIR0, BUZZER_PIN);
    
    // Turn OFF all devices initially (Assuming Active-High; adjust if Active-Low)
    SSETBIT(IOCLR0, DEV1_LED);
    SSETBIT(IOCLR0, DEV2_LED);
    SSETBIT(IOCLR0, BUZZER_PIN);
}

// --- Device-1 (LED1) Control Macros ---
#define DEV1_ON()     SSETBIT(IOSET0, DEV1_LED)
#define DEV1_OFF()    SSETBIT(IOCLR0, DEV1_LED)
#define DEV1_TOGGLE() (STATUSBIT(IOPIN0, DEV1_LED) ? DEV1_OFF() : DEV1_ON())

// --- Device-2 (LED2) Control Macros ---
#define DEV2_ON()     SSETBIT(IOSET0, DEV2_LED)
#define DEV2_OFF()    SSETBIT(IOCLR0, DEV2_LED)
#define DEV2_TOGGLE() (STATUSBIT(IOPIN0, DEV2_LED) ? DEV2_OFF() : DEV2_ON())

// --- Emergency Buzzer Control Macros ---
#define BUZZER_ON()   SSETBIT(IOSET0, BUZZER_PIN)
#define BUZZER_OFF()  SSETBIT(IOCLR0, BUZZER_PIN)

#endif // DEVICES_H
