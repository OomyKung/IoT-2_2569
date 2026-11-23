int ledRed = 13;
#define ledGreen 7
// C++ code
//
void setup()
{
  pinMode(ledRed,OUTPUT);
  pinMode(ledGreen,OUTPUT);
  Serial.begin(9600);
  Serial.print("Hello");
  Serial.println(" World");
}

void loop()
{
  int count = 1;
  while (count <= 10){
  digitalWrite(ledGreen,1);
  delay(1000);
  digitalWrite(ledGreen,0);
  delay(1000);
    count++;
  }
  digitalWrite(ledRed,1);
  delay(2000);
  digitalWrite(ledRed,0);
  delay(2000);
  count = 1;
  
}