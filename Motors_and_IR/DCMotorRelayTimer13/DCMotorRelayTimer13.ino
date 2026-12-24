// A button starts the motor for 2 seconds through a relay
class Timer
{
    private:
      unsigned long startTimer;
    public:
      Timer() { reset(); }

      void reset() { startTimer = millis(); }

      double seconds() { return (millis() - startTimer) / 1000.00; }
};

Timer timer;

int relay = 11;
int button = 10;
bool startMotor = false;

void setup() {
  pinMode(relay, OUTPUT); 
  pinMode(button, INPUT_PULLUP);
  timer = Timer();
}

void StartMotor()
{
    if(startMotor && timer.seconds() < 2)
    {
        digitalWrite(relay, LOW);
    }
    else 
    {
      startMotor = false;
      digitalWrite(relay, HIGH);
    }
}


void loop() {
  
  if(digitalRead(button) == LOW && !startMotor)
  {
    startMotor = true;
    timer.reset();
  }

  StartMotor();

}
