const int trigPin = 9;
const int echoPin = 10;
const int redLED = 2;
const int yellowLED = 3;
long duration;
int distance;
bool caution = false;
bool danger = false;
bool veryDanger = false;
void setup(){
    Serial.begin(9600);
    pinMode(trigPin,OUTPUT);
    pinMode(echoPin,INPUT);
    pinMode(redLED,OUTPUT);
    pinMode(yellowLED,OUTPUT);
}

void loop(){
    digitalWrite(trigPin,LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin,HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin,LOW);
    duration = pulseIn(echoPin,HIGH);
    distance = duration * 0.034 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm | ");
    caution = (distance > 30 && distance <= 50);
    danger = (distance > 10 && distance <= 30);
    veryDanger = (distance <= 10);
    if (caution){
        Serial.println("Caution!");
        digitalWrite(yellowLED,HIGH);
        delay(500);
        digitalWrite(yellowLED,LOW);
        delay(500);
    }
    else if (danger){
        Serial.println("Danger!!");
        digitalWrite(redLED,HIGH);
        delay(250);
        digitalWrite(redLED,LOW);
        delay(250);
    }
    else if (veryDanger){
        Serial.println("Very Dangerous!!!");
        digitalWrite(redLED,HIGH);
        digitalWrite(yellowLED,HIGH);
        delay(100);
        digitalWrite(redLED,LOW);
        digitalWrite(yellowLED,LOW);
        delay(100);
    }
    else{
        Serial.println("Safe");
        digitalWrite(yellowLED,LOW);
        digitalWrite(redLED,LOW);
    }
}