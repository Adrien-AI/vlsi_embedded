
#include <lpc214x.h>   // Header file for LPC2148

void delay()
{
    int i;
    for(i=0; i<500000; i++); // Generate delay
}

int main()
{
    PINSEL0 = 0x00000000; // Configure pins as GPIO

    IO0DIR |= (1<<0);     // Set P0.0 as output

    while(1)
    {
        IO0SET = (1<<0);  // Turn ON LED
        delay();

        IO0CLR = (1<<0);  // Turn OFF LED
        delay();
    }
}
