
#include <lpc214x.h>       // Header file

#define RS (1<<16)         // Register Select pin
#define EN (1<<17)         // Enable pin

void delay()
{
    int i;
    for(i=0; i<10000; i++); // Delay
}

void lcd_cmd(unsigned char cmd)
{
    IO0CLR = 0x0000FF00;    // Clear data pins
    IO0SET = ((unsigned int)cmd << 8); // Send command

    IO0CLR = RS;            // Select command register
    IO0SET = EN;            // Enable HIGH
    delay();
    IO0CLR = EN;            // Enable LOW
    delay();
}

void lcd_data(unsigned char data)
{
    IO0CLR = 0x0000FF00;    // Clear data pins
    IO0SET = ((unsigned int)data << 8); // Send data

    IO0SET = RS;            // Select data register
    IO0SET = EN;            // Enable HIGH
    delay();
    IO0CLR = EN;            // Enable LOW
    delay();
}

int main()
{
    PINSEL0 = 0;            // GPIO mode
    IO0DIR |= 0x0003FF00;   // Configure LCD pins as output

    lcd_cmd(0x38);          // 8-bit, 2-line LCD
    lcd_cmd(0x0C);          // Display ON, cursor OFF
    lcd_cmd(0x01);          // Clear LCD
    lcd_cmd(0x06);          // Auto increment cursor

    lcd_data('L');          // Display L
    lcd_data('P');          // Display P
    lcd_data('C');          // Display C
    lcd_data('2');          // Display 2
    lcd_data('1');          // Display 1
    lcd_data('4');          // Display 4
    lcd_data('8');          // Display 8

    while(1);
}
