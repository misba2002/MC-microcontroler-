/*
 * File:   newmain.c
 * Author: Dell
 *
 * Created on 24 November, 2026, 3:47 PM
 */


#include <xc.h>
#include"NUMBERS.h"

void config()
{
    TRISD = 0x00;
    TRISA = TRISA & 0XF0;
    PORTD = 0X00;
    PORTA = PORTA & 0XF0;
}

char digits[]={ZERO,ONE,TWO,THREE,FOUR,FIVE,SIX,SEVEN,EIGHT,NINE,BLANK,BLANK,ZERO,ONE,TWO};
char *ptr=digits;
char SSD[4];

int count =0;
void update_ssd()
{
    if(count==12)
    {
        ptr=digits;
        count=0;
    }
    
        for(int i=0; i<4; i++)
        {
            SSD[i]=ptr[i];
            
        }
       ptr++;
       count++;
           
    
}

void display_ssd(char data[])
{
    for(int i=0; i<4; i++)
    {
        PORTA = PORTA & 0xF0;
        PORTD=data[i];
        PORTA = (PORTA & 0XF0) | (1u << i);
        for(int delay=500; delay--;);
    }
}



void main(void) {
    config();
    while(1)
    {
        update_ssd();
        for(int refresh = 0; refresh < 500; refresh++)
        {
            display_ssd(SSD);
        }
        
        
        
    }
    
    return;
}
