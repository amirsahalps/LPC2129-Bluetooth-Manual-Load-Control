nclude<lpc21xx.h>
#include "header.h"
//switch for bulb,fan,mode select
#define sw1b (IOPIN0>>14&1)
#define sw2f (IOPIN0>>15&1)
#define sw3m (IOPIN0>>16&1)                                                                       
//3 led for fAN bulb status
#define ledb (1<<17)
#define ledf (1<<18)
#define leds (1<<19)
int main()
{
unsigned char bt_mode=1;  //defual 1 means blutooth mode
unsigned char bulb_state=0;
unsigned char fan_state =0;
unsigned char cmd;
uart_init(9600);
IODIR0|=(ledb|ledf|leds);
IOSET0|=(ledf|ledb);            //fan light off
IOCLR0|=leds;// status on
uart_stringtx("system ready - BT mode\r\n");
while(1)
{
// checks mode select switch
   if(sw3m==0)
   {
   while(sw3m==0);
   //delay_ms(20);
   bt_mode=!bt_mode;
   if(bt_mode)
   {
   IOCLR0=leds;
   uart_stringtx("mode:blutooth\r\n");
   }
   else
   {
   IOSET0=leds;
   uart_stringtx("mode:manual\r\n");
   }
   }
   // blutooth mode
   if(bt_mode)
   {
   if(uart_rx_ready())
   {
   cmd=uart_rx();
   if(cmd=='1')
   {
   bulb_state=1;
   IOCLR0=ledb;
   uart_stringtx("BT bulb on\r\n");
   }
   else if(cmd=='2')
   {
   bulb_state=0;
   IOSET0=ledb;
   uart_stringtx("BT bulb off\r\n");
   }
   else if(cmd=='3')
   {
         fan_state=1;
   IOCLR0=ledf;
   uart_stringtx("BT fan on\r\n");
   }
   else if(cmd=='4')
   {
    fan_state=0;
   IOSET0=ledf;
   uart_stringtx("BT fan off\r\n");
   }
   }
   }
   //manual mode
   else
   {
   //bulb switch
   if(sw1b==0)
   {
   while(sw1b==0);
  // delay_ms(20);
   bulb_state=!bulb_state;
   if(bulb_state)
   {
   IOCLR0=ledb;
   uart_stringtx("manual bulb on\r\n");
   }
   else
   {
   IOSET0=ledb;
   uart_stringtx("manual bulb off\r\n");
   }
   }
   //fan switch
   if(sw2f==0)
   {
   while(sw2f==0);
  // delay_ms(20);                                                      
        fan_state=!fan_state;
   if(fan_state)
   {
   IOCLR0=ledf;
   uart_stringtx("manual fan on\r\n");
   }
   else
   {
   IOSET0=ledf;
   uart_stringtx("manual fan off\r\n");
   }
   }

   }
}
}

