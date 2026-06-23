/* Name: 1.2.4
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
    
    float duty_cycle = 0.8;  // create a variable called duty_cycle, making the duty cycle(0.0-1.0):80%ON, 20%OFF
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    
    for(;;){
      if (duty_cycle == 1.0){
        set(PORTB,7);        // when the duty cycle is 1.0, set PB7 high so the LED stays on continuously; 
                             // on the oscilloscope, the waveform remains at a high level
      }
      else if(duty_cycle == 0.0){
        clear(PORTB,7);      // when the duty cycle is 0.0, set PB7 low so the LED stays off continuously;
                             // on the oscilloscope, the waveform remains at a low level
      }
      else{
        set(PORTB,7);        // set PB7 to high level
        _delay_ms(1000 * duty_cycle);  // LED on-time: 1000ms * duty cycle
        clear(PORTB,7);      // set PB7 to low level
        _delay_ms(1000 * (1-duty_cycle));  // LED off-time: the remaining portion
      }

    }
     
    return 0;
}
