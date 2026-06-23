/* Name: 2.3.2 & 2.4.2
 * Author: Shuyiming Shi (Ming Shi)
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"    // includes the resources included in the MEAM_general.h file
#include "m_usb.h"
#define PRINTNUM(x) m_usb_tx_uint(x); m_usb_tx_char(10); m_usb_tx_char(13)

int main(void)
{
    _clockdivide(0);      // 16 MHz
    m_usb_init();
    _delay_ms(200);
    
    set(DDRB,6);         // configure PB6 as an output for red LED
    set(DDRB,7);         // configure PB7 as an output for green LED
    clear(PORTB,6);      // set PB6 low so the red LED stays off
    clear(PORTB,7);      // set PB7 low so the green LED stays off

    clear(DDRC,7);       // comfigure PC7 as an input
    clear(PORTC,7);      // turn off internal pullup on PC7

    
    TCCR3A = 0;
    TCCR3B = 0;
    TCNT3  = 0;
    set(TCCR3B, CS31);    // turn on clock scource
    set(TCCR3B, CS30);   // change TCCR3B from the initialized value to get prescaler to /64
    set(TIFR3,ICF3);     // clear flag

    while(!bit_is_set(TIFR3, ICF3)); // wait until the first falling edge
    uint16_t prev = ICR3; // record the time of the first edge
    set(TIFR3, ICF3);  // clear flag

    uint16_t overtime_tick = 50000; // overtime point: 0.2s (16MHz/64=250000, 1/250000=4us/tick, 0.2s/4us=50000)

    while (1) {

        while(!bit_is_set(TIFR3, ICF3)){   
            uint16_t wait_time = TCNT3 - prev;
            if (wait_time > overtime_tick){  // if the waiting time exceeds the overtime tick, then reset
                clear(PORTB,6);   
                clear(PORTB,7);           
                prev = TCNT3;  
            }
        }
        uint16_t now = ICR3; // record the time of current edge
        set(TIFR3, ICF3); // clear flag
    
        uint16_t tperiod = now - prev;
        
        if (tperiod >=11000 && tperiod <=11900){  // 1 / 22HZ = 45.45ms, 16MHz / 64= 250000, 1 / 250000 = 4us, 45.45ms/4us = 11362.5 count
                                                  // 11000count -> 22.7Hz , 11900count -> 21Hz
            set(PORTB,6); 
            clear(PORTB,7);
        
        }
        else if (tperiod >= 313 && tperiod <= 350) { // 1 / 770HZ = 1.3ms, 16MHz / 64= 250000, 1 / 250000 = 4us, 1.3ms/4us = 325 count
                                                     // 313count -> 800Hz, 350count -> 700Hz
            set(PORTB,7); 
            clear(PORTB,6);
          
        }
        else {
            clear(PORTB,6);
            clear(PORTB,7);
        }

        prev = now; // replace the value for the previous falling edge
        
    }

    return 0;
}