// Prints the state of a tilt switch every 2 seconds
class Timer {
  private:
    unsigned long startTimer;
  public:
    Timer() {
      reset();
    }
    
    void reset() {
      startTimer = millis();
    }
    
    double seconds() {
      return (millis() - startTimer) / 1000.00;
    }

};

Timer timerTilt;
const int ballSwitchPin = 10;
unsigned long lastPrint = 0;

void setup() {

  Serial.begin(9600); // pornim consola
  pinMode(ballSwitchPin, INPUT);
  digitalWrite(ballSwitchPin, HIGH); // INPUT_PULLUP
  timerTilt.reset();

}

void loop() {
  
  if(timerTilt.seconds() >= 2) {

    int digitalVal = digitalRead(ballSwitchPin);

    if (digitalVal == HIGH)
      Serial.println("true"); // inclinat
    else Serial.println("false"); // nu e inclinat

    timerTilt.reset();
  }
}