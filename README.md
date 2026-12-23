# Touch-Based Device Control System for Bedridden Patients
A password-protected, touch-based assistive device control system built on the **ARM7 LPC2148** microcontroller and programmed in **Embedded C**. Designed for bedridden patients, this system enables effortless control of room lighting and caregiver emergency alerts through a resistive touchscreen while preventing accidental or unauthorized activation via EEPROM-backed password authentication.
## Overview
Patients with limited mobility often require assistance for simple tasks such as turning room lights on/off or calling  a caregiver in an emergency. To prevent accidental activation, the touchscreen interface remains locked by default until an authorized user enters a valid password via 4x4 matrix keypad. Once unlocked, specific coordinate zones on the touchscreen toggle connected devices(LEDs) and trigger a caregiver emergency buzzer.
## Key Features
*Touchscreen Lock & Security: The touchscreen starts in a locked state to prevent accidental touches. Users must enter a valid password via the **4x4 Matrix         Keypad** to activate touch controls.
*Non-Volatile Password Storage: Uses an **AT25LC512 SPI EEPROM**(operating at 3.3V) to store and verify the system password even after power cycles.
*Interrupt-Driven Password Reset: Pressing  a dedicated external interrupt switch(**EINT**) allows  the user or admin to verify  the old password and save a         new password directly to the EEPROM.
*Coordinate-Based Touch Control: Reads 22-byte serial ASCII coordinate packets(`X`, `Y`, and `Z` pressure) from a **2.8" Resistive Touch Screen** via **UART0        (9600 bps)** to map touch zones to specific actions:
    *Device 1 & Device 2 (LEDs): Toggles room lighting ON/OFF.
    *Emergency Alert (Buzzer): Activates an audible alert to notify caregivers immediately.
    *Touch Lock/Disable: Allows locking the touchscreen once the patient finishes operating the devices.
    *Real-Time LCD Prompts: A **20x4 HD44780 LCD** guides the user with clear status messages( "Enter Password", "Access Granted and Touch Activated", "Wrong            Password - Access Denied").
## Hardware & Software Requirements
### Hardware Components
*Microcontroller: NXP LPC2148 (ARM7TDMI-S)
*Touch Input: Sunrom 1255 - 2.8" Resistive Touch Screen with Serial Output Controller (9600 bps UART)
*Keypad: 4x4 Matrix Keypad (for password entry)
*Memory: AT25LC512 SPI EEPROM (3.3V operating voltage)
*Display: 20x4 Character LCD (HD44780 controller)
*Controlled Outputs:
    *Device 1 & Device 2: LEDs (representing room lights)
    *Caregiver Alert : Buzzer
    *Interrupt Input: Push-button switch connected to External Interrupt(`EINT`)
### Software & Tools
*Programming Language: Embedded C
*Keil uVision: Used to write, compile, and debug the Embedded C source code and generate the `.hex` file.
*Proteus Design Suite: Used to simulate and verify the compiled `.hex` file against a virtual circuit schematic on PC before hardware deploymet.
*Flash Magic: Used to flash the compiled `.hex` firmware onto the physical LPC2148 microcontroller via UART for real-world hardware testing.
## System Workflow
1.System Initialization: Initializes GPIO, 20x4 LCD, 4x4 Matrix Keypad, SPI0(for AT25LC512 EEPROM), UART0 interrupts(9600 bps for touchscreen), and External          Interrupt(`EINT`).The touchscreen starts **locked**.
2.Password Authentication:
    *The LCD prompts: "Enter Password".
    *The user enters the password on the 4x4 keypad, which is compared against the password stored in the **AT25LC512 EEPROM**.
    *If Matched: The LCD displays "Access Granted and Touch Activated" and enables UART0 touchscreen processing.
    *If Incorrect: The LCD displays "Wrong Password - Access Denied" and prompts the user to re-enter the password until it matches.
3.Device Control via Touch Screen:
    *When the user touches the screen, the controller sends a 22-byte ASCII string (`X:xxxx Y:yyyy Z:zzzz`) at 9600 bps to `RXD0`.
    *Based on the (X,Y) touch region, the LPC2148 toggles **LED1**, toggles **LED2**, triggers the **Emergency Buzzer**, or disables/locks the touchscreen again.
4.Password Modification (External Interrupt):
    *Pressing the interrupt switch triggers the `EINT` ISR.
    *The LCD prompts "Enter Old Password". Upon verification, it prompts "Enter New Password", writes the updated bytes to the AT25LC512 EEPROM, displays "Password      Updated" and "Saved to EEPROM", and resumes normal operation.
## How to Simulate, Build & Flash
### 1. Compile in Keil uVision
1.Clone or download this repository to your local machine.
2.Open the project in **Keil uVision** and verify all peripheral driver files(LCD(lcd.c), Keypad(KPM.c),SPI EEPROM(spi_eeprom.c),UART0(touch.c),EINT(projectmain.c)   delay.c)are included in the target build. 
3.Build the target (F7) to compile the code and generate the `.hex` file.
### 2.Simulate in Proteus
1.Open the circuit schematic file in **Proteus**.
2.Double-click the **LPC2148** component, load the compiled `.hex` file into the Program File field, and set the clock frequency.
3.Run the simulation to verify LCD prompts, keypad password entry, EEPROM read/write operations, and virtual serial touch inputs.
## Flash to Hardware using Flash Magic
1.Connect the physical LPC2148 development board to your PC via USB-to-UART/RS232.
2.Open **Flash Magic**, select **LPC2148**, choose the appropriate COM port and baud rate, and load the `.hex` file.
3.Click **Start** to flash the firmware onto the microcontroller.
4.Ensure the AT25LC512 EEPROM is powered at **3.3V** and the touchscreen 'TX-OUT' pin is connected to the LPC2148 'RXD0' pin with a common ground. 
