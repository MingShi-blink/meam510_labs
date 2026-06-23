#define ANALOG_PIN 4    // GPIO 4 is used to connect the potentiometer
#define LED_PIN  19    // GPIO 19 is used to connect the LED
#define LEDC_CHANNEL  0  // use first of 6 channels
#define LEDC_RESOLUTION_BITS  12  // （1 << 12) - 1 = 4095
#define LEDC_DUTY_MAX  ((1 << LEDC_RESOLUTION_BITS) - 1)
#define LEDC_FREQ_HZ  10  // PWM frequency (10Hz)
  
void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN,LEDC_FREQ_HZ,LEDC_RESOLUTION_BITS);  // setup a channel to output a square wave at a specific GPIO pin
                                                          // frequency that has a PWM resolution with resolution_bits
}

void loop() {
  uint32_t duty = map(analogRead(ANALOG_PIN), 0, 4095, 0, LEDC_DUTY_MAX); // convert ADC counts(0-4095) to the duty cycle count of PWM
  ledcWrite(LED_PIN, duty);  // set the PWM duty cycle of pin as a proportion of resolution_bits

}

