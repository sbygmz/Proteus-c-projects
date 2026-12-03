#include <reg52.h>
#include <intrins.h>

sbit KEY = P3^0; 

void delay(unsigned int ms) 
	{
    unsigned int i, j;
		
    for (i = 0; i < ms; i++) 
		{
        for (j = 0; j < 120; j++);
    }
}



void main() 
{
    unsigned char led = 0xFE; 

    while (1) 
		{
        if (KEY == 1) 
				{  
            P0 = led;      
            delay(500);       
            led = _crol_(led, 1); 
        }
    }
}