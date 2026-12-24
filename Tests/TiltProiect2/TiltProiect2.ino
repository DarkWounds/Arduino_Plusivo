// Averages a tilt switch and prints tilted or stationary every second
class Timer
{
    private:
      unsigned long startTimer;
    public:
      Timer() { reset(); }

      void reset() { startTimer = millis(); }

      double seconds() { return ( millis() - startTimer ) / 1000.00; }
};

Timer time;
int ballSwitchPin = 10;
const int N = 30;
float bufferTilt[N];
int cnt = 0;

float medieSimpla()
{
    if(cnt == 0) return 0;
    float suma = 0;
     for(int i = 0; i < cnt; i++)
        suma += bufferTilt[i];
    return suma / cnt;
}

void setup() {
  Serial.begin(9600);
  pinMode(ballSwitchPin, INPUT_PULLUP); // senzorul e intrare, cu rezistenta de pull-up interna
  time = Timer();
}

void loop() {

  if(cnt < N)
  {
    if(digitalRead(ballSwitchPin) == HIGH)
      bufferTilt[cnt++] = 1;
    else bufferTilt[cnt++] = 0;
  }

  if(time.seconds() > 1)
  {
      if(medieSimpla() > 0.5)
        Serial.println("tilted");
      else Serial.println("stationary");

      time.reset();
      cnt = 0;
  }  

}
