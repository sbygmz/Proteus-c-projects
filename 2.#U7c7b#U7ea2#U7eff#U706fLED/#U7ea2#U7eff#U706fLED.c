#include <reg52.h>  


sbit RED    = P2^0;  
sbit GREEN  = P2^1;  
sbit YELLOW = P2^2;  



void delay(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 110; j++); 
}

void main() {
    while(1) { 
        
        
        RED = 0;    
        GREEN = 1;  
        YELLOW = 1;
        delay(3000); 
        
        
        RED = 0;
        YELLOW = 0;
			  GREEN =1;
        delay(500);  
        
        
        RED = 1;
        GREEN = 0;
			  YELLOW = 1;
        delay(3000); 
        
        
        YELLOW = 0;
        GREEN = 1;
        delay(1000); 
        
        
    }
}