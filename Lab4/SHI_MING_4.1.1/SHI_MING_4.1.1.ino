#define SWITCH_PIN 5    // GPIO 5 is used to connect the switch
#define LED_PIN  18    // GPIO 18 is used to connect the LED

void setup() {
  pinMode(SWITCH_PIN, INPUT_PULLUP);  // set the pin of switch to output and turn on the internal pull-up resistor
  pinMode(LED_PIN, OUTPUT);  // the pin of LED to input
}

void loop() {
  int buttonState = digitalRead(SWITCH_PIN);  // returns the state of digital pin as HIGH or LOW
  if (buttonState == LOW) {  // when the switch is pressed, the LED lights up (high level)
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);  // otherwise, the LED turns off (low level)
  }
}