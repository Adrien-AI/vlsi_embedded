
#include <lpc214x.h>       // Header file

int main()
{
    PINSEL0 = (PINSEL0 & ~0x03) | 0x02;
    // Select PWM1.1 function on P0.0

    PWMPR = 0;             // No prescaling

    PWMMR0 = 300000;       // Set PWM period
    PWMMR1 = 22500;        // Set pulse width

    PWMMCR = 0x02;         // Reset counter on MR0 match

    PWMPCR = (1<<9);       // Enable PWM1.1 output

    PWMLER = 0x03;         // Load match registers

    PWMTCR = 0x09;         // Enable PWM and counter

    while(1);
}
