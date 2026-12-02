
#include <lpc214x.h>

void delay(void)
{
    int i;
    for(i = 0; i < 500000; i++);
}

int main(void)
{
    PINSEL0 = 0x00000000;
    IO0DIR |= (1 << 0);

    while(1)
    {
        IO0SET = (1 << 0);
        delay();

        IO0CLR = (1 << 0);
        delay();
    }
}
