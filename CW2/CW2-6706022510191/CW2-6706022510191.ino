#define LDR_PIN A5
#define LED_RED 13
#define LED_YELLOW 11
#define LED_GREEN 8
int min = 10000;
int max = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(LED_RED,OUTPUT);
  pinMode(LED_YELLOW,OUTPUT);
  pinMode(LED_GREEN,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int val = analogRead(LDR_PIN);
  Serial.print("Current LDR : ");
  Serial.print(val);
  if (val < min && val > max){
    min = val;
    max = val;
  }
  else if (val < min){
    min = val;
  }
  else if (val > max){
    max = val;
  }
  int percentage = map(val,min,max,0,100);
  if (percentage <= 30){
    digitalWrite(LED_GREEN,LOW);
    digitalWrite(LED_YELLOW,HIGH);
    delay(1000);
    digitalWrite(LED_YELLOW,LOW);
    delay(1000);
  }
  else if (percentage <=60){
    digitalWrite(LED_GREEN,1);
  }
  else{
    digitalWrite(LED_GREEN,LOW);
    digitalWrite(LED_RED,HIGH);
    delay(250);
    digitalWrite(LED_RED,LOW);
    delay(250);
  }
  Serial.print("| Percentage : ");
  Serial.print(percentage);
  Serial.print("%");
  Serial.print("| Min LDR : ");
  Serial.print(min);
  Serial.print("| Max LDR : ");
  Serial.println(max);

  delay(50);
}
