// LEDs react to light, a transistor output reacts to temperature
class Timer
{
    private:
      unsigned long startTime;
    public:
      Timer() { reset(); }

      void reset() { startTime = millis(); } 

      double seconds() { return ( millis() - startTime) / 1000.00; } 
};

Timer time;

// temperatura
int temp = 0;
int trans = 10;
const int N = 40;
float bufferTemp[N];
int cntTemp = 0;
int medie;


// lumina
int photo = 1;
int leds = 9;
float bufferLight[N];
int cntLight = 0;
float medieL;
bool high = false;

void setup() {
  // temperatura
  pinMode(trans, OUTPUT);
  time = Timer();
  Serial.begin(9600);

  // lumina
  pinMode(leds, OUTPUT);
  time = Timer();
  float read = analogRead(1) * 5 / 1023.00;
  medieL = read;
  for(int i = 0; i < N; i++)
    bufferLight[i] = read;
  Serial.begin(9600);
}

float medieSimpla()
{
    float suma = 0;
    for(int i = 0; i < cntTemp; i++)
      suma += bufferTemp[i];
    suma /= cntTemp;
    return suma;
}

float medieRotatie()
{
  float suma = 0;
  for(int i = 0; i < N; i++)
    suma += bufferLight[i];
  return suma / N; 
}

void rotate()
{
    float read = analogRead(1) * 5 / 1023.00;
    bufferLight[cntLight++] = read;
    if(cntLight == N)
      cntLight = 0;
}


void loop() {

  int tempReading = analogRead(temp);
  // This is OK
  double tempK = log(10000.0 * ((1024.0 / tempReading - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
  float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
  float tempF = (tempC * 9.0)/ 5.0 + 32.0; // Convert Celcius to Fahrenheit
  
  if(cntTemp < N)
  {
    bufferTemp[cntTemp] = tempC;
    cntTemp++;
  }

  if(cntTemp == N)
    medie = medieSimpla();

  rotate();
  medieL = medieRotatie();

  if(time.seconds() > 2)
  {
    Serial.println(medieRotatie());
    Serial.println(medieSimpla());
    time.reset();
    cntTemp = 0;

    if(medieL < 1 && !high)
    {
      digitalWrite(leds, HIGH);
      high = true;
    }
    
    else if(medieL > 1.5 && high)
    {
      digitalWrite(leds, LOW);
      high = false;
    }
    
      if(medie < 24.00)
        digitalWrite(trans, HIGH);
      else if(medie > 26)
        digitalWrite(trans, LOW);  

    }
      
}
