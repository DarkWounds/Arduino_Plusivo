// A button makes the LED flick on, off and on again, without delay()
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

Timer timeFlicking;

int led = 11;
int button = 10;
int stateFlicking = 0;
float flickDuration = 0.5;
bool startFlicking = false;

void setup() {

  pinMode(led, OUTPUT);
  pinMode(button, INPUT_PULLUP);
  digitalWrite(led, LOW);

}

void loop() {
  
  if(digitalRead(button) == LOW && !startFlicking) {
    startFlicking = true;
    timeFlicking.reset();
  }

  switch(StateFlicking()) {
    case 1:
      case 3:
        digitalWrite(led, HIGH);
        break;
    case 2:
        digitalWrite(led, LOW);
        break;
    default:
        digitalWrite(led, LOW);
        startFlicking = false;  
        break;   

  }

}

int StateFlicking() {

  double t = timeFlicking.seconds();

  if(t < flickDuration)
    return 1;
  else if(t < 2 * flickDuration)
    return 2;
  else if(t < 4 * flickDuration)
    return 3;
  return 0;

}