/*
 * ============================================================
 *  CW4 : ระบบแจ้งเตือนอุณหภูมิและความชื้นด้วย DHT11
 *  ผู้จัดทำ : นายคุณานนท์ นาลินธมากร  รหัสนักศึกษา 6706022510191
 * ------------------------------------------------------------
 *  เงื่อนไขการทำงาน
 *   1. อุณหภูมิอยู่ในช่วง 25 - 27 °C และ
 *   2. ความชื้นอยู่ในช่วง 40 - 80 %        -> ไฟเขียวติดค้าง
 *   3. อุณหภูมิไม่อยู่ในเงื่อนไขที่ 1         -> ไฟแดงกะพริบ
 *   4. ความชื้นไม่อยู่ในเงื่อนไขที่ 2         -> ไฟเหลืองกะพริบ
 *  Serial Monitor (9600) แสดงค่าอุณหภูมิ ความชื้น และสถานะไฟ
 * ============================================================
 */

#include <DHT.h>   // ไลบรารีสำหรับเซนเซอร์ DHT

// ---------- กำหนดขาที่ต่อกับอุปกรณ์ ----------
const uint8_t DHT_PIN    = 5;   // ขาข้อมูลของ DHT11
const uint8_t LED_RED    = 2;   // LED สีแดง  (เตือนอุณหภูมิ)
const uint8_t LED_YELLOW = 3;   // LED สีเหลือง (เตือนความชื้น)
const uint8_t LED_GREEN  = 4;   // LED สีเขียว (ปกติ)

// ---------- ช่วงค่าที่ถือว่าปกติ ----------
const float TEMP_MIN = 25.0;    // อุณหภูมิต่ำสุด (°C)
const float TEMP_MAX = 27.0;    // อุณหภูมิสูงสุด (°C)
const float HUM_MIN  = 40.0;    // ความชื้นต่ำสุด (%)
const float HUM_MAX  = 80.0;    // ความชื้นสูงสุด (%)

// ---------- ค่าเวลา (มิลลิวินาที) ----------
const unsigned long READ_INTERVAL  = 2000;  // อ่านเซนเซอร์ทุก 2 วินาที (DHT11 อ่านเร็วกว่า ~1 วินาทีไม่ได้)
const unsigned long BLINK_INTERVAL = 300;   // ความเร็วการกะพริบของไฟเตือน

DHT dht(DHT_PIN, DHT11);        // สร้างออบเจกต์เซนเซอร์ DHT11

// ---------- ตัวแปรสถานะ ----------
bool warnTemp = false;          // true = อุณหภูมิผิดปกติ (ไฟแดงต้องกะพริบ)
bool warnHum  = false;          // true = ความชื้นผิดปกติ (ไฟเหลืองต้องกะพริบ)
bool sensorOk = false;          // true = อ่านค่าเซนเซอร์ได้สำเร็จ
bool blinkOn  = false;          // จังหวะไฟกะพริบ (ติด/ดับ)

unsigned long lastRead  = 0;    // เวลาที่อ่านเซนเซอร์ครั้งล่าสุด
unsigned long lastBlink = 0;    // เวลาที่สลับไฟกะพริบครั้งล่าสุด

// ------------------------------------------------------------
// อ่านค่าจาก DHT11 ตรวจเงื่อนไข และแสดงผลทาง Serial Monitor
// ------------------------------------------------------------
void readSensor() {
  float hum  = dht.readHumidity();      // อ่านค่าความชื้น (%)
  float temp = dht.readTemperature();   // อ่านค่าอุณหภูมิ (°C)

  // ถ้าอ่านค่าไม่ได้ (ได้ค่า NaN) ให้แจ้งเตือนและไม่ประมวลผลต่อ
  if (isnan(hum) || isnan(temp)) {
    sensorOk = false;
    Serial.println(F("Failed to read from DHT11!"));
    return;
  }
  sensorOk = true;

  // ตรวจว่าค่าอยู่นอกช่วงปกติหรือไม่ (เงื่อนไขที่ 3 และ 4)
  warnTemp = (temp < TEMP_MIN || temp > TEMP_MAX);
  warnHum  = (hum  < HUM_MIN  || hum  > HUM_MAX);

  // แสดงค่าอุณหภูมิและความชื้น
  Serial.print(F("Temperature : "));
  Serial.print(temp, 1);
  Serial.print(F(" C | Humidity : "));
  Serial.print(hum, 1);
  Serial.print(F(" % | LED : "));

  // แสดงสถานะไฟ
  if (!warnTemp && !warnHum) { //เงื่อนไขปกติ
    Serial.println(F("GREEN (Normal)"));
  } else if (warnTemp && warnHum) { // อุณหภูมิและความชื้นผิดปกติ
    Serial.println(F("RED + YELLOW blinking (Temp & Humidity out of range)"));
  } else if (warnTemp) { // อุณหภูมิผิดปกติ
    Serial.println(F("RED blinking (Temp out of range)"));
  } else { // ความชื้นผิดปกติ
    Serial.println(F("YELLOW blinking (Humidity out of range)"));
  }
}

// ------------------------------------------------------------
// ควบคุมไฟ LED (เรียกทุกรอบของ loop เพื่อให้กะพริบได้ต่อเนื่อง)
// ------------------------------------------------------------
void updateLeds() {
  // สลับจังหวะติด/ดับทุก BLINK_INTERVAL โดยใช้ millis() แทน delay()
  // เพื่อไม่ให้โปรแกรมหยุดรอ และยังอ่านเซนเซอร์ได้ตามเวลา
  if (millis() - lastBlink >= BLINK_INTERVAL) {
    lastBlink = millis();
    blinkOn = !blinkOn;
  }

  // ถ้าอ่านเซนเซอร์ไม่ได้ ให้ดับไฟทั้งหมด
  if (!sensorOk) {
    digitalWrite(LED_RED,    LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN,  LOW);
    return;
  }

  // ไฟแดง : กะพริบเมื่ออุณหภูมิผิดปกติ
  digitalWrite(LED_RED,    warnTemp && blinkOn);
  // ไฟเหลือง : กะพริบเมื่อความชื้นผิดปกติ
  digitalWrite(LED_YELLOW, warnHum && blinkOn);
  // ไฟเขียว : ติดค้างเมื่อทั้งอุณหภูมิและความชื้นปกติ
  digitalWrite(LED_GREEN,  !warnTemp && !warnHum);
}

void setup() {
  // ตั้งขา LED เป็นเอาต์พุต
  pinMode(LED_RED,    OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN,  OUTPUT);

  Serial.begin(9600);   // เริ่มการสื่อสาร Serial ที่ 9600 bps
  dht.begin();          // เริ่มการทำงานของเซนเซอร์ DHT11
}

void loop() {
  // อ่านเซนเซอร์ทุก READ_INTERVAL มิลลิวินาที
  if (millis() - lastRead >= READ_INTERVAL) {
    lastRead = millis();
    readSensor();
  }

  // อัปเดตไฟ LED ทุกรอบ (ทำให้ไฟกะพริบได้ตลอด)
  updateLeds();
}