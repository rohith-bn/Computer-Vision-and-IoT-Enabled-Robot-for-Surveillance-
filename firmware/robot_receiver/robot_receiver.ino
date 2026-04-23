#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
//boolean button_state = 0;
int Sensor_result = 0;
int led_pin = 3;

const int stepPinL =2;// 3;
const int dirPinL = 5;//4;
const int stepPinR = 3;///5;
const int dirPinR = 6;//6;

void setup() {
 
pinMode(stepPinL,OUTPUT);
pinMode(dirPinL,OUTPUT);
pinMode(stepPinR,OUTPUT);
pinMode(dirPinR,OUTPUT);

//Serial.begin(9600);
radio.begin();
radio.setAutoAck(false);
radio.setChannel(115);
radio.openReadingPipe(0, address);   //Setting the address at which we will receive the data
radio.setPALevel(RF24_PA_MIN);       //You can set this as minimum or maximum depending on the distance between the transmitter and receiver.
radio.setDataRate(RF24_2MBPS);
radio.startListening();              //This sets the module as receiver
}
void loop()
{
if (radio.available())              //Looking for the data.
{

while(true){
radio.read(&Sensor_result, sizeof(Sensor_result));

if ( Sensor_result == 1 ){
    digitalWrite(dirPinL,HIGH); // Enables the motor to move in a particular direction
    digitalWrite(dirPinR,HIGH);
    digitalWrite(stepPinL,HIGH);
    digitalWrite(stepPinR,HIGH);
    delayMicroseconds(500);
    digitalWrite(stepPinL,LOW);
    digitalWrite(stepPinR,LOW);
    delayMicroseconds(500);
    }
else if ( Sensor_result == 2 ) {
    digitalWrite(dirPinL,LOW); // Enables the motor to move in a particular direction
    digitalWrite(dirPinR,LOW);
    digitalWrite(stepPinL,HIGH);
    digitalWrite(stepPinR,HIGH);
    delayMicroseconds(500);
    digitalWrite(stepPinL,LOW);
    digitalWrite(stepPinR,LOW);
    delayMicroseconds(500);
    }
else if ( Sensor_result == 3 ) {
    digitalWrite(dirPinL,HIGH); // Enables the motor to move in a particular direction
    digitalWrite(dirPinR,LOW);
    digitalWrite(stepPinL,HIGH);
    digitalWrite(stepPinR,HIGH);
    delayMicroseconds(500);
    digitalWrite(stepPinL,LOW);
    digitalWrite(stepPinR,LOW);
    delayMicroseconds(500);
    }
else if ( Sensor_result == 4 ) {
    digitalWrite(dirPinL,LOW); // Enables the motor to move in a particular direction
    digitalWrite(dirPinR,HIGH);
    digitalWrite(stepPinL,HIGH);
    digitalWrite(stepPinR,HIGH);
    delayMicroseconds(500);
    digitalWrite(stepPinL,LOW);
    digitalWrite(stepPinR,LOW);
    delayMicroseconds(500);
    }
else {
    digitalWrite(dirPinL,LOW); // Enables the motor to move in a particular direction
    digitalWrite(dirPinR,LOW);
    }

delayMicroseconds(10);
Sensor_result = 0;
}
}
}
