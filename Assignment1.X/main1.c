/*
 * File:   main1.c
 * Author: HP
 *
 * Created on 23 November, 2026, 4:07 PM
 */



#include <xc.h>

void delay(void)
{
    unsigned int j;

    for(j = 30000; j > 0; j--)
    {
        ;
    }
}

void main(void)
{
    unsigned char i;

    TRISB = 0x00;
    PORTB = 0x00;

    while(1)
    {
        for(i = 0; i < 32; i++)
        {
            if(i < 8)
            {
                PORTB = PORTB | (1 << i);
                delay();
            }
            else if(i < 16)
            {
                PORTB = PORTB & ~(1 << (i - 8));
                delay();
            }
            else if(i < 24)
            {
                PORTB = PORTB | (1 << (23 - i));
                delay();
            }
            else
            {
                PORTB = PORTB & ~(1 << (31 - i));
                delay();
            }
        }
    }
}
