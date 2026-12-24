// Temperature and light read at the same time, printed every second
class Timer {
    private:
      unsigned long startTime;
    public:
      Timer() { reset(); }
      void reset() { startTime = millis(); }
      double seconds() { return (millis() - startTime) / 1000.00; }
};

Timer timer;
int termometru = 0;
int senzorLumina = 1;

const int N = 30;

float bufferTemp[N];
int cntTemp = 0;

float bufferLight[N];
int idxLight = 0;

void setup() {
  Serial.begin(9600);
  float prima = analogRead(senzorLumina) * 5.0 / 1023.0;
  for (int i = 0; i < N; i++) bufferLight[i] = prima;
}

float medie(float a[], int cnt) {
  float suma = 0;
  for (int i = 0; i < cnt; i++) suma += a[i];
  return suma / cnt;
}

float medieGlisanta(float v) {
  bufferLight[idxLight] = v;
  idxLight = (idxLight + 1) % N;
  float suma = 0;
  for (int i = 0; i < N; i++) suma += bufferLight[i];
  return suma / N;
}

void loop() {
  // Temperatura
  int read = analogRead(termometru);
  double tempK = log(10000.0 * ((1024.0 / read - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK)) * tempK);
  float tempC = tempK - 273.15;

  if (cntTemp < N) {
    bufferTemp[cntTemp] = tempC;
    cntTemp++;
  }

  // Lumina
  float volts = analogRead(senzorLumina) * 5.0 / 1023.0;
  float medL = medieGlisanta(volts);

  if (timer.seconds() > 1) {
    Serial.print("Temp: ");   Serial.println(medie(bufferTemp, cntTemp));
    Serial.print("Lumina: "); Serial.println(medL);
    cntTemp = 0;
    timer.reset();
  }
}