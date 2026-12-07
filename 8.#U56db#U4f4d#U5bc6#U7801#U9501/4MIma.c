#include <reg52.h>

sbit KEY1 = P0^0; 
sbit KEY2 = P0^1; 
sbit KEY3 = P0^2; 
sbit KEY4 = P0^3; 



unsigned char code tab[7] = {0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x8E, 0x89};  //0,1,2,3,4,F,H



void delay_ms(unsigned int ms) 
{
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}



void main() 
{
    unsigned char count = 0;       
    unsigned char input[4];        
    unsigned char button;          

    P0 = 0xFF;                     
    P3 = tab[0];                   

    while(1) 
    {
        button = P0 & 0x0F;        
        
        if(button != 0x0F) 
        {
            delay_ms(20);          
            button = P0 & 0x0F;    
            
            if(button != 0x0F)     
            {
                switch(button)
                {
                    case 0x0E: input[count] = 1; break; 
                    case 0x0D: input[count] = 2; break; 
                    case 0x0B: input[count] = 3; break; 
                    case 0x07: input[count] = 4; break; 
                }
                
                count++;               
                P3 = tab[count];       

                while((P0 & 0x0F) != 0x0F); 

                if(count == 4) 
                {
                    if(input[0]==1 && input[1]==2 && input[2]==3 && input[3]==4) //mi ma
										
                    {
                        P3 = tab[6];   
                    } 
                    else 
                    {
                        P3 = tab[5];   
                    }
                    
                    delay_ms(5000);    
                    
                    count = 0;
                    P3 = tab[0];       
                }
            }
        }
    }
}