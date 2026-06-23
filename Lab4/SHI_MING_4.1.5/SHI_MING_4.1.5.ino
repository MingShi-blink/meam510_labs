#include <WiFi.h>
#include <pgmspace.h>  
#include "html510.h"
#include "my_web.h"   

HTML510Server h(80);  // port 80 is standard for websites

#define PWM_PIN  10  // GPIO 10 is used to connect 1,2 EN on SN754410
#define IN1_PIN  7   // GPIO 7 is used to connect 1A on SN754410
#define IN2_PIN  6   // GPIO 6 is used to connect 2A EN on SN754410
#define ENCODER_PIN  4   // GPIO 4 is used to connect photointerrupter 

#define PWM_FREQ  2000  // 2 kHz 
#define PWM_RE  12   // （1 << 12) - 1 = 4095
#define DUTY_MAX  ((1U << PWM_RES) - 1)

#define MIN_DUTY_PCT 18   // make sure that the "low speed" command can still make the motor truly rotate
#define KICK_MS  200  // when reversing or starting, give the motor a short impact with a 100% duty cycle to ensure a smooth start
#define BRAKE_MS  80   // reversing brake stop duration

const char* ssid = "ESP32_Motor_LAB4";  // come up with my own personal SSID and password
const char* password  = "12345678";

volatile int curSpeed = 0;   // set the current speed
volatile int curDir   = 1;   // set the current direction
volatile long encCount = 0;  // set the initial count value

static inline void applyDir(int d){
  digitalWrite(IN1_PIN, d ? HIGH : LOW);  // when d=1（forward）, IN1=HIGH and IN2=LOW
  digitalWrite(IN2_PIN, d ? LOW  : HIGH); // when d=0（reverse）, IN1=LOW and IN2=HIGH
}

static inline void applySpeed(int sp){
  sp = constrain(sp, 0, 100);  // constrain the valid range
  int eff = sp;
  if (sp > 0 && sp < MIN_DUTY_PCT) eff = MIN_DUTY_PCT;  // when the given speed sp is within the range of (0, MIN_DUTY_PCT), 
                                                        // increase it to MIN_DUTY_PCT to prevent the motor from not rotating
  uint32_t duty = (uint32_t)eff * DUTY_MAX / 100;
  ledcWrite(PWM_PIN, duty);  // map the percentage speed from 0 to 100 to the LEDC duty cycle
}

void IRAM_ATTR encoderISR(){   // whenever the photointerrupter detects a black and white slit 
                               // passing by (generating a rising or falling edge), the ESP32 will trigger an interrupt
  if (curDir) encCount++;   // when the motor rotates forward, the cumulative pulse count increases by one
  else  encCount--;   // when the motor rotates in reverse, the cumulative pulse count decreases by one
}

void handleRoot(){
  h.sendhtml(String(FPSTR(body)));   // fetch HTML from PROGMEM (FPSTR) and send to client
}

void handleSpeed(){
  int v = h.getVal();  // from "?val= " extract the number and store it in the variable v
  v = constrain(v, 0, 100);   // constrain the valid range
  curSpeed = v;    // store as the current requested speed
  applySpeed(curSpeed);   // set the motor speed to the currently requested percentage
  Serial.printf("[HTTP] speed=%d%% (eff>=%d%%) count=%ld\n",
                v, (v>0 ? max(v, MIN_DUTY_PCT) : 0), encCount);
  h.sendplain(String(""));   // confirm that the request has been processed
}

void handleDir(){
  int d = h.getVal();  // from "?val= " extract the number and store it in the variable d
  d = d ? 1 : 0;   // any non-zero becomes 1, zero stays 0
  if (d != curDir){  // if the direction changes
    Serial.printf("[HTTP] dir %d -> %d (brake+kick)\n", curDir, d);
    
    ledcWrite(PWM_PIN, 0);  // set PWM duty to 0% (no drive)
    digitalWrite(IN1_PIN, LOW);  // set IN1_PIN low
    digitalWrite(IN2_PIN, LOW);  // set IN2_PIN low
    delay(BRAKE_MS);

    applyDir(d);  // set H-bridge direction (1=forward, 0=reverse)
    ledcWrite(PWM_PIN, DUTY_MAX);  // drive 100% duty on the PWM pin
    delay(KICK_MS); 

     applySpeed(curSpeed);  // set the motor speed to the currently requested percentage
     curDir = d;
  } else {   // if the direction remains unchanged
    Serial.printf("[HTTP] dir(no change)=%d\n", d);
  }
  h.sendplain(String(""));   // confirm that the request has been processed
}

void setup(){
  Serial.begin(115200);
  delay(50);
  Serial.println("\n[Boot] ESP32-C3 Motor+Encoder (LilyGO T-Display)");

  pinMode(IN1_PIN, OUTPUT);  // set IN1_PIN as the output
  pinMode(IN2_PIN, OUTPUT);  // set IN2_PIN as the output
  applyDir(curDir);  // set the initial direstion(forward)

  ledcAttach(PWM_PIN, PWM_FREQ, PWM_RES); // setup a channel to output a square wave at a specific GPIO
                                          // pin frequency that has a PWM resolution with resolution_bits
  applySpeed(0);    // set the initial speed 0

  pinMode(ENCODER_PIN, INPUT_PULLUP);   // set the encoder signal pin to input and turn on the internal pull-up resistor
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), encoderISR, FALLING);   // when the encoder signal pin changes from HIGH to 
                                                                              // LOW, immediately call encoderISR()

  WiFi.softAP(ssid, password);   // start an access point with SSID and password
  IPAddress ip = WiFi.softAPIP();
  Serial.print("[WiFi] AP IP: "); Serial.println(ip);
  Serial.println("[Hint] Open http://" + ip.toString() + "/");

  h.begin();   // start the HTML510Server
  h.attachHandler("/", handleRoot);
  h.attachHandler("/speed?val=", handleSpeed);   // process the requests from the browser and redirect the requests
  h.attachHandler("/dir?val=", handleDir);       // to the corresponding functions for processing

  Serial.println("[SelfTest] 100% for 0.8s");    // start power-on self-test
  ledcWrite(PWM_PIN, DUTY_MAX);   // set the PWM duty cycle to the maximum
  delay(800); 
  ledcWrite(PWM_PIN, 0);   // turn off PWM
  Serial.println("[SelfTest] done");  // end the power-on self-test
}

void loop(){
  h.serve();  // receive every incoming HTTP request and invoke the corresponding function

  static unsigned long t = 0;  // store the last print time in the variable t
  if (millis() - t > 500){   // if 500 milliseconds have passed since the last time
    t = millis();            // update the last print time
    Serial.printf("Dir=%d Speed=%d%% Count=%ld\n", curDir, curSpeed, encCount);
  }
}