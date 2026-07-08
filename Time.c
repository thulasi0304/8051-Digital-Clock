#include <reg51.h>

sbit D1=P1^0;
sbit D2=P1^1;
sbit D3=P1^2;
sbit D4=P1^3;

unsigned char num[]=
{
	0x3F,
	0x06,
	0x5B,
	0x4F,
	0x66,
	0x6D,
	0x7D,
	0x07,
	0x7F,
	0x6F
};

unsigned char hr=07;

unsigned char min=0;

void delay_ms(unsigned int ms)
{
	unsigned int i,j;
	
	for(i=0;i<=ms;i++)
	{
		for(j=0;j<=1000;j++);
	}
}

void display_time()
{
	unsigned char ht,hu,mt,mu;
	
	unsigned int i;
	
	ht=hr/10;
	hu=hr%10;
	
	mt=min/10;
	mu=min%10;
	
	for(i=0;i<=8;i++)
	{
		D1=0;D2=1;D3=1;D4=1;
		P2=num[ht];
		delay_ms(2);
		
		D1=1;D2=0;D3=1;D4=1;
		P2=num[hu] | 0x80;
		delay_ms(2);
		
		D1=1;D2=1;D3=0;D4=1;
		P2=num[mt];
		delay_ms(2);
		
		D1=1;D2=1;D3=1;D4=0;
		P2=num[mu];
		delay_ms(2);
		
	}
}

void main()
{
	while(1)
	{
		display_time();
		
		min++;
		
		if(min==60)
		{
			min=0;
			hr++;
		}
		
		if(hr==24)
		{
			hr=0;
		}
	}
}

