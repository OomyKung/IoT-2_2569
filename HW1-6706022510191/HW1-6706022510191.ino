#define POTENTIOMETER_PIN A0
#define LED_BLUE 11
#define LED_GREEN 10
#define LED_YELLOW 9
#define LED_ORANGE 8
#define LED_RED 7
// Define Everything
void setup()
{
  Serial.begin(9600);
  pinMode(LED_BLUE,OUTPUT);
  pinMode(LED_GREEN,OUTPUT);
  pinMode(LED_YELLOW,OUTPUT);
  pinMode(LED_ORANGE,OUTPUT);
  pinMode(LED_RED,OUTPUT);
}

void loop()
{
  int potValue = analogRead(POTENTIOMETER_PIN);
  int percentage = map(potValue,0,1023,100,0);
  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print(" | Percentage: ");
  Serial.print(percentage);
  Serial.println("%");
  if (percentage >= 80){
  digitalWrite(LED_BLUE,LOW);
  digitalWrite(LED_GREEN,LOW);
  digitalWrite(LED_YELLOW,LOW);
  digitalWrite(LED_ORANGE,LOW);
  digitalWrite(LED_RED,HIGH);
  }
  else if (percentage >= 60 && percentage < 80){
  digitalWrite(LED_BLUE,LOW);
  digitalWrite(LED_GREEN,LOW);
  digitalWrite(LED_YELLOW,LOW);
  digitalWrite(LED_ORANGE,HIGH);
  digitalWrite(LED_RED,LOW);
  }
  else if (percentage >= 40 && percentage < 60){
  digitalWrite(LED_BLUE,LOW);
  digitalWrite(LED_GREEN,LOW);
  digitalWrite(LED_YELLOW,HIGH);
  digitalWrite(LED_ORANGE,LOW);
  digitalWrite(LED_RED,LOW);
  }
  else if (percentage >= 20 && percentage < 40){
  digitalWrite(LED_BLUE,LOW);
  digitalWrite(LED_GREEN,HIGH);
  digitalWrite(LED_YELLOW,LOW);
  digitalWrite(LED_ORANGE,LOW);
  digitalWrite(LED_RED,LOW);
  }
  else{
  digitalWrite(LED_BLUE,HIGH);
  digitalWrite(LED_GREEN,LOW);
  digitalWrite(LED_YELLOW,LOW);
  digitalWrite(LED_ORANGE,LOW);
  digitalWrite(LED_RED,LOW);
  }
  delay(50);
}
