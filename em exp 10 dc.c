
#include <lpc214x.h>       // Header file

void delay()
{
    int i;
    for(i=0; i<500000; i++); // Generate delay
}

int main()
{
    PINSEL0 = 0;           // GPIO mode

    IO0DIR |= 0x03;        // P0.0 and P0.1 as output

    while(1)
    {
        IO0SET = 0x01;     // Motor rotates forward
        IO0CLR = 0x02;
        delay();

        IO0CLR = 0x01;
        IO0SET = 0x02;     // Motor rotates reverse
        delay();

        IO0CLR = 0x03;     // Stop motor
        delay();
    }
}
