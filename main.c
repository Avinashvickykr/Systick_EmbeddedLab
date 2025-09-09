#include <stdint.h>
#include "tm4c123gh6pm.h"

#define RED 0x02  // PF1 (Red LED)

// Initialize SysTick
void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;                  // Disable SysTick during setup
    NVIC_ST_RELOAD_R = 0x00FFFFFF;       // Max reload value
    NVIC_ST_CURRENT_R = 0;               // Clear current
    NVIC_ST_CTRL_R = 0x05;               // Enable SysTick, core clock, no interrupt
}

// Wait for given delay in ms (uses polling)
void SysTick_Wait_ms(uint32_t delay) {
    uint32_t i;
    for (i = 0; i < delay; i++) {
        NVIC_ST_RELOAD_R = 8000 - 1;    // 1 ms (8 MHz / 1000)
        NVIC_ST_CURRENT_R = 0;           // Clear current
        while ((NVIC_ST_CTRL_R & 1<<16) == 0); // Wait for COUNT flag
    }
}

int main(void) {
    // Enable clock for Port F
    SYSCTL_RCGCGPIO_R |= 0x20;
    while ((SYSCTL_PRGPIO_R & 0x20) == 0);

    // Set PF1 as output
    GPIO_PORTF_DIR_R |= RED;
    GPIO_PORTF_DEN_R |= RED;

    SysTick_Init();  // Initialize SysTick

    while (1) {
        GPIO_PORTF_DATA_R ^= RED;   // Toggle RED LED
        SysTick_Wait_ms(500);       // Wait 500 ms
    }
}
