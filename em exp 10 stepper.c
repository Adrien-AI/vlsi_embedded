
#include <lpc214x.h>       // Header file

void delay()
{
    int i;
    for(i=0; i<50000; i++); // Motor delay
}

int main()
{
    PINSEL0 = 0;           // Select GPIO function

    IO0DIR |= 0x0F;        // P0.0-P0.3 as output

    while(1)
    {
        IO0SET = 0x01;     // Step 1
        delay();

        IO0CLR = 0x0F;     // Clear outputs

        IO0SET = 0x02;     // Step 2
        delay();

        IO0CLR = 0x0F;

        IO0SET = 0x04;     // Step 3
        delay();

        IO0CLR = 0x0F;

        IO0SET = 0x08;     // Step 4
        delay();

        IO0CLR = 0x0F;
    }
}
