#include <lpc21xx.h>
#include "touch.h"
#include "devices.h"
#include "lcd.h"

// Sunrom 1255 outputs exactly 22 bytes: \nX:0000 Y:0000 Z:0000\r 
#define TOUCH_RX_BUF_SIZE  22

static volatile u8  rx_buf[TOUCH_RX_BUF_SIZE];
static volatile u8  rx_index = 0;
static volatile u8  touch_ready = 0;
static volatile u16 touch_x = 0;
static volatile u16 touch_y = 0;

// Helper: Convert 4 ASCII digits to a 16-bit unsigned integer 
static u16 ASCII_to_u16_4Digits(const volatile u8 *str)
{
    u16 val = 0;
    u8 i;
    for (i = 0; i < 4; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            val = (val * 10) + (str[i] - '0');
        }
    }
    return val;
}

// --- UART0 Receive Interrupt Service Routine (Sunrom 1255 Protocol) ---
// --- Robust UART0 Receive ISR for Text/Touch Packets ---
void __irq UART0_ISR(void)
{
    while (U0LSR & 0x01)
    {
        u8 ch = U0RBR; // Read incoming byte from RX FIFO
        
        // 1. Start packet whenever the letter 'X' arrives
        if (ch == 'X')
        {
            rx_index = 0;
            rx_buf[rx_index++] = ch; // rx_buf[0] becomes 'X'
        }
        else if (rx_index > 0 && rx_index < TOUCH_RX_BUF_SIZE)
        {
            rx_buf[rx_index++] = ch;
            
            // 2. Check for end of packet (Carriage Return 0x0D or Newline 0x0A)
            if (ch == 0x0D || ch == 0x0A)
            {
                // Verify structure: 'X' is at index 0, 'Y' should be at index 7
                if (rx_buf[0] == 'X' && rx_buf[7] == 'Y')
                {
                    // Extract 4-digit numbers after 'X:' (index 2) and 'Y:' (index 9)
                    touch_x = ASCII_to_u16_4Digits(&rx_buf[2]);
                    touch_y = ASCII_to_u16_4Digits(&rx_buf[9]);
                    touch_ready = 1; // Signal main loop that touch is ready!
                }
                rx_index = 0; // Reset for next packet
            }
        }
    }
    VICVectAddr = 0; // Acknowledge VIC
}

void Init_UART0_Touch(void)
{
	//VPBDIV = 0x01; // PCLK = CCLK = 12 MHz
    // 1. Configure P0.0 as TXD0 and P0.1 as RXD0
    PINSEL0 = (PINSEL0 & ~(0x0000000F)) | 0x00000005;
    
    // 2. Configure 9600 Baud Rate (assuming 15 MHz Peripheral Clock PCLK) 
    U0LCR = 0x83;                         // Enable Divisor Latch Access (DLAB=1), 8N1 
    U0DLL = 98;                           // Divisor lower byte for 9600 baud @ 15 MHz PCLK
    U0DLM = 0;                            // Divisor upper byte
    U0LCR = 0x03;                         // Disable DLAB, lock 8N1 format 
    
    // 3. Enable FIFO & reset RX/TX buffers
    U0FCR = 0x07;
    
    // 4. Configure Vectored Interrupt Controller (VIC) for UART0 IRQ
    VICIntSelect &= ~(1 << 6);            // Assign UART0 (Bit 6) to IRQ category
    VICVectAddr1  = (unsigned long)UART0_ISR; // Assign ISR to Priority Slot 1
    VICVectCntl1  = (1 << 5) | 6;         // Enable slot & assign UART0 channel bit
    VICIntEnable |= (1 << 6);             // Unmask UART0 interrupt in VIC
    
    // 5. Enable UART0 Receiver Data Available Interrupt
    U0IER = 0x01;
}

u8 Get_Touch_Coordinates(u16 *x, u16 *y)
{
    if (touch_ready)
    {
        // Disable UART0 RX interrupt briefly for atomic data copy
        U0IER &= ~0x01;
        *x = touch_x;
        *y = touch_y;
        touch_ready = 0;
        U0IER |= 0x01;
        return 1;
    }
    return 0;
}

u8 Process_Touch_Input(u16 x, u16 y)
{
    // Zone 1: Toggle Device-1 (LED1)
    if ((x >= ZONE_LED1_X_MIN && x <= ZONE_LED1_X_MAX) &&
        (y >= ZONE_LED1_Y_MIN && y <= ZONE_LED1_Y_MAX))
    {
        DEV1_TOGGLE();
			  CmdLCD(0x01);
        CmdLCD(0xC0);
        StrLCD("LED1 Toggled    ");
        return 1;
    }
    // Zone 2: Toggle Device-2 (LED2)
    else if ((x >= ZONE_LED2_X_MIN && x <= ZONE_LED2_X_MAX) &&
             (y >= ZONE_LED2_Y_MIN && y <= ZONE_LED2_Y_MAX))
    {
        DEV2_TOGGLE();
			  CmdLCD(0x01);
        CmdLCD(0xC0);
        StrLCD("LED2 Toggled    ");
        return 1;
    }
    // Zone 3: Activate Emergency Alert Buzzer
    else if ((x >= ZONE_BUZZ_X_MIN && x <= ZONE_BUZZ_X_MAX) &&
             (y >= ZONE_BUZZ_Y_MIN && y <= ZONE_BUZZ_Y_MAX))
    {
        BUZZER_ON();
			  CmdLCD(0x01);
        CmdLCD(0xC0);
        StrLCD("EMERGENCY ALERT!");
        return 1;
    }
    // Zone 4: Disable Touchscreen after work is done
    else if ((x >= ZONE_DIS_X_MIN && x <= ZONE_DIS_X_MAX) &&
             (y >= ZONE_DIS_Y_MIN && y <= ZONE_DIS_Y_MAX))
    {
        BUZZER_OFF();
        DEV1_OFF();
        DEV2_OFF();
        CmdLCD(0xC0);
        StrLCD("Touch Disabled  ");
        return 0; // Signal main loop to lock touchscreen control
    }
    
    return 1; // Touch outside defined zones; remain active
}
