/* Name: 2.1.1
 * Author: Shuyiming Shi
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"    // includes the resources included in the MEAM_general.h file
#include "m_usb.h"


int main(void)
{
    _clockdivide(0);         // set the clock speed to 16MHz
    set_led(ON);	           // turn on the on board LED
    _delay_ms(1000);	       // wait 1000 ms when at 16MHz
    m_usb_init();

    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    clear(PORTB,7);          // set the LED to the off position

    clear(DDRC,7);           // comfigure PC7 as an input
    set(PORTC,7);            // turn on internal pullup on PC7

    while(1){
      char press= bit_is_clear(PINC,7);   // The "Port Input Pins" - This register represents the state of pins configured as inputs
                                          // read the PC7 (pin 13) input, When pressed, the PC7 level is low
      
      if (press){
        set(PORTB,7);        // press the switch to light up the LED
      }
      else{
        clear(PORTB,7);      // if the switch is not pressed, the LED will not light up
      }

    }            
   
    return 0;

  }
