// Prints the distance when something is closer than 50 cm
#include "SR04.h"
#define TRIG_PIN 10
#define ECHO_PIN 11

class Timer {
  private:
    unsigned long startTimer;
    
  public:
    Timer() {
      reset();
    }
    
    void reset() {
      startTimer = millis();
    }
    
    double seconds() {
      return (millis() - startTimer) / 1000.00;
    }

};

Timer timerDist;

SR04 sr04 = SR04(ECHO_PIN, TRIG_PIN);

long dist;
int distSeconds = 3;

void setup() {
  Serial.begin(9600);
  timerDist.reset();
}

void loop() {

  dist = sr04.Distance();

  if(timerDist.seconds() > 3) {

    if(dist < 50) {
    Serial.print(dist);
    Serial.println("cm");
    timerDist.reset();
    }

  }

}
