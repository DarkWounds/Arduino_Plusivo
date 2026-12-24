// Temperature on the display, and a motor that starts above 25 C
//www.plusivo.com

class Timer
{
    private:
      unsigned long startTimer;
    public:
      Timer() { reset(); }

      void reset() { startTimer = millis(); }

      double seconds() { return ( millis() - startTimer ) / 1000.00; }  
};

#define ENABLE 5
#define DIRA 3
#define DIRB 4

Timer time;
int temp = A0; //analog
int potentiometru = A1;
const int N = 30;
float bufferTemp[N];
int constTemp = 0;

float bufferRotativ[N];
int constR = 0;

#include "TimerOne.h"
 
const int Data=7;
const int Clock=8;
const int Latch=6;
 
const int SEG0=5;
const int SEG1=4;
const int SEG2=3;
const int SEG3=2;
 
int cc=0;
char Value[4];
 
const char SegData[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};
 

void setup() {      

  time = Timer();

  Serial.begin(9600);
  pinMode(Data, OUTPUT);
  pinMode(Clock, OUTPUT);
  pinMode(Latch, OUTPUT);  
  pinMode(SEG0, OUTPUT);  
  pinMode(SEG1, OUTPUT);  
  pinMode(SEG2, OUTPUT);
  pinMode(SEG3, OUTPUT);  
  
        cc=0;
        Timer1.initialize(5000);
        Timer1.attachInterrupt( timerIsr ); 
}

void rotatie(float t)
{
    bufferRotativ[constR++] = t;
    if(constR == N)
      constR = 0;
}

float medieRot()
{
    float suma = 0;
    for(int i = 0; i < N; i++)
      suma += bufferRotativ[i];
    return suma / N;
}

float medieSimpla()
{
  if(constTemp == 0) return 0;
    float suma = 0;
    for(int i = 0; i < constTemp; i++)
      suma += bufferTemp[i];
    return suma / constTemp;
}


void loop() {
  char displayValue[5];

 int read = analogRead(temp);

  double tempK = log(10000.0 * ((1024.0 / read - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );       //  Temp Kelvin
  float tempC = tempK - 273.15;            // Convert Kelvin to Celcius
  float tempF = (tempC * 9.0)/ 5.0 + 32.0; // Convert Celcius to Fahrenheit

  rotatie(tempC);

  if(constTemp < N)
  {
    bufferTemp[constTemp++] = tempC;
  }

  if(time.seconds() > 1)
  {

    int med = medieSimpla();
    sprintf(displayValue, "%04d", (int)(med * 100));
    Serial.println(med);
    constTemp = 0;
    time.reset();

    float medR = medieRot();

    if(medR > 25.00)
    {
        digitalWrite(DIRA,HIGH); 
        digitalWrite(DIRB,LOW);
        int speed = map(analogRead(potentiometru), 0, 1023, 0, 255);
        analogWrite(ENABLE,speed);
    }

    if(medR < 23.00 )
    {
        digitalWrite(DIRA,HIGH); 
        digitalWrite(DIRB,LOW);
        int speed = 0;
        analogWrite(ENABLE,speed);
    }
  
    Value[0]=displayValue[0] & 0x0F;  
    Value[1]=displayValue[1] & 0x0F;   
    Value[2]=displayValue[2] & 0x0F;
    Value[3]=displayValue[3] & 0x0F;  

  }
}

void DisplayDigit(char d)
{
  int i;
  
 for(i=0;i<8;i++)  
 {
	if((d & 0x80)==0x80)
	{
	  digitalWrite(Data,HIGH);
	}
	else
	{
	  digitalWrite(Data,LOW);
	}
	d=d<<1;
 
        digitalWrite(Clock,LOW);        
        digitalWrite(Clock,HIGH);
 } 
  digitalWrite(Latch,LOW);
  digitalWrite(Latch,HIGH);      
}

void timerIsr()
{
	cc++;
	if(cc==5)
	{cc=1;}
	Scanner();
	TCNT0=0xCC;
}

void Scanner()
{  
  switch (cc)  
  {
    case 1:
      digitalWrite(SEG3,HIGH);      
      DisplayDigit(SegData[Value[0]]);
      digitalWrite(SEG0,LOW);
    break;
    case 2:
      digitalWrite(SEG0,HIGH);
      DisplayDigit(SegData[Value[1]] | 0x80); //0x80 to turn on decimal point
      digitalWrite(SEG1,LOW);
    break;
    case 3:
      digitalWrite(SEG1,HIGH);
      DisplayDigit(SegData[Value[2]]);
      digitalWrite(SEG2,LOW);
    break;
    case 4:
      digitalWrite(SEG2,HIGH);    
      DisplayDigit(SegData[Value[3]]);
      digitalWrite(SEG3,LOW);      
    break;    
  }
}
