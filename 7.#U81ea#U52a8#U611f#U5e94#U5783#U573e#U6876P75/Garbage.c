#include<reg51.h>
#include<stdio.h>


sbit S1 = P0^0;
sbit S2 = P0^3;

sbit IN1 = P3^0;
sbit IN2 = P3^1;
sbit ENA = P3^4;


bit flag;

unsigned char number;


void delay(unsigned int i)
{
    unsigned int k;
    for(k=0; k<i; k++);
}


void pwm(bit dir, unsigned int d1, unsigned int d2)
{
	
	
	
    if(dir == 0) 
    {
        IN1 = 1; IN2 = 0;//+
    }
		
		
		
		
    else                //dir==1
    {
        IN1 = 0; IN2 = 1;//-
    }
    
		
		
		
    ENA = 1;            //sbit ENA = P3^4;
    delay(d1);
    
		
		
    ENA = 0;
    delay(d2);
		
		
		
}



void main()
{
    flag = 0;
    number = 0x00;
    
    IN1 = 0; 
    IN2 = 0; 
    ENA = 0;                   //sbit ENA = P3^4;

	
    while(1)
    {
			
        if(S1 == 0)
        {
            delay(1200);        //delay 1200ms
            if(S1 == 0)
            {
                while(!S1);     //sbit S1 = P0^0;
                flag = ~flag;
            }
        }

				
        if(S2 == 0)
        {
            delay(1200);
            if(S2 == 0)
            {
                while(!S2);      //sbit S2 = P0^3;
                number++;
                if(number > 3) 
                {
                    number = 1;
                }
            }
        }

				
        if(flag == 0)
        {
            switch(number)
            {
                case 1: pwm(0, 720, 1680);  break;
                case 2: pwm(0, 1250, 1250); break;
                case 3: pwm(0, 1680, 720);  break;
                default: ENA = 0; break;
            }
        }
				
				
        else
        {
            switch(number)
            {
                case 1: pwm(1, 720, 1680);  break;
                case 2: pwm(1, 1250, 1250); break;
                case 3: pwm(1, 1680, 720);  break;
                default: ENA = 0; break;
            }
        }
				
				
    }
}
