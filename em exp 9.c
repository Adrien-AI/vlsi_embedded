
#include <lpc214x.h>       // Header file

void delay()
{
    int i;
    for(i=0; i<10000; i++); // Generate delay
}

int main()
{
    PINSEL0 = (PINSEL0 & ~0xF0) | 0x50;
    // Configure P0.2 as SCL0 and P0.3 as SDA0

    I2C0SCLH = 75;         // SCL high time
    I2C0SCLL = 75;         // SCL low time

    I2C0CONSET = 0x40;     // Enable I2C

    while(1)
    {
        I2C0CONSET = 0x20; // Generate START condition
        I2C0CONCLR = 0x08; // Clear SI flag

        while(!(I2C0CONSET & 0x08));
        // Wait for START completion

        I2C0DAT = 0xA0;    // Send slave address with write bit

        I2C0CONCLR = 0x28; // Clear START and SI flags

        while(!(I2C0CONSET & 0x08));
        // Wait for address transmission

        I2C0DAT = 0x55;    // Send data

        I2C0CONCLR = 0x08; // Clear SI flag

        while(!(I2C0CONSET & 0x08));
        // Wait for data transmission

        I2C0CONSET = 0x10; // Generate STOP condition

        delay();
    }
}
