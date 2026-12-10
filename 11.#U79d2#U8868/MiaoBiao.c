#include <reg52.h>

sbit KEY       = P0^0;
sbit RED_LED   = P1^3;
sbit GREEN_LED = P1^7;

unsigned char code tab[10] = {0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90};

unsigned char sec = 0;
unsigned char cnt = 0;
bit run = 0;

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}

void display()
{
    P2 = tab[sec / 10];
    P3 = tab[sec % 10];
}

void main()
{
    P0 = 0xFF;
    sec = 0;
    run = 0;
    RED_LED = 0;
    GREEN_LED = 1;
    display();

    while(1)
    {
        if(KEY == 0)
        {
            delay_ms(20);
            if(KEY == 0)
            {
                while(KEY == 0);
                run = ~run;
                if(run)
                {
                    RED_LED = 1;
                    GREEN_LED = 0;
                }
                else
                {
                    RED_LED = 0;
                    GREEN_LED = 1;
                }
            }
        }

        if(run)
        {
            delay_ms(10);
            cnt++;
            if(cnt >= 100)
            {
                cnt = 0;
                sec++;
                if(sec > 99) sec = 0;
                display();
            }
        }
    }
}