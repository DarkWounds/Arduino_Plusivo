// Two LEDs blinking at different speeds, without delay()
class Timer {
  private:
    unsigned long startTime;

  public:
    Timer() {
      reset();
    }

    void reset() {
      startTime = millis();
    }

    unsigned long seconds() {
      return (millis() - startTime) / 1000;
    }
};

Timer timerG;
Timer timerW;

int ledG = 10;
int ledW = 11;

const int lightTime = 2;

void setup() {
  pinMode(ledG, OUTPUT);
  pinMode(ledW, OUTPUT);

  timerG.reset();
  timerW.reset();
}

void loop() {
  GreenLight();
  WhiteLight();
}

void GreenLight()
{
  switch(StateLight(lightTime, timerG))
  {
    case 0:
      digitalWrite(ledG, HIGH);
      break;

    case 1:
      digitalWrite(ledG, LOW);
      timerG.reset();
      break;
  }
}

void WhiteLight()
{
  int newLightTime = lightTime + 1;

  switch(StateLight(newLightTime, timerW))
  {
    case 0:
      digitalWrite(ledW, HIGH);
      break;

    case 1:
      digitalWrite(ledW, LOW);
      timerW.reset();
      break;
  }
}

int StateLight(int timerSeconds, Timer &time)
{
  unsigned long t = time.seconds();

  if(t > timerSeconds && t < 2 * timerSeconds)
    return 0;

  else if(t >= 2 * timerSeconds)
    return 1;

  return -1;
}
