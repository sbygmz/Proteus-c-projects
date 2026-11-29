#include <reg51.h>

sbit LED = P2^0;

void Delay(unsigned int t)
{
	while(t--);
}

void main()
{
	while(1)
	{
		LED = 0;
		Delay(50000);
		
		LED = 1;
		Delay(50000);
		
	}
}