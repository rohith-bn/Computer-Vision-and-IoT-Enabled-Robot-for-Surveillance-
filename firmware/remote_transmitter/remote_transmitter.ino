#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
RF24 radio(9, 10); // CE, CSN        
const byte address[6] = "00001";     //Byte of array representing the address. This is the address where we will send the data. This should be same on the receiving side.
//int button_pin = 2;
//boolean button_state = 0;

int Analog_pin_1 = A0;
int Analog_pin_2 = A1;
int sensorValue1 = 0;
int sensorValue2 = 0;
int packet = 0;
void setup() {
//pinMode(button_pin, INPUT);
radio.begin();                  //Starting the Wireless communication
radio.setAutoAck(false);
radio.setChannel(115);
radio.openWritingPipe(address); //Setting the address where we will send the data
radio.setPALevel(RF24_PA_MIN);  //You can set it as minimum or maximum depending on the distance between the transmitter and receiver.
radio.setDataRate(RF24_2MBPS);
radio.stopListening();          //This sets the module as transmitter
}
void loop()
{
  /*
button_state = digitalRead(button_pin);

if(button_state == HIGH)
{
const char text[] = "Your Button State is HIGH";
radio.write(&text, sizeof(text));                  //Sending the message to receiver
}
else
{
const char text[] = "Your Button State is LOW";
radio.write(&text, sizeof(text));                  //Sending the message to receiver
}
radio.write(&button_state, sizeof(button_state));  //Sending the message to receiver
delay(10);
*/
sensorValue1 = analogRead(Analog_pin_1);
sensorValue2 = analogRead(Analog_pin_2);

if (sensorValue2 >= 600 && sensorValue2 <= 1024 ) packet=4;
else if (sensorValue2 >= 0 && sensorValue2 <= 400 ) packet=3;
else if (sensorValue1 >= 600 && sensorValue1 <= 1024 ) packet=2;
else if (sensorValue1 >= 0 && sensorValue1 <= 400 ) packet=1;
else packet=99;
radio.write(&packet, sizeof(packet));
delayMicroseconds(20);
packet=99;
}
