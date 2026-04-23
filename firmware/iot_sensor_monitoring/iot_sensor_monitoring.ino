#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>

#include <ESP32Servo.h>

#include <DHT.h>

#include <BlynkSimpleEsp32.h>
BlynkTimer timer;



// You should get Auth Token in the Blynk App.
// Go to the Project Settings (nut icon).
char auth[] = "YOUR_BLYNK_AUTH_TOKEN";

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

Servo myservo1, myservo2;
int servoPin1 = 14, servoPin2 = 12;

#define MQ2 34

#define TRIGGERPIN 18
#define ECHOPIN    19
#define mic 21

#define buzzer 27

#define DHTPIN 22
#define DHTTYPE DHT11     // DHT 11

DHT dht(DHTPIN, DHTTYPE);

//#define GREEN 16
//#define RED 17
int sensorValue = 0;
boolean state = false;

void setup()
{
  // Debug console
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  pinMode(buzzer, OUTPUT);
  
  pinMode(MQ2, INPUT);

  pinMode(TRIGGERPIN, OUTPUT);
  pinMode(ECHOPIN, INPUT);

  pinMode(mic, INPUT);

   myservo1.attach(servoPin1);   
 myservo2.attach(servoPin2);
 
  //pinMode(GREEN, OUTPUT);
  //pinMode(RED, OUTPUT);
  //timer.setInterval(1000L, sendUptime);
}


void loop()
{
  
   sensorValue = analogRead(MQ2);
  Blynk.virtualWrite(V1, sensorValue);
   Serial.print("gas sensor Value");
  Serial.println(sensorValue);

  if (sensorValue > 3000)
  {
    Blynk.notify("Gas Detected!");
Serial.println("Gas Detected!");
  }
     long duration, distance;
  digitalWrite(TRIGGERPIN, LOW);  
  delayMicroseconds(3); 
  
  digitalWrite(TRIGGERPIN, HIGH);
  delayMicroseconds(12); 
  
  digitalWrite(TRIGGERPIN, LOW);
  duration = pulseIn(ECHOPIN, HIGH);
  distance = (duration/2) / 29.1;
  Serial.print(distance);
  Serial.println("Cm");
    
 Blynk.virtualWrite(V0, distance);
    
 if (distance < 50)
  {
    Blynk.notify("obstacle Detected!");
Serial.println("obstacle Detected!");
  }
  int mic_data = digitalRead(mic); 
 Blynk.virtualWrite(V2, mic_data);
 
if (mic_data == 0)
  {
    Blynk.notify("noise above threshold Detected!");
Serial.println("noise above threshold Detected!");
  }

   float h = dht.readHumidity();
  float t = dht.readTemperature(); // or dht.readTemperature(true) for Fahrenheit

  Blynk.virtualWrite(V3, t);
  Blynk.virtualWrite(V4, h);
  
 if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
    Serial.print(" h = ");
  Serial.println(h);
    Serial.print(" t = ");
  Serial.println(t);
 if (h < 60 || t > 35) {
    Serial.println("high temp , low humidity detected ");
   Blynk.notify("high temp , low humidity detected");
  }


 


  Blynk.run();
 // timer.run();
}
// for  servo
  BLYNK_WRITE(V5)
{
  myservo1.write(param.asInt());
}
BLYNK_WRITE(V6)
{  
  myservo2.write(param.asInt());
}
// servo end




// void sendSensor()
//{

//}
