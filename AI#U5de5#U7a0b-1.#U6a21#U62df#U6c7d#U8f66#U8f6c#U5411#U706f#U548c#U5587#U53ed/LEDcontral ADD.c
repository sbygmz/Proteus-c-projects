#include <reg52.h>
#define LED P0
#define TIME 150
#define MODE1 0x00
#define MODE2 0x55
#define MODE3 0xF0
#define MODE4 0x0F

sbit KEY = P3^0;

void delay1(unsigned char i)
{
    unsigned char j,k;
    for(k=0;k<i;k++)
        for(j=0;j<255;j++);
}

void main()
{
    unsigned char mode = 0;
    LED = 0xFF;

    while(1)
    {
        if(KEY == 0)
        {
            delay1(20);
            if(KEY == 0)
            {
                mode++;
                if(mode > 4)
                {
                    mode = 1;
                }
                while(KEY == 0);

                switch(mode)
                {
                    case 1:
                        LED = MODE1;
                        break;
                    case 2:
                        LED = MODE2;
                        break;
                    case 3:
                        LED = MODE3;
                        break;
                    case 4:
                        LED = MODE4;
                        break;
                    default:
                        LED = 0xFF;
                        break;
                }
            }
        }
    }
}