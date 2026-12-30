#include <lpc21xx.h>
#include "header.h"

volatile unsigned int flag = 1;     // Timer1 ISR sets it every 5 sec; =1 -> first output immediately
//#define TEMP_LIMIT  40

#define SET_RTC_TIME 1              // 1 = set time once at start; after first run make it 0 and flash again

int main()
{
        unsigned int adc_val;
        double temp[20],avg,sum;
        float Percent;
        float potentio,Vout;
        unsigned int Flame, Vibr, ldr;

        int i;

        adc_init();
        spio_init();
        lcd_init();
        uart0_init(9600);
        i2c_init();
        uart0_tx_string("\r\n-----Data Acquisition System-----\r\n");

#if SET_RTC_TIME
        set_rtc();                          // runs only once
#endif

        init_timer1_intr();                 // 5 sec interrupt

        while(1)
        {
                if(flag==1)
                {
                        flag=0;
                        avg=0;
                        sum=0;

                        for(i=0; i<20; i++)
                        {
                                adc_val = adc_read(0);
                                Vout = (adc_val * 3.3) / 1023;
                                temp[i] = Vout*100;
                        }

                        for(i=0; i<20; i++)
                        {
                                sum=sum+temp[i];
                        }
                        avg=sum/20;

                        ldr=mcp3204_adc_read(2);

                        Percent=((float)ldr/4095)*100;

                        if(Percent>100)
                                Percent=100;
                        if(Percent<0)
                                Percent=0;

                        potentio=Potentio_read();
                        Flame=Flame_sensor();
                        Vibr=Vibration_sensor();

                        uart0_tx_string("\r\n------------------------------------\r\n");

                        uart0_tx_string("TEMP : ");
                        uart0_float(avg);
                        uart0_tx_string(" C\r\n");

                        uart0_tx_string("VIBRATION : ");
                        if(Vibr)
                                uart0_tx_string("DETECTED\r\n");
                        else
                                uart0_tx_string("NOT DETECTED\r\n");

                        uart0_tx_string("FLAME : ");
                        if(Flame)
                                uart0_tx_string("FIRE\r\n");
                        else
                                uart0_tx_string("NO FIRE\r\n");

                        uart0_tx_string("POT : ");
                        uart0_float(potentio);
                        uart0_tx_string(" V\r\n");

                        uart0_tx_string("LDR : ");
                        uart0_integer((int)Percent);
                        uart0_tx_string(" % Light\r\n");

                        print_rtc();                    // reads RTC + prints date/time on serial

                        uart0_tx_string("\r\n");
                        uart0_tx_string("\r\n------------------------------------\r\n");

                        // LCD : temp avg and LDR only
                        lcd_cmd(0x01);
                        lcd_cmd(0x80);
                        lcd_string("TEMP:");
                        lcd_float(avg);
                        lcd_string("C");

                        lcd_cmd(0xC0);
                        lcd_string("LDR:");
                        lcd_integer((int)Percent);
                        lcd_string("%");
                }
        }
}


