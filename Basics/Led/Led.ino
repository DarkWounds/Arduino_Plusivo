// Blinks an LED once per second

const int LED = 10;
//the int variable "delayTime" stores the time (in milliseconds) between the
//1000 milliseconds = 1 second
const int delayTime = 1000;



void setup() {

  pinMode(LED, OUTPUT); 

}

void loop() {
  digitalWrite(LED, LOW);   
  delay(delayTime); 
  //the next two instructions are used to turn on the LED and wait for 1                 
  digitalWrite(LED, HIGH);  
  delay(delayTime);   

}

