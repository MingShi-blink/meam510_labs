/* Name: 1.4.2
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
    set(TCCR0A,COM0A1);      // COM0A1=1 & COM0A0=0 → clear at OCR0A, set at 0xFF
    set(TCCR0A,WGM01);       // select wave generator mode, use the PWM function
    set(TCCR0A,WGM00);       // UP to 0xFF (8-bit), PWM mode
    set(TCCR0B,CS01);        // turn on clock source
    set(TCCR0B,CS00);        // change TCCR0B from the initialized value to get prescaler to /64
                  
    void heartbeat(int x){   // design a subroutine to emulate a heartbeat mode
                             // the variable x serves as the step size for calculating the delay duration.
      
      
        float duty_cycle = 0;  // create a variable called duty_cycle,making the duty cycle 0%ON, 100%OFF
      int i;                 // create a variable i to loop to achieve the function of gradually brightening and darkening
      for(i=0;i<10;i++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle += 10;    // since the LED requires 100% brightness, it loops ten times, with each loop increasing the brightness by 10%
        _delay_ms(x);        // since it is cycled ten times, the time for increasing the brightness each time is 10ms(0.1s/10)
      }
  
      for(i=0;i<10;i++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle -= 10;    // since the LED has 100% brightness, it loops ten times, with each loop decreasing the brightness by 10%
        _delay_ms(4*x);      // since it is cycled ten times, the time for decreasing the brightness each time is 40ms(0.4s/10)
      }
      for(i=0;i<5;i++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle += 10;    // since the LED only requires 50% brightness, it loops five times, with each loop increasing the brightness by 10%
        _delay_ms(2*x);      // since it is cycled five times, the time for increasing the brightness each time is 20ms(0.2s/10)
      }
      for(i=0;i<5;i++){
        OCR0A = duty_cycle/100 *255; // the brightness is controlled by duty cycle * 255
        duty_cycle -= 10;    // since the LED has 50% brightness, it loops five times, with each loop decreasing the brightness by 10%
        _delay_ms(8*x);      // since it is cycled five times, the time for decreasing the brightness each time is 80ms(0.8s/10)
      }

       duty_cycle = 0;       // after each loop, set the duty_cycle to 0 and start the next loop, the LED will light up from dark
       OCR0A = 0;
       _delay_ms(2000);      // wait for 2s and start the next cycle

    }

    while(1){
      heartbeat(10);         // call the heartbeat function
    }
   
    return 0;
}