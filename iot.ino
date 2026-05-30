#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SIM800L.h>
//==wifi credentials
const char* ssid="Ismael";
const char* pass="1234567890";
const char* servername="http://192.168.137.1/isma/insert.php";
//== sensor pin
#define echopin 14
#define trigpin 15
//==led
#define ledred 4 
#define buzzerpin 2

#define rx 16
#define tx 17

bool smsSent = false;
SIM800L gsm(&Serial2);


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial2.begin(9600,SERIAL_8N1,rx,tx);
  pinMode(echopin,INPUT);
  pinMode(trigpin,OUTPUT);
  pinMode(ledred,OUTPUT);
  pinMode(buzzerpin,OUTPUT);
  WiFi.begin(ssid,pass);
  Serial.println("Connecting to WiFi");
  while(WiFi.status()!=WL_CONNECTED){
    Serial.print(".");
    delay(1000);
  }
  Serial.println("WiFi Connected");
  Serial.print("SSID:");
  Serial.println(WiFi.SSID());
  Serial.print("IP ADDRESS:");
  Serial.print(WiFi.localIP());

}

void loop() {
  // put your main code here, to run repeatedly:
digitalWrite(trigpin,LOW);
delayMicroseconds(1);
digitalWrite(trigpin,HIGH);
delayMicroseconds(1);
digitalWrite(trigpin,LOW);
long duration=pulseIn(echopin,HIGH);
float distance=duration*0.034/2;
Serial.print("distance:");
Serial.print(distance);
Serial.println("cm");


if(WiFi.status()==WL_CONNECTED){
HTTPClient taf;
taf.begin(servername);
taf.addHeader("Content-Type","application/json");
StaticJsonDocument<2000> nit;
if(distance <= 20){
nit["status"]="OBJECT DETECTED";
}
else{
  nit["status"]="SAFE";
}
nit["distance"]=distance;
String JsonDoc;
serializeJson(nit,JsonDoc);
int response=taf.POST(JsonDoc);

if(response > 0){
  Serial.print("Response code:");
  Serial.println(response);
  Serial.println(taf.getString());
}

taf.end();
}
else{
  Serial.println("WiFi Disconnected");
}
if(distance<=20){
digitalWrite(ledred,HIGH);
digitalWrite(buzzerpin,HIGH);
delay(1000);
if(!smsSent){
  Serial.println("Attempting to send alert...");
  Serial2.println("AT+CMGF=1");
  delay(1000);
  Serial2.println("AT+CMGS=\"+250793630421\"");
  delay(1000);
  Serial2.print("Object detected near safe house in ");
  Serial2.print(distance);
  Serial2.println("cm");
  delay(1000);
  Serial2.write(26);
  delay(5000);
  smsSent = true;
  Serial.println("SMS Sent Successfully");
  }
}
else{
digitalWrite(ledred,LOW);
digitalWrite(buzzerpin,LOW);
smsSent = false;
}
delay(200);
}
