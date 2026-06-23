/* Name: 2.1.3
 * Author: Shuyiming Shi
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"    // includes the resources included in the MEAM_general.h file
#include "m_usb.h"
#define PRINTNUM(x) m_usb_tx_uint(x); m_usb_tx_char(10); m_usb_tx_char(13)

int main(void)
{
    _clockdivide(0);         // set the clock speed to 16MHz
    set_led(ON);	           // turn on the on board LED
    _delay_ms(1000);	       // wait 1000 ms when at 16MHz
    m_usb_init();

    
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    clear(PORTB,7);          // set the LED to the off position

    clear(DDRC,7);           // comfigure PC7 as an input
    clear(PORTC,7);            // turn off internal pullup on PC7

    TCCR3B=0;
    TCCR3A=0;
    TCNT3=0;
    set(TCCR3B,CS32);        // turn on clock source
    set(TCCR3B,CS30);        // change TCCR3B from the initialized value to get prescaler to /1024

    clear(TCCR3B, ICES3);    // ICES3=0, store timer value on falling edge
    set(TIFR3, ICF3);        // clear flag
    int time_pre = 0;        // define the time stamp of the previous press
    int have_time = 0;       // define the first reading


    while(1){

      while(bit_is_set(PINC,7)){   // keep waiting until PC7 goes low
        _delay_ms(20);             // every 20 ms, read the pin again
        if(bit_is_set(PINC,7)) {   // as soon as a read returns low, the code exits the while loop
          continue;
        }
      }

      if (bit_is_set(TIFR3, ICF3)) {
            int time_now = ICR3;    // record the current time stamp
            set(TIFR3, ICF3);       // clear flag , get ready for the next reading

            if (have_time) {        // if it's not the first time to read, then keep going
                int tperiod = time_now - time_pre;   // calculate the ticks
                int transition  = tperiod * 64;      // calculate the time period, 64 us = 1 / (16MHz / 1024)
                m_usb_tx_string("IC time=");
                m_usb_tx_uint(transition);
                m_usb_tx_string(" (us)\r\n");
            }
            time_pre = time_now;
            have_time = 1;
      }

      while(bit_is_clear(PINC,7)){   // keep waiting until PC7 goes high
        _delay_ms(20);               // every 20 ms, read the pin again
        if(bit_is_clear(PINC,7)) {   // as soon as a read returns high, the code exists the while loop
          continue;
        }
      }
    }  

    _delay_ms(1000);
    
    return 0;

  }