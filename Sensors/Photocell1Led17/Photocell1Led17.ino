// Turns an LED on when it gets dark
int pinSenzorLumina = 0;
int pinLed = 10;

void setup() {
  pinMode(pinLed, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  int reading = analogRead(pinSenzorLumina);
  float voltage = reading * 5.00 / 1023.0;
  
  if (reading < 512)       // too dark
    digitalWrite(pinLed, HIGH);
  else                    // enough light
    digitalWrite(pinLed, LOW);
  
  Serial.print(voltage);
  Serial.print(" ");
  Serial.print(reading);
  Serial.println(" ");
  delay(1000);
}