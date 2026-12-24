// Thermometer on a 4-digit display
//www.plusivo.com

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
 
const char SegData[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x40};
//                    0     1     2     3     4     5     6     7     8     9    -

void setup() {                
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

void loop() {
  char displayValue[5];

  int tempReading = analogRead(A0);
  double tempK = log(10000.0 * ((1024.0 / tempReading - 1)));
  tempK = 1 / (0.001129148 + (0.000234125 + (0.0000000876741 * tempK * tempK )) * tempK );  

  float tempC = tempK - 273.15; 
  float tempF = (tempC * 9.0)/ 5.0 + 32.0; 

  sprintf(displayValue,"%04d", (int) (tempC * 100));  
  Serial.println(displayValue);  
  
  for (int i = 0; i < 4; i++) {
    char c = displayValue[i];
    if (c >= '0' && c <= '9') {
      Value[i] = c - '0';
    } else {
      Value[i] = 10;
    }
  }

  delay(200);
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
      DisplayDigit(SegData[Value[1]] | 0x80);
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