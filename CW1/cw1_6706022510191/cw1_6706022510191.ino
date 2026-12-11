int ledRed = 6;
int ledGreen = 13;
int ledYellow = 7;
// C++ code
//
void setup()
{
  pinMode(ledRed,OUTPUT);
  pinMode(ledGreen,OUTPUT);
  pinMode(ledYellow,OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  for (int i=1;i<=10;i++){
    Serial.println(i);
	digitalWrite(ledGreen,1);
    digitalWrite(ledYellow,0);
    digitalWrite(ledRed,0);
    delay(1000);
	digitalWrite(ledGreen,0);
    digitalWrite(ledYellow,1);
    digitalWrite(ledRed,0);
    delay(1000);
	digitalWrite(ledGreen,0);
    digitalWrite(ledYellow,0);
    digitalWrite(ledRed,1);
    delay(1000);
  }
  for (int i=1;i<=5;i++){
    Serial.println(i);
   	digitalWrite(ledGreen,0);
    digitalWrite(ledYellow,0);
    digitalWrite(ledRed,1);
    delay(1000);
    digitalWrite(ledGreen,0);
    digitalWrite(ledYellow,1);
    digitalWrite(ledRed,0);
    delay(1000);
    digitalWrite(ledGreen,1);
    digitalWrite(ledYellow,0);
    digitalWrite(ledRed,0);
    delay(1000);
  }

}