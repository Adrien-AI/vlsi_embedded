
#include <lpc214x.h>       // Header file

void delay()
{
    int i;
    for(i=0; i<10000; i++); // Generate delay
}

int main()
{
    PINSEL0 = (PINSEL0 & ~0xF0) | 0x50;
    // Configure I2C pins

    I2C0SCLH = 75;         // SCL HIGH time
    I2C0SCLL = 75;         // SCL LOW time

    I2C0CONSET = 0x40;     // Enable I2C

    while(1)
    {
        I2C0CONSET = 0x20; // Generate START
        I2C0CONCLR = 0x08; // Clear SI flag

        while(!(I2C0CONSET & 0x08));

        I2C0DAT = 0xA0;    // EEPROM address
        I2C0CONCLR = 0x28; // Clear START and SI

        while(!(I2C0CONSET & 0x08));

        I2C0DAT = 0x00;    // Memory location
        I2C0CONCLR = 0x08;

        while(!(I2C0CONSET & 0x08));

        I2C0DAT = 0x55;    // Write data
        I2C0CONCLR = 0x08;

        while(!(I2C0CONSET & 0x08));

        I2C0CONSET = 0x10; // Generate STOP

        delay();
    }
}
