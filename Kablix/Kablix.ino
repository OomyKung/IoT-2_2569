#include <DHT.h>
#define DHTPIN 5
#define DHTTYPE DHT11
DHT dht(DHTPIN,DHTTYPE);
int ledRed = 2;
int ledGreen = 4;
int ledYellow = 3;
int hum = 0;
int temp = 0;
void setup()
{
  pinMode(ledRed,OUTPUT);
  pinMode(ledGreen,OUTPUT);
  pinMode(ledYellow,OUTPUT);
  dht.begin();
  Serial.begin(9600);
}

void loop()
{
  
  hum = dht.readHumidity();
  temp = dht.readTemperature();
  Serial.print("Humidity : ");
  Serial.print(hum);
  Serial.print("%");
  Serial.print(" | Temperature : ");
  Serial.print(temp);
  Serial.println(" C");
  if (temp > 27 && hum > 80){
  Serial.println("It's both HOT and HUMID!!!");
  digitalWrite(ledGreen,LOW);
  digitalWrite(ledRed,HIGH);
  digitalWrite(ledYellow,HIGH);
  delay(100);
  digitalWrite(ledRed,LOW);
  digitalWrite(ledYellow,LOW);
  delay(100);
  }
  else if (temp > 27 && hum <= 80) {
  Serial.println("It's too HOT!!!");
  digitalWrite(ledYellow,LOW);
  digitalWrite(ledGreen,LOW);
  digitalWrite(ledRed,HIGH);
  delay(250);
  digitalWrite(ledRed,LOW);
  delay(250);
  digitalWrite(ledRed,HIGH);
  delay(250);
  }
  else if (temp <= 27 && hum > 80){
  Serial.println("Feeling wet out here!");
  digitalWrite(ledRed,LOW);
  digitalWrite(ledGreen,LOW);
  digitalWrite(ledYellow,HIGH);
  delay(1000);
  digitalWrite(ledYellow,LOW);
  delay(1000);
  digitalWrite(ledYellow,HIGH);
  delay(1000);
  digitalWrite(ledYellow,LOW);
  }
  else{
  Serial.println("OK");
  digitalWrite(ledRed,LOW);
  digitalWrite(ledYellow,LOW);
  digitalWrite(ledGreen,HIGH);
  }
  delay(500);
}