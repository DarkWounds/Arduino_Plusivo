// Plays the C major scale on a passive buzzer
#include "pitches.h"
 
// notes in the melody:
int melody[] = {
  NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_C6};

int duration = 500;  
int buzzerPin = 10;
 
void setup() {
  
}
 
void loop() {  
  for (int thisNote = 0; thisNote < 8; thisNote++) {

    // pin8 output the voice, every scale is 0.5 sencond
    tone(buzzerPin, melody[thisNote], duration);
     
    // Output the voice after several minutes
    delay(duration * 2);
  }
   
  // restart after two seconds 
  delay(duration * 4);
}