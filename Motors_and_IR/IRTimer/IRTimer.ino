// Prints which button was pressed on the IR remote
class Timer
{
  private:
    unsigned long startTimer;
  public:
    Timer() { reset(); }

    void reset() { startTimer = millis(); }

    double seconds() { 
      return (millis() - startTimer) / 1000.0;
    }
};

#include "IRremote.h"

Timer timer;
int receiver = 11;

/*-----( Declare objects )-----*/
IRrecv irrecv(receiver);
decode_results results;

/*-----( Function )-----*/
void translateIR()
{
  if (results.value == 0xFFFFFFFF) return;

  switch(results.value)
  {
    case 0xFFA25D: Serial.println("CH-"); break;
    case 0xFFE21D: Serial.println("CH+"); break;
    case 0xFF629D: Serial.println("CH"); break;
    case 0xFF22DD: Serial.println("FAST BACK"); break;
    case 0xFF02FD: Serial.println("FAST FORWARD"); break;
    case 0xFFC23D: Serial.println("PAUSE"); break;
    case 0xFFE01F: Serial.println("VOL-"); break;
    case 0xFFA857: Serial.println("VOL+"); break;
    case 0xFF906F: Serial.println("EQ"); break;
    case 0xFF9867: Serial.println("100+"); break;
    case 0xFFB04F: Serial.println("200+"); break;
    case 0xFF6897: Serial.println("0"); break;
    case 0xFF30CF: Serial.println("1"); break;
    case 0xFF18E7: Serial.println("2"); break;
    case 0xFF7A85: Serial.println("3"); break;
    case 0xFF10EF: Serial.println("4"); break;
    case 0xFF38C7: Serial.println("5"); break;
    case 0xFF5AA5: Serial.println("6"); break;
    case 0xFF42BD: Serial.println("7"); break;
    case 0xFF4AB5: Serial.println("8"); break;
    case 0xFF52AD: Serial.println("9"); break;

    default:
      Serial.println("other button");
  }
}

/*----( SETUP )----*/
void setup()
{
  Serial.begin(9600);
  Serial.println("IR Receiver Button Decode");

  irrecv.enableIRIn();
  timer = Timer();
}

/*----( LOOP )----*/
void loop()
{
  if (irrecv.decode(&results))
  {
    // ⏱️ Timer filter (prevents spam / double reads)
    if (timer.seconds() > 0.5)
    {
      translateIR();
      timer.reset();
    }

    irrecv.resume();
  }
}
