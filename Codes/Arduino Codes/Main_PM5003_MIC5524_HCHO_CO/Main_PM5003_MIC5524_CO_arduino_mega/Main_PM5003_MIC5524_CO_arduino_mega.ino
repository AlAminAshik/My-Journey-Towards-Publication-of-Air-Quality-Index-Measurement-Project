
/*
Connect Pin 4(RX) of PM5003 to arduino mega pin 12
Connect Pin 5(TX) of PM5003 to arduino mega pin 11

connect Pin A0 of MICS5524 to arduino pin A1
connect Pin A0 of MQ7      to arduino pin A0

Connect arduino uno pin 1(TX) to arduino mega pin 19(RX1) for HCHO & CO2
*/

int x = 0;
String dataa;

//For PM5003
#include "SoftwareSerial.h"
#include "PMS.h"
SoftwareSerial pmSerial(11, 12); // RX, TX PM5003
PMS pms(pmSerial);
PMS::DATA data;

//For keystudio mq7
int CO_val = 0;

//For mics5524
int reading = 0;



void setup() {
    
Serial.begin(9600);
     
//For PM5003
  pmSerial.begin(9600);
  
//For HCHO and CO2
  Serial1.begin(115200);


}

void loop() {
/////////////////all outputs including PM5003/////////////

    if(pms.read(data)>0)
    {
      //for PM5003
      String PM1_0 = (String(data.PM_AE_UG_1_0));

      String PM2_5 =  (String(data.PM_AE_UG_2_5));

      String PM10_0 = (String(data.PM_AE_UG_10_0));

    // For HCHO and CO2 part 1

     while(Serial1.available()>0){            //as long as buffer contains any data this loop continues
       //static char message[max_message_length];//create array to store the received data
       //static unsigned int message_pos = 0;   //cursor position on the incoming data, inital position is 0

      dataa = Serial1.readStringUntil('\n');       //read the first characted/number in the serial buffer
      }
      int data_length = dataa.length(); //usual value is around 22
      //Serial.println(data_length); 
      
      if(data_length > 15){   //error occurs when less than 10 value is sent by UNO so that error data is filtered
      //For keystudio mq7
      CO_val = analogRead(A0);
      //For mics5524
      reading = analogRead(A1);

    // all outputs
      Serial.print(PM1_0);
      Serial.print(" ");
      Serial.print(PM2_5);
      Serial.print(" ");
      Serial.print(PM10_0);
      Serial.print(" ");

      Serial.print(CO_val,DEC);
      Serial.print(" ");

      Serial.print(reading);
      Serial.print(" ");
      
    // For HCHO and CO2 
      Serial.println(dataa);
      }
      else{}
    }
  }
