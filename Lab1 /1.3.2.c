/* Name: 1.3.2
 * Author: Shuyiming Shi (Ming)
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"  // includes the resources included in the MEAM_general.h file
#define COMPAREVALUE 55556 // 4MHz/8/(4.5Hz*2)

int main(void)
{
 
    _clockdivide(2);         // set the clock speed to 16MHz/ (2^2)= 4MHz
    set_led(ON);	           // turn on the on board LED
    _delay_ms(1000);	       // wait 1000 ms when at 16MHz
    
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    set(TCCR3B,1);           // change TCCR3B from the initialized value to get prescaler to /8

    for(;;){
      if (TCNT3 > COMPAREVALUE){
        toggle(PORTB,7);     // switch PB7 output level
        TCNT3 = 0;           // reset the timer to 0
      }
    }
     
    return 0;
}

