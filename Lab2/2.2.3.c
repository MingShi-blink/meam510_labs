/* Name: 2.2.3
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


    while(1){

      if (bit_is_set(PINC,7)){  // when the light is weak, the output of the sensing circuit is high(PC7 = 1)
                                // let the LED turns on
        set(PORTB,7);
      }
      else{                     // When the light is strong, the output of the sensing circuit is low(PC7 = 0)
                                // let the LED turns off
        clear(PORTB,7);
      }

    }  
   
    return 0;

  }