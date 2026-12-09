#include <reg52.h>

sbit RS = P2^5;
sbit RW = P2^6;
sbit E  = P2^7;

#define LCD_DB P3

unsigned char code message[] = "BACK HOME";

void delay_ms(unsigned int ms)
{
    unsigned int i, j;

    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}

void lcd_w_cmd(unsigned char cmd)
{
    RS = 0;
    RW = 0;
    LCD_DB = cmd;
    E = 1;
    delay_ms(1);
    E = 0;
    delay_ms(2);
}

void lcd_w_dat(unsigned char dat)
{
    RS = 1;
    RW = 0;
    LCD_DB = dat;
    E = 1;
    delay_ms(1);
    E = 0;
    delay_ms(2);
}

void lcd_init()
{
    RS = 0;
    RW = 0;
    E = 0;

    delay_ms(20);

	lcd_w_cmd(0x38);// Function set: 8-bit, 2 line, 5x7 dots
	lcd_w_cmd(0x0C);// Display ON, Cursor OFF
	lcd_w_cmd(0x01);// Clear display
	lcd_w_cmd(0x06);// Entry mode set: Increment cursor
}

void lcd_display(unsigned char code *str)
{
    unsigned char i;

    for(i = 0; str[i] != '\0'; i++)
    {
        lcd_w_dat(str[i]);
    }
}

void main()
{
    LCD_DB = 0xFF;

    lcd_init();

    while(1)
    {
        lcd_w_cmd(0x83);
        lcd_display(message);

        delay_ms(5000);

        lcd_w_cmd(0x01);

        delay_ms(5000);
    }
}