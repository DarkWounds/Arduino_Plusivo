// Two LEDs controlled by light, with moving average and hysteresis
const int PIN_FOTORESISTOR = 9;
const int PIN_LED1 = 11;
const int PIN_LED2 = 10;

const float LUX_PRAG_PORNIRE_V = 1.0;
const float LUX_PRAG_OPRIRE_V  = 1.5;

#define N 10
float buffer[N];
int idx = 0;
bool plin = false;
bool ledActiv = false;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED1, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  for (int i = 0; i < N; i++) buffer[i] = 0;
}

// umple bufferul cu prima citire reala
void initBuffer() {
  float prima = analogRead(PIN_FOTORESISTOR) * 5.0 / 1023.0;
  for (int i = 0; i < N; i++) buffer[i] = prima;
}

float medieGlisanta(float val) {
  buffer[idx] = val;
  idx = (idx + 1) % N;
  float suma = 0;
  for (int i = 0; i < N; i++) suma += buffer[i];
  return suma / N;
}

void loop() {
  float lux    = analogRead(PIN_FOTORESISTOR) * 5.0 / 1023.0;
  float medieL = medieGlisanta(lux);

  if (!ledActiv && medieL < LUX_PRAG_PORNIRE_V) {
    ledActiv = true;
    analogWrite(PIN_LED1, 0);
    analogWrite(PIN_LED2, 0);
  } else if (ledActiv && medieL > LUX_PRAG_OPRIRE_V) {
    ledActiv = false;
    analogWrite(PIN_LED1, 255);
    analogWrite(PIN_LED2, 255);
  }

  Serial.print("Lux="); Serial.print(medieL, 3);
  Serial.print("V  LED="); Serial.println(ledActiv ? "ON" : "OFF");

  delay(500);

  Serial.println(lux);
  delay(200);
}