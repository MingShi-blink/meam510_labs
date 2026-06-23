/* Name: 3.1.2
 * Author: Shuyiming Shi (Ming Shi)
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"    // includes the resources included in the MEAM_general.h file
#include "m_usb.h"
#define PRINTNUM(x) m_usb_tx_uint(x); m_usb_tx_char(10); m_usb_tx_char(13)

static inline void ADC_setup(uint8_t channel){

    clear(ADMUX, REFS1);  // set Vcc as reference voltage
    set(ADMUX, REFS0);

    set(ADCSRA, ADPS2);   // set ADC prescaler to /128 125khz
    set(ADCSRA, ADPS1);
    set(ADCSRA, ADPS0);

    if (channel <= 7) {
        set(DIDR0, channel);    // disable digital input for selected channel
        clear(DDRF, channel);   // configure the selected channel as an input
        clear(PORTF, channel);  // turn off internal pullup

    } 
    else {
        set(DIDR2, channel - 8);
        if(channel==8){
            clear(DDRD,4);  
            clear(PORTD,4);
        }
        else if(channel==9){
            clear(DDRD,6);  
            clear(PORTD,6);
        }
        else if(channel==10){
            clear(DDRD,7);  
            clear(PORTD,7);
        }
        else if(channel==11){
            clear(DDRB,4);  
            clear(PORTB,4);
        }
        else if(channel==12){
            clear(DDRB,5);  
            clear(PORTB,5);
        }
        else if(channel==13){
            clear(DDRB,6);  
            clear(PORTB,6);
        }

    }

    if (channel >= 8){    
        set(ADCSRB, MUX5);     // when ADC8-13 is selected as the channel, ADCSRB:MUX5 is 1
    }
    else {                      
        clear(ADCSRB, MUX5);   // when ADC0-7 is selected as the channel, ADCSRB:MUX5 is 0
    }

    clear(ADMUX, MUX2);        // clear the other bits first
    clear(ADMUX, MUX1);
    clear(ADMUX, MUX0);

    if (channel & 0x01) set(ADMUX, MUX0);   // convert the channel number to binary, perform a bitwise AND with 0x01 (binary 0001),
                                            // and set the corresponding bit to 1 if the AND result is non-zero
    if (channel & 0x02) set(ADMUX, MUX1);   // then perform a bitwise AND with 0x02 (binary 0010) and set the corresponding bit to 1 if the AND result is non-zero
    if (channel & 0x04) set(ADMUX, MUX2);   // then perform a bitwise AND with 0x04 (binary 0100) and set the corresponding bit to 1 if the AND result is non-zero

    set(ADCSRA, ADATE);   // set autotrigger
    set(ADCSRA, ADEN);    // enable ADC-
    set(ADCSRA, ADSC);    // start conversion-

}


int main(void) {
    
    m_usb_init();   // initialize USB communication
    ADC_setup(6);   // select the channel

    for(;;){

        if(bit_is_set(ADCSRA,ADIF)){     // wait for conversion to finish
            set(ADCSRA,ADIF);            // clear the conversion complete flag

            m_usb_tx_string("\rADC=");   // carriage return
            m_usb_tx_uint(ADC);          // print the ADC value from the ADC register to USB

        }
    }

    return 0;

}

