int button = 8;
int count = 0;
int ledRed = 2;
int ledGreen = 3;
int ledYellow = 4;
void setup(){
    pinMode(button,INPUT_PULLUP);
    pinMode(ledRed,OUTPUT);
    pinMode(ledGreen,OUTPUT);
    pinMode(ledYellow,OUTPUT);
    Serial.begin(9600);
}
void loop(){
    if (digitalRead(button)==0){
      count++;
    }
    Serial.println(count);
    if (count == 1){
      digitalWrite(ledRed,HIGH);
      digitalWrite(ledYellow,LOW);
      digitalWrite(ledGreen,LOW);
    }
    else if (count == 2){
      digitalWrite(ledRed,LOW);
      digitalWrite(ledYellow,HIGH);
      digitalWrite(ledGreen,LOW);
    }
    else if (count == 3){
      digitalWrite(ledRed,LOW);
      digitalWrite(ledYellow,LOW);
      digitalWrite(ledGreen,HIGH);
      count = 0;
    }
    delay(100);
}
