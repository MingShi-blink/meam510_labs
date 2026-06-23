#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid  = "TP-Link_8A8C";  // lab WiFi SSID
const char* password = "12488674";   // WiFi password
const int UDP_PORT = 2808;   // shared UDP port

IPAddress local_IP(192,168,1,168);         // my IP address
IPAddress partner_IP(192,168,1,210);       // partner's IP address

WiFiUDP udp;

const int potPin = 4;  // GPIO 4 is used to connect the potentiometer
const int ledPin = 1;  // GPIO 1 is used to connect the LED
const int LEDC_FREQ_HZ = 10;    // PWM frequency (10Hz)
const int LEDC_RES_BITS = 12;   // （1 << 12) - 1 = 4095
const int LEDC_MAX_DUTY = (1 << LEDC_RES_BITS) - 1;
const int ADC_THRESHOLD = 180;  // LED off threshold

void setup() {
  Serial.begin(115200);
  delay(500);
  ledcAttach(ledPin, LEDC_FREQ_HZ, LEDC_RES_BITS);  // setup a channel to output a square wave at a specific GPIO pin
                                                    // frequency that has a PWM resolution with resolution_bits
}

  WiFi.config(local_IP, IPAddress(192,168,1,1), IPAddress(255,255,255,0));  // set the static IP/gateway/subnet mask
  WiFi.begin(ssid, password);  // start connecting to the specified Wi-Fi

  while (WiFi.status() != WL_CONNECTED) {  // wait to connect to Wi-Fi
    delay(300);
    Serial.print(".");
  }
  udp.begin(UDP_PORT);   // bind the UDP port for parsePacket() reception.

}

void loop() {

  int potValue = analogRead(potPin);  // read potentiometer value
  int ledValue = map(potValue, 0, 4095, 0, LEDC_MAX_DUTY);  // convert ADC counts(0-4095) to the duty cycle count of PWM
  sendPotValue(ledValue);  // send the duty cycle value to the partner via UDP
  receiveAndSetLED();   // collect the duty cycle sent by the partner from UDP
  delay(100); 

}

void sendPotValue(int value) {
  uint8_t buffer[2];  // split the value into low bytes and high bytes
  buffer[0] = value & 0xFF;   // low bytes
  buffer[1] = (value >> 8) & 0xFF;   // high bytes

  udp.beginPacket(partner_IP, UDP_PORT);  // open a UDP package to send to partner
  udp.write(buffer, 2);   // add 2 bytes to this package
  udp.endPacket();   // send the entire UDP package
}

void receiveAndSetLED() {
  int packetSize = udp.parsePacket();  // checks whether a UDP datagram has arrived.
  if (packetSize >= 2) {  // only proceed if the packet has at least 2 bytes
    uint8_t buffer[2];
    udp.read(buffer, 2);  // reads 2 bytes from the incoming packet into buffer
    int receivedValue = buffer[0] + (buffer[1] << 8);   // rebuilds a 16-bit integer
    receivedValue = constrain(receivedValue, 0, LEDC_MAX_DUTY);   // constrain the valid range

    if (receivedValue < 230) {
      ledcWrite(ledPin, 0);  // values below 230 turn the LED off
    } else {   
      ledcWrite(ledPin, receivedValue);  // otherwise the LED brightness is set to receivedValue
    }
  }
}