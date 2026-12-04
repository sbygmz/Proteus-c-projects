#include<reg52.h>

sbit GREEN_LED = P0^0;
sbit YELLOW_LED = P2^0;
sbit RED_LED = P3^0;
sbit BUZZER = P3^7;

sbit KEY_GREEN = P0^1;
sbit KEY_YELLOW = P2^1;
sbit KEY_RED = P3^1;

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}


void main()
{
	unsigned char mode = 0;
    unsigned char i;

    GREEN_LED = 1;
    YELLOW_LED = 1;
    RED_LED = 1;
    BUZZER = 1;
	
	
	  while(1)
    {
			
			
        if(KEY_GREEN == 0)
        {
            delay_ms(20);
            if(KEY_GREEN == 0)
            {
                mode = 0;
                while(KEY_GREEN == 0);
            }
        }
				
				
        if(KEY_YELLOW == 0)
        {
            delay_ms(20);
            if(KEY_YELLOW == 0)
            {
                mode = 2;
                while(KEY_YELLOW == 0);
            }
        }
				
				
        if(KEY_RED == 0)
        {
            delay_ms(20);
            if(KEY_RED == 0)
            {
                mode = 1;
                while(KEY_RED == 0);
            }
        }

				
				
				switch(mode)
        {
					
            case 0:
                YELLOW_LED = 1;
                RED_LED = 1;
                BUZZER = 1;
                GREEN_LED = 0;
                delay_ms(500);
                GREEN_LED = 1;
                delay_ms(500);
                break;

            case 1:
                GREEN_LED = 1;
                YELLOW_LED = 1;
                for(i = 0; i < 4; i++)
                {
                    RED_LED = 0;
                    BUZZER = 0;
                    delay_ms(100);
                    RED_LED = 1;
                    BUZZER = 1;
                    delay_ms(100);
                }
                delay_ms(400);
                break;

            case 2:
                GREEN_LED = 1;
                RED_LED = 1;
                BUZZER = 0;
                YELLOW_LED = 0;
                delay_ms(1000);
                YELLOW_LED = 1;
                delay_ms(1000);
                BUZZER = 1;
                delay_ms(500);
                break;
        }
    }
}
