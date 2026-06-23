/* Name: 1.3.3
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
    float duty_cycle=80;      // create a variable called duty_cycle,making the duty cycle 80%ON, 20%OFF
    
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    set(TCCR0A,COM0A1);      // COM0A1=1 & COM0A0=0 , clear at OCR0A, set at 0xFF
    set(TCCR0A,WGM01);       // select wave generator mode, use the PWM function
    set(TCCR0A,WGM00);       // UP to 0xFF (8-bit), PWM mode
    set(TCCR0B,CS01);        // turn on clock source
    set(TCCR0B,CS00);        // change TCCR0B from the initialized value to get prescaler to /64
    OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
    
    while(1);
     
    return 0;
}
