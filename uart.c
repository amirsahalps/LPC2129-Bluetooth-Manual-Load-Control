#include<lpc21xx.h>
#include"header.h"
void uart_init(unsigned int baud)
{
unsigned int pclk,result=0;
if(VPBDIV==0x0)
pclk=15000000;
else if(VPBDIV==0x1)
pclk=60000000;
else if(VPBDIV==0x2)
pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0X05;
U0LCR=0x83;
U0DLL=result&0xff;
U0DLM=(result>>8)&0xff;
U0LCR=0X03;
}
#define thre (U0LSR>>5&1)
void uart_tx(unsigned char data)
{
U0THR=data;
while(thre==0);
}
#define rdr (U0LSR&1)
unsigned char uart_rx_ready(void)
{
return rdr;
}


//#define rdr (U0LSR&1)
unsigned char uart_rx()
{
while(rdr==0);
return U0RBR;
}

void uart_stringtx( char*ptr)
{
while(*ptr!=0)
{
uart_tx(*ptr);
ptr++;
}
}

void uart_stringrx(char *p,unsigned int size)
{
int i=0;
char ch;
for(i=0;i<size-1;i++)
{
ch=uart_rx();
uart_tx(ch);
if(ch=='\r'||ch=='\n')
break;
p[i]=ch;
}
p[i]='\0';
}
void uart_txint(int num)
{
int a[10],i=0;
if(num==0)
{
uart_tx('0');
return;
}
if(num<0)
{
num=-num;
uart_tx('-');
}
while(num)
{
a[i++]=(num%10)+48;
num=num/10;
}
for(i=i-1;i>=0;i--)
{
uart_tx(a[i]);
}
}


