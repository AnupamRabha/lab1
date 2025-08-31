/*
 * Lab1.c
 *
 *  Created on: 26-Aug-2025
 *      Author: ROG
 */

#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

int main(void)
{
    SYSCTL_RCGC2_R |= 0x20;

    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;
    GPIO_PORTF_DEN_R = 0x1F;
    GPIO_PORTF_DIR_R = 0x0E;
    GPIO_PORTF_PUR_R = 0x11;

    while(1)
    {
        // Enable clock for Port F
        // Unlock PF0
        // Allow changes to PF4-0
        // Digital enable PF4-0
        // PF1-3 output, PF4 input
        // Pull-up on PF4, PF0

        if ((GPIO_PORTF_DATA_R & 0x10) == 0x00) // SW1 pressed
            GPIO_PORTF_DATA_R = 0x02;           // Red LED ON
        else
            GPIO_PORTF_DATA_R = 0x00;           // LED OFF
    }
}



