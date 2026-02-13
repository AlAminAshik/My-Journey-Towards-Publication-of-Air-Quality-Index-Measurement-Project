/*
 Standalone Sketch to use with a Arduino UNO and a
 Sharp Optical Dust Sensor GP2Y1010AU0F
*/

int measurePin = A0; //Connect dust sensor to Arduino A0 pin
int ledPower = 2;   //Connect 3 led driver pins of dust sensor to Arduino D2
int measurePin2 = A1; //Connect dust sensor 2 to Arduino A1 pin
int ledPower2 = 3;   //Connect 3 led driver pins of dust sensor to Arduino D3
int MQ91 = A5;       //Connect mq9 to Arduino A5 pin
int MQ92 = A4;       //Connect mq9 to Arduino A4 pin
int MQ1351 = A2;       //Connect mq135 to Arduino A2 pin
int MQ1352 = A3;       //Connect mq135 to Arduino A3 pin

int samplingTime = 280;
int deltaTime = 40;
int sleepTime = 9680;

float voMeasured = 0;
float calcVoltage = 0;
float dustDensity = 0;
float voMeasured2 = 0;
float calcVoltage2 = 0;
float dustDensity2 = 0;


void setup(){
  Serial.begin(9600);
  pinMode(ledPower,OUTPUT);
  pinMode(ledPower2,OUTPUT);
  pinMode(MQ91, INPUT);
  pinMode(MQ92, INPUT);
  pinMode(MQ1351, INPUT);
  pinMode(MQ1352, INPUT);
}

void loop(){
//For dust sensors//
  digitalWrite(ledPower,LOW); // power on the LED
  digitalWrite(ledPower2,LOW); // power on the LED
  delayMicroseconds(samplingTime);

  voMeasured = analogRead(measurePin); // read the dust value
  voMeasured2 = analogRead(measurePin2); // read the dust value
  delayMicroseconds(deltaTime);
  digitalWrite(ledPower,HIGH); // turn the LED off
  digitalWrite(ledPower2,HIGH); // turn the LED off
  delayMicroseconds(sleepTime);

  // 0 - 5V mapped to 0 - 1023 integer values
  // recover voltage
  calcVoltage = voMeasured * (5.0 / 1024.0);
  calcVoltage2 = voMeasured2 * (5.0 / 1024.0);

  // linear eqaution taken from http://www.howmuchsnow.com/arduino/airquality/
  // Chris Nafis (c) 2012
  dustDensity = 170 * calcVoltage - 0.1;
  dustDensity2 = 170 * calcVoltage2 - 0.1;

//For Mq9 sensor//
  int MQ91Sensor = analogRead(MQ91);
  int MQ92Sensor = analogRead(MQ92);
  int MQ1351Sensor = analogRead(MQ1351);
  int MQ1352Sensor = analogRead(MQ1352);

// Output all//

  Serial.print(dustDensity); // unit: ug/m3
  Serial.print(" ");
  Serial.print(dustDensity2); // unit: ug/m3
  Serial.print(" ");
  Serial.print(MQ91Sensor);
  Serial.print(" ");
  Serial.print(MQ92Sensor);
  Serial.print(" ");
  Serial.print(MQ1351Sensor);
  Serial.print(" ");
  Serial.println(MQ1352Sensor);
  delay(1000);
  Serial.flush();
  
}
