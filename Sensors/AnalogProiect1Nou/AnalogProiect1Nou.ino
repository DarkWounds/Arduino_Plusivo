// Reads a thermistor and prints the average temperature every second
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
int temp = 0; //analog
const int N = 30;
float bufferTemp[N];
int constTemp = 0;

void setup() {  
  time = Timer();
  Serial.begin(9600);
}

float medieSimpla()
{
    float suma = 0;
    for(int i = 0; i < constTemp; i++)
      suma += bufferTemp[i];
    return suma / constTemp;
}

void loop() {
  
  int read = analogRead(temp);

  double tempK = log(10000.0 * ((1024.0 / read - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
  float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
  float tempF = (tempC * 9.0)/ 5.0 + 32.0; // Convert Celcius to Fahrenheit

  if(constTemp < N)
  {
    bufferTemp[constTemp++] = tempC;
  }

  if(time.seconds() > 1)
  {

      Serial.println(medieSimpla());
      constTemp = 0;
      time.reset();

  }

}
