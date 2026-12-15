/*
 * File:   main.c
 * Author: Dell
 *
 * Created on 20 November, 2026, 10:23 AM
 */


#include <xc.h>
#define sw0 0X0E
#define SW1 0X0D
#define SW2 0X0B
#define SW3 0X07
#define OFF 0X0F

  enum trigger 
  {
  EDGE,
  LEVEL
  };
void config()
{
    TRISB =  0X00; //CONFIGURED AS OUTPUT PORT
    TRISC = TRISC | 0X0F;//ALL 4 SWITCHES ARE CONFIGURED AS INPUT PORT
    PORTB = 0X00;  //ALL PORTB ARE IN LED OFF STATE
    
}
unsigned char read_digital_keypad(enum trigger t)
{
    static int previous_state=1;//all swithes are in released state;
    unsigned  char c_s = PORTC & 0X0F;
    
    if(t == EDGE)
    {
        if(c_s != OFF && previous_state==1 )
        {
            previous_state=0;//some key has been pressed;
            return (PORTC & 0X0F);
            
        }
        else if(c_s == OFF && previous_state==0)
        {
            previous_state=1;
        }
        
    }
    else if(t == LEVEL)
    {
        return (PORTC & 0X0F);
    }
    
    return 0x0F;
}
unsigned char  blink_left_to_right()
{
     
    while(1)
    {
       
    
        for(int j=0; j<=7; j++)
        {
            PORTB = PORTB | (1u << j);
            for(int delay=50000; delay--;);
            
        }
        
    
        
        for(int j=0; j<=7; j++)
        {
            PORTB = PORTB << 1;
            for(int delay=50000; delay--;);
        }
    
 
        unsigned char key = read_digital_keypad(EDGE);

        if(key != OFF)
        {
            return key;
        }
        
    }
    
   
         
}    
    
    

unsigned char   blink_right_to_left()
{
    
    while(1)
    {
      
    
        for(int j=7; j>=0; j--)
        {
            PORTB = PORTB | (1u << j);
            for(int delay=50000; delay--;);
            
        }
        
    
     
        for(int j=0; j<=7; j++)
        {
            PORTB = PORTB >> 1;
            for(int delay=50000; delay--;);
        }
   
        unsigned char key = read_digital_keypad(EDGE);

        if(key != OFF)
        {
            return key;
        }
    }    
}

unsigned char   blink_alternate_right_to_left()
{
    
    
    
        for(int j=3; j>=0; j--)
        {
            PORTB = PORTB | (1u << (2*j +1) );
             for(int delay=50000; delay--;);
        }
    
        for(int j=3; j>=0; j--)
        {
            PORTB = PORTB >> 2;
            for(int delay=50000; delay--;);
        }
   
        unsigned char key = read_digital_keypad(EDGE);

        
            return key;
        
    
         
    
    
    
}

unsigned char   blink_alternate_left_to_right()
{
     
     while(1)
    {
    
        for(int j=0; j<=3; j++)
        {
            PORTB = PORTB | (1u << (2*j +1) );
             for(int delay=50000; delay--;);
        }
   
        for(int j=3; j>=0; j--)
        {
            PORTB = PORTB << 2;
            for(int delay=50000; delay--;);
        }
   
        unsigned char key = blink_alternate_right_to_left();
    
       

        if(key != OFF)
        {
            return key;
        }
        
    
         
    }
   
}

unsigned char  blink_nibble()
{
    while(1)
    {
    PORTB = PORTB | 0X0F;
    for(int delay=50000; delay--;);
    PORTB = 0X00;
    for(int delay=50000; delay--;);
    PORTB = PORTB | 0XF0;
    for(int delay=50000; delay--;);
    PORTB = 0X00;
    for(int delay=50000; delay--;);
    unsigned char key = read_digital_keypad(EDGE);

    if(key != OFF)
    {
        return key;
    }
    
    }
   
    
    
    
    
}

void main(void) {
    config();
    
while(1)
{
        
    
    unsigned char key = read_digital_keypad(EDGE);
    
    switch(key)
    {
        case sw0:
            key = blink_left_to_right();
            break;
        case SW1:
            key = blink_right_to_left();
            break;
        case SW2:
            key = blink_alternate_left_to_right();
            break;
        case SW3:
            key = blink_nibble();
            break;
        case OFF: 
            break;
            
            
            
    }
    
}
    
    return;
}