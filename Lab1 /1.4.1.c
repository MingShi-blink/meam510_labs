/* Name: 1.4.1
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
    float duty_cycle=0;      // create a variable called duty_cycle,making the duty cycle 0%ON, 100%OFF
    
    set(DDRB,7);             // configure PB7 as an output, set DDRB |= (1<<7)
    set(TCCR0A,COM0A1);      // COM0A1=1 & COM0A0=0 → clear at OCR0A, set at 0xFF
    set(TCCR0A,WGM01);       // select wave generator mode, use the PWM function
    set(TCCR0A,WGM00);       // UP to 0xFF (8-bit), PWM mode
    set(TCCR0B,CS01);        // turn on clock source
    set(TCCR0B,CS00);        // change TCCR0B from the initialized value to get prescaler to /64
    
    int x=20;                // create a variable x for the delay function
    int y=70;                // create a variable y for the delay function

    while(;;){
      int i;                 // create a variable i to loop ten times to achieve the function of gradually brightening
      for(i=0;i<10;i++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle += 10;    // since it is cycled ten times, the brightness increases by ten percent each time
        _delay_ms(x);        // since it is cycled ten times, the time for increasing the brightness each time is 20ms(0.2s/10)
      }
       int j;                // create a variable j to loop ten times to achieve the function of gradually darkening
       for(j=0;j<10;j++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle -= 10;    // since it is cycled ten times, the brightness decreases by ten percent each time
        _delay_ms(y);        // since it is cycled ten times, the time for decreasing the brightness each time is 70ms(0.7s/10)
       }
       duty_cycle = 0;       // after each loop, set the duty_cycle to 0 and start the next loop, the LED will light up from dark
    }
    return 0;
}