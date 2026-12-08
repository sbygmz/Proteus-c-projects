#include <reg52.h>

sbit KEY = P2^1;  

unsigned char state = 0; 

unsigned char code seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66};

unsigned char code graph[5][8] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, 
    {0x18, 0x3C, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x00}, 
    {0x7C, 0x66, 0x66, 0x7C, 0x66, 0x66, 0x7C, 0x00}, 
    {0x3C, 0x66, 0x60, 0x60, 0x60, 0x66, 0x3C, 0x00}, 
    {0x7C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x7C, 0x00}  
};

unsigned char code scan_code[] = {0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F};

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = ms; i > 0; i--)
        for(j = 110; j > 0; j--);
}

void display() {
    unsigned char i;
    
    P1 = seg_code[state];
    
    for(i = 0; i < 8; i++) {
        P3 = scan_code[i];       
        P0 = graph[state][i];    
        delay_ms(1);             
        P0 = 0x00;               
    }
}

void key_scan() {
    if (KEY == 0) {              
        delay_ms(20);            
        if (KEY == 0) {
            state++;             
            if (state > 4) {
                state = 0;       
            }
            while(KEY == 0) {    
                display();       
            }
        }
    }
}

void main() {
    P0 = 0x00;    
    P1 = seg_code[0]; 
    P3 = 0xFF;    
    
    while(1) {
        display();  
        key_scan(); 
    }
}