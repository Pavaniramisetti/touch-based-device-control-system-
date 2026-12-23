#include <lpc21xx.h>
#include <string.h>
#include "types.h"
#include "defines.h"
#include "lcd.h"
#include "KPM.h"
#include "spi_eeprom.h"
#include "devices.h"
#include "touch.h"
#include "delay.h"

// --- EEPROM Password Memory Addresses ---
#define EEPROM_PASS_ADDR    0x0000
#define PASS_LEN            4

// --- Global Flags ---
volatile u8 change_pass_flag = 0;

// --- EINT0 Interrupt Service Routine (I.SW Switch on P0.16) ---
// Triggers the password modification routine 
void __irq EINT0_ISR(void)
{
    change_pass_flag = 1;             // Signal main loop to modify password 
    EXTINT |= (1 << 0);               // Clear EINT0 interrupt flag
    VICVectAddr = 0;                  // Acknowledge VIC
}

// --- Initialize EINT0 (P0.16 / External Switch I.SW) ---
void Init_EINT0(void)
{
    PINSEL1 |= (1 << 0);              // Configure P0.16 as EINT0 (Bits [1:0] = '01')
    EXTMODE |= (1 << 0);              // Edge-sensitive
    EXTPOLAR |= (1 << 0);             // Falling-edge sensitive (active-low switch press)
	
	  EXTINT |= (1 << 0);
    
    VICIntSelect &= ~(1 << 14);       // EINT0 assigned as IRQ
    VICVectAddr0 = (unsigned long)EINT0_ISR;
    VICVectCntl0 = (1 << 5) | 14;     // Enable slot & assign EINT0 channel bit
    VICIntEnable |= (1 << 14);        // Unmask EINT0 interrupt in VIC
}

// --- Read 4-Byte ASCII Password from SPI EEPROM ---
void Read_EEPROM_Password(u8 *buffer)
{
    u8 i;
    for (i = 0; i < PASS_LEN; i++)
    {
        buffer[i] = Read_Byte_EEPROM(EEPROM_PASS_ADDR + i); // Byte read function 
    }
    buffer[PASS_LEN] = '\0';
}

// --- Write Updated 4-Byte ASCII Password to SPI EEPROM ---
void Write_EEPROM_Password(u8 *newPass)
{
    u8 i;
    for (i = 0; i < PASS_LEN; i++)
    {
        Write_Byte_EEPROM(EEPROM_PASS_ADDR + i, newPass[i]); // Byte write function 
    }
}

#define LED_GREEN  (1 << 10)  // Pin P0.10
#define LED_RED    (1 << 11)  // Pin P0.11
#define BUTTON_PIN (1 << 16)
// Simple software delay
void delay_ms(unsigned int count) {
    unsigned int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 6000; j++) {
            // Empty loop for basic timing
        }
    }
}
void UART0_Init(void) {
    // 1. Enable TxD0 (P0.0) and RxD0 (P0.1) functions
    PINSEL0 |= 0x00000005;  

    // 2. Enable Divisor Latch Access Bit (DLAB = 1), 8-bit word length, 1 stop bit, no parity (8N1)
    U0LCR = 0x83;           

    // 3. Set Baud Rate to 9600 (Assuming PCLK = 15 MHz -> Divisor = 15000000 / (16 * 9600) = ~98 = 0x62)
    // If your text looks garbled, change U0DLL to 0x4E (for 12 MHz PCLK)
    U0DLL = 0x62;           
    U0DLM = 0x00;           

    // 4. Lock divisor latches (DLAB = 0)
    U0LCR = 0x03;           
}

void UART0_SendChar(char ch) {
    // Wait until Transmit Holding Register is Empty (THRE bit 5 in U0LSR)
    while (!(U0LSR & 0x20));
    U0THR = ch;
}

void UART0_SendString(const char *str) {
    while (*str) {
        UART0_SendChar(*str++);
    }
}
// --- Master Application State Machine ---
void delay_short(unsigned int count) {
    volatile unsigned int i;
    for (i = 0; i < count; i++);
}

void pulse_EN(void) {
    IOSET0 = (1 << 14); // EN HIGH (P0.14)
    delay_short(5000);
    IOCLR0 = (1 << 14); // EN LOW
    delay_short(5000);
}

void send_nibble(unsigned char nibble) {
    IOCLR0 = (0x0F << 20);              // Clear D4-D7 on P0.20 - P0.23
    IOSET0 = ((nibble & 0x0F) << 20);   // Set new nibble
    pulse_EN();
}
int main(void)
{
    u8 stored_pass[PASS_LEN + 1];
    u8 entered_pass[PASS_LEN + 1];
    u8 system_unlocked = 0;
    u16 touch_x = 0, touch_y = 0;
    
    // 1. Initialize all peripherals 
    InitLCD();
    InitKPM();
    Init_Devices();
    Init_EINT0();
    Init_SPI();                       // Initialize SPI for AT25LC512 EEPROM (3.3V) 
    Init_UART0_Touch();               // Initialize UART0 RX interrupts for touch module 
    // Optional: Uncomment on first run to program a default "1234" password into EEPROM
     Write_EEPROM_Password((u8*)"1234");
    
    while (1)
    {
        // --- STATE 2: INTERRUPT-DRIVEN PASSWORD MODIFICATION ---
        // When I.SW interrupt is generated, admin changes the password 
        if (change_pass_flag)
        {
					  CmdLCD(0x01);
            StrLCD("Enter Old Pass:   ");
            CmdLCD(0xC0);
            
            Input_Keypad_Password(entered_pass);
            Read_EEPROM_Password(stored_pass); 
					  if (strcmp((const char*)entered_pass, (const char*)stored_pass) == 0)
						{
							change_pass_flag = 0;
							system_unlocked = 0;      // Lock touch control during reset 
							
							CmdLCD(0x01);
							StrLCD("Enter New Pass:   ");
							CmdLCD(0xC0);
							
							Input_Keypad_Password(entered_pass);
							Write_EEPROM_Password(entered_pass); // Save updated password to EEPROM 
							
							CmdLCD(0x01);
							StrLCD("Password Updated!   ");
							Delay_ms(200);
							CmdLCD(0xC0);
							StrLCD("Saved to EEPROM ");
							Delay_ms(300);
							
							// Return to Locked State after modification 
							system_unlocked = 0;	
						}
        }

        // --- STATE 0: LOCKED (WAITING FOR PASSWORD) ---
        // Initially waiting for password entry from keypad 
        if (!system_unlocked)
        {
            CmdLCD(0x01);
            StrLCD("Enter Password: ");
            CmdLCD(0xC0);
            
            Input_Keypad_Password(entered_pass);
            Read_EEPROM_Password(stored_pass);   // Read current password from EEPROM 
            
            // Validate entered password against stored EEPROM password 
            if (strcmp((const char*)entered_pass, (const char*)stored_pass) == 0)
            {
                system_unlocked = 1;  // Activate touch screen module 
                CmdLCD(0x01);
                StrLCD("Access Granted  ");
							  Delay_ms(200);
                CmdLCD(0xC0);
                StrLCD("Touch Activated ");
							  Delay_ms(500);
							 // CmdLCD(0x01);
							  //StrLCD("**************");
            }
            else
            {
                CmdLCD(0x01);
                StrLCD("Wrong Password! ");
							  Delay_ms(200);
                CmdLCD(0xC0);
                StrLCD("Access Denied   ");
							  Delay_ms(500);
            }
        }

        // --- STATE 1: ACTIVE (TOUCH-BASED DEVICE CONTROL) ---
        // Touchscreen input controls LED1, LED2, Buzzer, or Disables Touch 
        while (system_unlocked && !change_pass_flag)
        {
            if (Get_Touch_Coordinates(&touch_x, &touch_y))
            {
                // Process touch coordinates; returns 0 if "Disable Touch" pressed 
                system_unlocked = Process_Touch_Input(touch_x, touch_y);
                
                if (!system_unlocked)
                {
                    // Exit loop immediately if touchscreen is disabled 
                    break;
                }
            }
        }
    }
}
