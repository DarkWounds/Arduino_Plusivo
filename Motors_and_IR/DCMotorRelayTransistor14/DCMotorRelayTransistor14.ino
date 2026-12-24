// IR remote: button 1 starts the motor, button 0 stops it
#include "IRremote.h"

int receiver = 11;   // IR receiver pin
int relay = 10;      // Motor relay pin

//Has some problems
IRrecv irrecv(receiver);
decode_results results;

// Define your buttons (replace with the exact codes from Serial)
#define Button_ON  0xFF30CF  // Button "1" → motor ON
#define Button_OFF 0xFF6897  // Button "0" → motor OFF

void setup() {

  Serial.begin(9600);
  pinMode(relay, OUTPUT);
  digitalWrite(relay, LOW);  // Motor OFF initially

  irrecv.enableIRIn();
  Serial.println("IR Motor Control Ready");
}

void loop() {

  if (irrecv.decode(&results)) {

    uint32_t code = results.value;

    // Ignore repeat signals
    if (code != 0xFFFFFFFF) {

      Serial.print("Received: ");
      Serial.println(code, HEX);

      switch(code) {
        case Button_ON:
          digitalWrite(relay, HIGH); // Motor ON
          Serial.println("Motor START");
          break;

        case Button_OFF:
          digitalWrite(relay, LOW);  // Motor OFF
          Serial.println("Motor STOP");
          break;

        default:
          Serial.println("Other button");
          break;
      }
    }

    irrecv.resume(); // Ready for next signal
  }
}
