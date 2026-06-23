#include <WiFi.h>
#include "html510.h"
#include "my_web.h"   

#define LED_PIN  18   // GPIO 18 is used to connect the LED
#define LEDC_RES_BITS  12  // （1 << 12) - 1 = 4095
#define DUTY_MAX   ((1 << LEDC_RES_BITS) - 1)
#define FREQ_MIN   4
#define FREQ_MAX   25

const char* ssid = "ESP32-LAB4";   // come up with my own personal SSID and password
const char* password = "12345678";

HTML510Server h(80);   // port 80 is standard for websites
int currentFreq = 10;    // set the initial frequency

void handleRoot() { h.sendhtml(body); }  // return the entire page of HTML

void handleFreq() {
  int f = h.getVal();  // from "?val= " extract the number and store it in the variable f
  if (f < FREQ_MIN) f = FREQ_MIN;
  if (f > FREQ_MAX) f = FREQ_MAX;
  currentFreq = f;
  ledcAttach(LED_PIN, currentFreq, LEDC_RES_BITS); // setup a channel to output a square wave at a specific GPIO pin
                                                   // frequency that has a PWM resolution with resolution_bits
  h.sendplain("");   // confirm that the request has been processed
}

void handleDuty() {
  int percent = h.getVal();  // from "?val= " extract the number and store it in the variable percent
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  uint32_t duty = (uint32_t)percent * DUTY_MAX / 100;
  ledcWrite(LED_PIN, duty);  // set the PWM duty cycle of pin as a proportion of resolution_bits
  h.sendplain("");
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_AP);   // set Access Point Mode
  WiFi.softAP(ssid, password);  // start an access point with SSID and password
  Serial.print("ssid: "); Serial.println(ssid);
  Serial.print("Open: http://"); Serial.println(WiFi.softAPIP());

  ledcAttach(LED_PIN, currentFreq, LEDC_RES_BITS);  // attach a PWM generator to LED_PIN with the given frequency and resolution
  ledcWrite(LED_PIN, 0);  // set the initial duty cycle of pin to 0 

  h.begin();  // start the HTML510Server
  h.attachHandler("/ ",  handleRoot);
  h.attachHandler("/freq?val=",  handleFreq);  // process the requests from the browser and redirect the requests
  h.attachHandler("/duty?val=",  handleDuty);  // to the corresponding functions for processing

  Serial.println("HTTP server ready.");
}

void loop() {
  h.serve();  // receive every incoming HTTP request and invoke the corresponding function
}