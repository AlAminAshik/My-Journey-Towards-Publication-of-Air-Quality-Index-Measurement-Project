#include <Servo.h>  // add servo library

Servo myservo;  // create servo object to control a servo

int val = 30;    // initial angle for servo

void setup() {
  myservo.attach(9);  // attaches the servo on pin 9 to the servo object
  pinMode(10, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  int button = digitalRead(10);   //read the relay
  if(button == LOW){              //if button is pressed
  myservo.write(val);             // sets the servo position
  delay(250);
  val = 90;                       //change the value of angle to cancel repetitive press
  }
  else{
  myservo.write(90);              //if button not pressed
  delay(100);
  val = 30;                       //restore the value of angle
  }
  //Serial.println(val);
  delay(20);                           // waits for the servo to get there
}
