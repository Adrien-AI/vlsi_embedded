
#include <lpc214x.h>       // Header file

void EINT0_ISR(void) __irq
{
    IO0PIN ^= (1<<10);     // Toggle LED

    EXTINT = 0x01;         // Clear interrupt flag

    VICVectAddr = 0;       // End interrupt
}

int main()
{
    PINSEL0 = (PINSEL0 & ~0x0C) | 0x0C;
    // Configure P0.1 as EINT0

    IO0DIR |= (1<<10);     // P0.10 as output

    EXTMODE = 0x01;        // Edge-triggered interrupt

    EXTPOLAR = 0x00;       // Falling edge interrupt

    VICIntSelect &= ~(1<<14);
    // Select IRQ interrupt

    VICVectAddr0 = (unsigned long)EINT0_ISR;
    // Store ISR address

    VICVectCntl0 = 0x20 | 14;
    // Enable interrupt slot 0 for EINT0

    VICIntEnable = (1<<14);
    // Enable EINT0 interrupt

    while(1);
}
