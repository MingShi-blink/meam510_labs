/* Name: 3.1.3
 * Author: Shuyiming Shi(Ming Shi)
 * Copyright: <insert your copyright message here>
 * License: <insert your license reference here>
 */

#include "MEAM_general.h"    // includes the resources included in the MEAM_general.h file
#include "m_usb.h"
#define PRINTNUM(x) m_usb_tx_uint(x); m_usb_tx_char(10); m_usb_tx_char(13)

static inline void ADC_select_channel(uint8_t channel){
    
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

}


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

    } else {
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

    ADC_select_channel(channel); 

    set(ADCSRA, ADATE);   // set autotrigger
    set(ADCSRA, ADEN);    // enable ADC-
    set(ADCSRA, ADSC);    // start conversion-

}

static inline void ADC_scan(uint8_t channel_1, uint8_t channel_2, uint16_t *address_1, uint16_t *address_2){
   
    ADC_select_channel(channel_1); // select the first channel to read the first potentiometer
    while(!bit_is_set(ADCSRA, ADIF)){ } // wait for conversion to finish
        (void)ADC; // discard the first ADC reading to get a more stable result on the next read
        set(ADCSRA, ADIF); // clear the conversion complete flag
    
    while(!bit_is_set(ADCSRA, ADIF)){ } // wait for conversion to finish
        *address_1 = ADC; // write the second ADC value to the corresponding address, * is the pointer to read or write the value stored at that address
        set(ADCSRA, ADIF); // clear the conversion complete flag
   
    ADC_select_channel(channel_2); // select the second channel to read the second potentiometer
    while(!bit_is_set(ADCSRA, ADIF)){ } // wait for conversion to finish
        (void)ADC; 
        set(ADCSRA, ADIF); // clear the conversion complete flag
    
    while(!bit_is_set(ADCSRA, ADIF)){ } // wait for conversion to finish
        *address_2 = ADC;  
        set(ADCSRA, ADIF); // clear the conversion complete flag
    
}

static inline float map_counts_to_deg(uint16_t ADC_count,uint16_t ADC_min, uint16_t ADC_max,float angle_min, float angle_max){
    if (ADC_count <= ADC_min) return angle_min;  // if the ADC count is less than the minimum value, return the minimum angle          
    if (ADC_count >= ADC_max) return angle_max;  // if the ADC count is more than the maximum value, return the maximum angle         
    float t = (float)(ADC_count - ADC_min) / (float)(ADC_max - ADC_min); // convert the ADC count into a proportion to compute the angle
    return angle_min + t * (angle_max - angle_min);       

}


int main(void) {

    const uint8_t  potentiometer_1  = 7;    // potentiometer_1 -> ADC7 (PF7)
    const uint8_t  potentiometer_2  = 6;    // potentiometer_2 -> ADC6 (PF6)
    const uint16_t potentiometer_1_min = 204,   potentiometer_1_max = 831; // record the first potentiometer’s measurable maximum and minimum values during the first test
    const uint16_t potentiometer_2_min = 0,   potentiometer_2_max = 1023;  // record the second potentiometer’s measurable maximum and minimum values during the first test
    const float    angle_min  = 0.0f, angle_max  = 300.0f;  // the range of angles that a potentiometer can rotate
    
    m_usb_init();   // initialize USB communication
    ADC_setup(potentiometer_1);   // select the first channel

    set(DIDR0, potentiometer_2);
    clear(DDRF, potentiometer_2);
    clear(PORTF, potentiometer_2);
    
    for(;;){
        

        uint16_t ADC_1, ADC_2;
        ADC_scan(potentiometer_1, potentiometer_2, &ADC_1, &ADC_2); // & gets the address of a variable

        float angle_1 = map_counts_to_deg(ADC_1, potentiometer_1_min, potentiometer_1_max, angle_min, angle_max);
        float angle_2 = map_counts_to_deg(ADC_2, potentiometer_2_min, potentiometer_2_max, angle_min, angle_max);

        

        m_usb_tx_string("\rpotentiometer_1="); // carriage return
        m_usb_tx_uint(ADC_1); // print the ADC value from the ADC register to USB
        m_usb_tx_string(" (");
        m_usb_tx_int((int)angle_1); // print the angle corresponding to the ADC count
        m_usb_tx_string(" deg)     ");

        m_usb_tx_string("    potentiometer_2="); // carriage return
        m_usb_tx_uint(ADC_2); // print the ADC value from the ADC register to USB
        m_usb_tx_string(" (");
        m_usb_tx_int((int)angle_2); // print the angle corresponding to the ADC count
        m_usb_tx_string(" deg)");
        m_usb_tx_string("\r\n");
      

    }

    return 0;

}


