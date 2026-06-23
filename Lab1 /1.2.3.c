/* Name: 1.2.3
 * Author: Shuyiming Shi (Ming)
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file

int main(void)
{
    _clockdivide(0);         // set the clock speed to 16MHz
    set_led(ON);	           // turn on the on board LED
    _delay_ms(1000);	       // wait 1000 ms when at 16MHz
    
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    
    for(;;){
      toggle(PORTB,7);       // switch PB7 output level (high to low), toggle PORTB ^= (1<<7)
      _delay_ms(1000);       // wait 1s
    
    }
     
    return 0;
}
