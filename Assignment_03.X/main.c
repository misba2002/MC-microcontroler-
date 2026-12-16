#include <xc.h>

#define COUNT 12

unsigned char ssd[] =
{
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66,  // 4
    0x6D,  // 5
    0x7D,  // 6
    0x07,  // 7
    0x7F,  // 8
    0x6F,  // 9
    0x3F,  // 0
    0x00,  // blank
    0x00   // blank
};

unsigned char digit_select[] =
{
    0x01, 0x02, 0x04, 0x08
};

void delay(void)
{
    for(unsigned int i = 0; i < 100; i++)
    {
        for(unsigned int j = 0; j < 1000; j++);
    }
}

void main(void)
{
    TRISD = 0x00;
    TRISA = 0x00;

    unsigned char index = 0;

    while(1)
    {
        for(unsigned int refresh = 0; refresh < 100; refresh++)
        {
            for(unsigned char digit = 0; digit < 4; digit++)
            {
                PORTA = 0x00;

                if(index + digit < COUNT)
                    PORTD = ssd[index + digit];
                else
                    PORTD = 0x00;

                PORTA = digit_select[digit];

                delay();
            }
        }

        index++;

        if(index == COUNT)
            index = 0;
    }
}