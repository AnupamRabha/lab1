/*
 * Lab1.c
 *
 *  Created on: 26-Aug-2025
 *      Author: ROG
 */

#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

// Define base address for Port F
#define GPIO_PORTF_BASE   0x40025000

// Define offset for DATA register (mask = 0x3FC gives access to PF7-0)
#define GPIO_PORTF_DATA   (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x3FC)))

// Define bit positions for LEDs and switches
#define RED_LED   (1U << 1)   // PF1
#define BLUE_LED  (1U << 2)   // PF2
#define GREEN_LED (1U << 3)   // PF3
#define SW1       (1U << 4)   // PF4
#define SW2       (1U << 0)   // PF0

int main(void)
{
    SYSCTL_RCGC2_R |= 0x20;         // Enable clock for Port F

    GPIO_PORTF_LOCK_R = 0x4C4F434B; // Unlock PF0
    GPIO_PORTF_CR_R = 0x1F;         // Allow changes to PF4-0
    GPIO_PORTF_DEN_R = 0x1F;        // Digital enable PF4-0
    GPIO_PORTF_DIR_R = 0x0E;        // PF1-3 output, PF4/PF0 input
    GPIO_PORTF_PUR_R = 0x11;        // Pull-up on PF4 and PF0

    while(1)
    {
        // If SW1 pressed (PF4 == 0)
        if ((GPIO_PORTF_DATA & SW1) == 0x00)
            GPIO_PORTF_DATA |= RED_LED;    // Set PF1 (Red LED ON)
        else
            GPIO_PORTF_DATA &= ~RED_LED;   // Clear PF1 (Red LED OFF)

        // Example: toggle Blue LED with SW2
        if ((GPIO_PORTF_DATA & SW2) == 0x00)
            GPIO_PORTF_DATA ^= BLUE_LED;   // Toggle PF2
    }
}
