#include<lpc21xx.h>
#include "header.h"

RTC rtc_data;

void i2c_init()
{
PINSEL0|=0x50;
I2CONSET=(1<<6);
I2SCLH=I2SCLL=75;
}

#define SI ((I2CONSET>>3)&1)
void i2c_send(unsigned sa,unsigned mr,unsigned data)
{
I2CONSET=(1<<5);
I2CONCLR=(1<<3);
while(SI==0);
I2CONCLR=(1<<5);

I2DAT=sa;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0X20)
{
uart0_tx_string("err:sa+w");
goto exit;
}


I2DAT=mr;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0X30)
{
uart0_tx_string("err:mr+w");
goto exit;
}


I2DAT=data;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0x30)
{
uart0_tx_string("err:data");
goto exit;
}

exit:
I2CONSET=(1<<4);
I2CONCLR=(1<<3);
}

unsigned char i2c_receive(unsigned char sa,unsigned char mr)
{
unsigned char temp=0;
I2CONSET=(1<<5);
I2CONCLR=(1<<3);
while(SI==0);
I2CONCLR=(1<<5);

I2DAT=sa &0xfe;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0x20)
{
uart0_tx_string("err:sa+w");
goto exit;
}

I2DAT=mr;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0x30)
{
uart0_tx_string("err:mr+w");
goto exit;
}

I2CONSET=(1<<5);
I2CONCLR=(1<<3);
while(SI==0);
I2CONCLR=(1<<5);

I2DAT=sa;
I2CONCLR=(1<<3);
while(SI==0);
if(I2STAT==0x48)
{
uart0_tx_string("err:mr addr");
goto exit;
}

I2CONCLR=(1<<3);
while(SI==0);
temp=I2DAT;

exit:
I2CONSET=1<<4;
I2CONCLR=1<<3;

return temp;
}

/* ---------------- RTC ---------------- */

void set_rtc(void)
{
        i2c_send(0xd0,0x00,0x22); //sec
        i2c_send(0xd0,0x01,0x12); //min
        i2c_send(0xd0,0x02,0x04); //hr
        i2c_send(0xd0,0x04,0x13); //date
        i2c_send(0xd0,0x05,0x10); //month
        i2c_send(0xd0,0x06,0x26); //year
}

void read_rtc(void)
{
        rtc_data.sec  =i2c_receive(0xD1,0x00);
        rtc_data.min  =i2c_receive(0xD1,0x01);
        rtc_data.hr   =i2c_receive(0xD1,0x02);
        rtc_data.day  =i2c_receive(0xD1,0x03);
        rtc_data.date =i2c_receive(0xD1,0x04);
        rtc_data.month=i2c_receive(0xD1,0x05);
        rtc_data.year =i2c_receive(0xD1,0x06);
}

// reads the RTC and prints date and time on the serial monitor only
void print_rtc(void)
{
        unsigned char h,m,sec,date,month,year;

        read_rtc();

        h    =rtc_data.hr & 0x3f;
        m    =rtc_data.min & 0x7f;
        sec  =rtc_data.sec & 0x7f;
        date =rtc_data.date;
        month=rtc_data.month;
        year =rtc_data.year;

        uart0_tx_string("\r\nDate : ");
        uart0_tx((date/0x10)+48);
        uart0_tx((date%0x10)+48);
        uart0_tx('/');
        uart0_tx((month/0x10)+48);
        uart0_tx((month%0x10)+48);
        uart0_tx('/');
        uart0_tx('2');
        uart0_tx('0');
        uart0_tx((year/0x10)+48);
        uart0_tx((year%0x10)+48);

        uart0_tx_string("\r\nTime : ");
        uart0_tx((h/0x10)+48);
        uart0_tx((h%0x10)+48);
        uart0_tx(':');
        uart0_tx((m/0x10)+48);
        uart0_tx((m%0x10)+48);
        uart0_tx(':');
        uart0_tx((sec/0x10)+48);
        uart0_tx((sec%0x10)+48);
}





