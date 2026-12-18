#include <WiFi.h>
#include "ThingSpeak.h"
#include "DHT.h"

#define DHTPIN 5
#define DHTTYPE DHT22
#define LED_RED 0
#define LED_YELLOW 2
#define LED_GREEN 15

DHT dht(DHTPIN, DHTTYPE);

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

unsigned long myChannelNumber = 3623702;
const char * myWriteAPIKey = "7K53TQLHYJHMBYQK";
const float TEMP_MIN = 25.0;    // อุณหภูมิต่ำสุด (°C)
const float TEMP_MAX = 27.0;    // อุณหภูมิสูงสุด (°C)
const float HUM_MIN  = 40.0;    // ความชื้นต่ำสุด (%)
const float HUM_MAX  = 80.0;    // ความชื้นสูงสุด (%)

// ---------- ค่าเวลา (มิลลิวินาที) ----------
const unsigned long READ_INTERVAL  = 2000;   // DHT22 อ่านได้เร็วสุดประมาณทุก 2 วินาที
const unsigned long BLINK_INTERVAL = 300;    // ความเร็วการกะพริบของไฟเตือน
const unsigned long SEND_INTERVAL  = 20000;  // ระยะห่างการส่งข้อมูล ThingSpeak (free tier)

float temp = 0.0;               // อุณหภูมิล่าสุด (°C)
float hum  = 0.0;               // ความชื้นล่าสุด (%)

bool warnTemp      = false;     // true = อุณหภูมิผิดปกติ (ไฟแดงกะพริบ)
bool warnHum       = false;     // true = ความชื้นผิดปกติ (ไฟเหลืองกะพริบ)
bool sensorOk      = false;     // true = อ่านค่าเซนเซอร์ได้สำเร็จ
bool blinkOn       = false;     // จังหวะไฟกะพริบ (ติด/ดับ)
bool firstSendDone = false;     // true = ส่งข้อมูลครั้งแรกแล้ว

unsigned long lastRead  = 0;    // เวลาที่อ่านเซนเซอร์ครั้งล่าสุด
unsigned long lastBlink = 0;    // เวลาที่สลับไฟกะพริบครั้งล่าสุด
unsigned long lastSend  = 0;    // เวลาที่ส่งข้อมูล ThingSpeak ครั้งล่าสุด

WiFiClient client;

void setup() {
  Serial.begin(115200);

  // ตั้งค่าขา LED เป็น OUTPUT
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  dht.begin();
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);

  Serial.println("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
}

void loop() {
  if (millis() - lastRead >= READ_INTERVAL) {
    lastRead = millis();
    readSensor();
  }

  // อัปเดตไฟ LED ทุกรอบโดยไม่ถูก delay บล็อก
  updateLeds();

  // ส่งข้อมูลเมื่ออ่านค่าสำเร็จเท่านั้น และเว้นระยะตาม SEND_INTERVAL
  if (sensorOk && (!firstSendDone || millis() - lastSend >= SEND_INTERVAL)) {
    lastSend = millis();
    firstSendDone = true;
    wifi_reconnect();
    ThingSpeak.setField(1, temp);
    ThingSpeak.setField(2, hum);
    thingspeak_multi_write();
  }
}

void readSensor() {
  hum  = dht.readHumidity();      // อ่านค่าความชื้น (%) ลงตัวแปร global โดยตรง
  temp = dht.readTemperature();   // อ่านค่าอุณหภูมิ (°C) ลงตัวแปร global โดยตรง

  if (isnan(hum) || isnan(temp)) {
    sensorOk = false;
    Serial.println(F("Failed to read from DHT22!"));
    return;
  }
  sensorOk = true;

  warnTemp = (temp < TEMP_MIN || temp > TEMP_MAX);
  warnHum  = (hum  < HUM_MIN  || hum  > HUM_MAX);

  Serial.print(F("Temperature : "));
  Serial.print(temp, 1);
  Serial.print(F(" C | Humidity : "));
  Serial.print(hum, 1);
  Serial.print(F(" % | LED : "));

  if (!warnTemp && !warnHum) {
    Serial.println(F("GREEN (Normal)"));
  } else if (warnTemp && warnHum) {
    Serial.println(F("RED + YELLOW blinking (Temp & Humidity out of range)"));
  } else if (warnTemp) {
    Serial.println(F("RED blinking (Temp out of range)"));
  } else {
    Serial.println(F("YELLOW blinking (Humidity out of range)"));
  }
}

void updateLeds() {
  if (millis() - lastBlink >= BLINK_INTERVAL) {
    lastBlink = millis();
    blinkOn = !blinkOn;
  }

  if (!sensorOk) {
    digitalWrite(LED_RED,    LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN,  LOW);
    return;
  }
  digitalWrite(LED_RED,    warnTemp && blinkOn);
  digitalWrite(LED_YELLOW, warnHum && blinkOn);
  digitalWrite(LED_GREEN,  !warnTemp && !warnHum);
}

void wifi_reconnect() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    while (WiFi.status() != WL_CONNECTED) {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }
}

void thingspeak_multi_write() {
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Multichannel update successful.");
  } else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
}