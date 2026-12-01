#include <reg52.h>


sbit LED = P2^0;  
sbit BEEP = P2^1; 

void delay(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 110; j++);
}

void main() {
    unsigned int i;
    while(1) {
        
        LED = 1; 
        
        
        for(i = 0; i < 500; i++) { 
            BEEP = 1;      
            delay(1);      
            BEEP = 0;      
            delay(1);      
        }
        
        
        LED = 0;  
        BEEP = 0; 
        delay(1000); 
        
        
    }
}