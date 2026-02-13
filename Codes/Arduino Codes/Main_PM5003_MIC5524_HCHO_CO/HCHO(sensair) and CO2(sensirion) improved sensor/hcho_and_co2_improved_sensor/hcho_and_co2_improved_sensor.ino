//for hcho
#include <Arduino.h>
#include <SensirionI2CSfa3x.h>
#include <Wire.h>
SensirionI2CSfa3x sfa3x;


//for co2
#include "SoftwareSerial.h"
SoftwareSerial K_30_Serial(12, 13);  //Sets up a virtual serial port
//Using pin 12 for Rx and pin 13 for Tx

byte readCO2[] = { 0xFE, 0X44, 0X00, 0X08, 0X02, 0X9F, 0X25 };  //Command packet to read Co2(see app note)
byte response[] = { 0, 0, 0, 0, 0, 0, 0 };  //create an array to store the response
//multiplier for value. default is 1. set to 3 for K-30 3% and 10 for K-33ICB 
int valMultiplier = 1; //value must be one for K30
int preval;  //variable for co2 value buffer

void setup(){

    Serial.begin(115200);
    while (!Serial) {
        delay(100);
    }

//for hcho
    Wire.begin();
    uint16_t error;
    char errorMessage[256];
    sfa3x.begin(Wire);
    // Start Measurement
    error = sfa3x.startContinuousMeasurement();


  //for co2
    K_30_Serial.begin(9600);  //Opens the virtual serial port with a baud of 9600 
}



void loop(){
//for hcho
    uint16_t error;
    char errorMessage[256];
    int16_t hcho;
    int16_t humidity;
    int16_t temperature;
    error = sfa3x.readMeasuredValues(hcho, humidity, temperature);
    if (error) { //for hcho
        Serial.print("Error trying to execute readMeasuredValues(): ");
        errorToString(error, errorMessage, 256);
        Serial.println(errorMessage);
    }
    else {
      //for co2
      sendRequest(readCO2);
      int valCO2 = getValue(response);
      if(valCO2 <= 10000 && valCO2 > 0){    //if value is withing range
        //Serial.print(" Co2_ppm = ");
        //Serial.print("Hcho:");
        Serial.print(hcho / 5.0);
        Serial.print(" ");
        //Serial.print("Humidity:");
        Serial.print(humidity / 100.0);
        Serial.print(" ");
        //Serial.print("Temperature:");
        Serial.print(temperature / 200.0);
        Serial.print(" ");
        Serial.println(valCO2);
      }
      else{
        //Serial.print(" Co2ppm = ");
        //Serial.print("Hcho:");
        Serial.print(hcho / 5.0);
        Serial.print(" ");
        //Serial.print("Humidity:");
        Serial.print(humidity / 100.0);
        Serial.print(" ");
        //Serial.print("Temperature:");
        Serial.print(temperature / 200.0);
        Serial.print(" ");
        Serial.println(preval);
        valCO2 = preval;
      }
      preval = valCO2;
    }

  delay(1500);
}



//for co2
void sendRequest(byte packet[]) {

  while (!K_30_Serial.available()){  //keep sending request until we start toget a response 
      K_30_Serial.write(readCO2, 7);
      delay(50);
    }
  int timeout = 0;                     //set a timeout counter
  while (K_30_Serial.available() < 7)  //Wait to get a 7 byte response
  {
    timeout++;
    if (timeout > 10)  //if it takes too long there was probably an error
    {
      while (K_30_Serial.available())  //flush whatever we have
        K_30_Serial.read();
      break;  //exit and try again
    }
    delay(50);
  }
  for (int i = 0; i < 7; i++) {
    response[i] = K_30_Serial.read();
  }
}
//for co2
unsigned long getValue(byte packet[]) {
  int high = packet[3];                  //high byte for value is 4th byte in packet in the packet 
  int low = packet[4];            //low byte for value is 5th byte in the packet
  unsigned long val = high * 256 + low;  //Combine high byte and low byte with this formula to get value 
  return val * valMultiplier;
}









