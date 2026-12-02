
#include <lpc214x.h>       // Header file

unsigned int adc_value;   // Store ADC value

int main()
{
    PINSEL1 &= ~(3<<24);
    PINSEL1 |= (1<<24);
    // Configure P0.28 as AD0.1

    PINSEL1 &= ~(3<<18);
    PINSEL1 |= (2<<18);
    // Configure P0.25 as DAC output

    AD0CR = (1<<1) |       // Select ADC channel 1
            (14<<8) |     // Set clock divider
            (1<<21);      // Enable ADC

    while(1)
    {
        AD0CR |= (1<<24);  // Start ADC conversion

        while(!(AD0GDR & (1U<<31)));
        // Wait until conversion is completed

        adc_value = (AD0GDR>>6) & 0x3FF;
        // Extract 10-bit ADC result

        DACR = (adc_value<<6);
        // Send digital value to DAC
    }
}
