#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED   0x02   // PF1
#define BLUE  0x04   // PF2
#define SW1   0x10   // PF4

// Initialize SysTick
void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;                  // Disable SysTick
    NVIC_ST_RELOAD_R = 8000000 - 1;     // 1 sec reload (8 MHz clock)
    NVIC_ST_CURRENT_R = 0;               // Clear current value
    NVIC_ST_CTRL_R = 0x05;               // Enable SysTick with core clock, no INT
}

// Wait for SysTick timeout (polling COUNT flag)
void SysTick_Wait(void) {
    while((NVIC_ST_CTRL_R & 0x10000) == 0); // Wait until COUNT flag is set
}

int main(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;       // Enable clock for Port F
    while((SYSCTL_PRGPIO_R & 0x20) == 0);

    // Configure PF1, PF2 as outputs (LEDs)
    GPIO_PORTF_DIR_R |= (RED | BLUE);
    GPIO_PORTF_DEN_R |= (RED | BLUE);

    // Configure PF4 (SW1) as input with pull-up
    GPIO_PORTF_DIR_R &= ~SW1;
    GPIO_PORTF_DEN_R |= SW1;
    GPIO_PORTF_PUR_R |= SW1;

    SysTick_Init();

    while(1) {
        // --- Task 1: RED LED toggle every 1s ---
        SysTick_Wait();                  // Wait 1 sec
        GPIO_PORTF_DATA_R ^= RED;        // Toggle RED LED

        // --- Task 2: BLUE LED follows SW1 ---
        if ((GPIO_PORTF_DATA_R & SW1) == 0) {   // SW1 pressed (active low)
            GPIO_PORTF_DATA_R |= BLUE;          // Turn ON BLUE
        } else {
            GPIO_PORTF_DATA_R &= ~BLUE;         // Turn OFF BLUE
        }
    }
}
