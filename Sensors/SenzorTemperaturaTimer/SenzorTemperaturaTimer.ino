// Average temperature every second, skipping invalid readings
class Timer
{
    private:
      unsigned long startTime;
    public:
      Timer() { reset(); } 

      void reset() { startTime = millis(); }

      double seconds() { return ( millis() - startTime) /  1000.00; } 
};

Timer timer;
int termometru = 0;
const int N = 30;
float buffer[N];
int count = 0;
int read;

void setup() {
  Serial.begin(9600);
  timer = Timer();
}

float medie() {
  float suma = 0;
  for (int i = 0; i < count; i++) suma += buffer[i];
  return suma / count;
}

void resetBuffer()
{
  for(int i = 0; i < count; i++)
    buffer[i] = 0;
  count  = 0;
}

void loop() {

    read = analogRead(termometru);
  
    if (read <= 0 || read >= 1023) {
    return;  // sare peste citirile invalide
  }

    double tempK = log(10000.0 * ((1024.0 / read - 1)));
    tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
    float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
    float tempF = (tempC * 9.0)/ 5.0 + 32.0;

    if (count < N) {
      buffer[count] = tempC;
      count++;
    }

    if(timer.seconds() > 1)
    {
      Serial.println(medie());
      Serial.print(" C");
      Serial.println(" ");
      resetBuffer();
      timer.reset();
    }
   

}
