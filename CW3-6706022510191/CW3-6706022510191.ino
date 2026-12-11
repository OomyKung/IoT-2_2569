/*
 * ============================================================
 *  CW3 : ควบคุม LED 3 ดวงด้วยปุ่มกด 1 ปุ่ม (นับจำนวนครั้งที่กด)
 *  ผู้จัดทำ : นายคุณานนท์ นาลินธมากร  รหัสนักศึกษา 6706022510191
 * ------------------------------------------------------------
 *  การทำงาน
 *   กด 1 ครั้ง (Single tap) -> ไฟแดงติด   ดวงอื่นดับ
 *   กด 2 ครั้ง (Double tap) -> ไฟเหลืองติด ดวงอื่นดับ
 *   กด 3 ครั้ง (Triple tap) -> ไฟเขียวติด  ดวงอื่นดับ
 *  ระบบจะนับจำนวนครั้งที่กดติดกัน และตัดสินผลเมื่อหยุดกด
 *  เกิน TAP_TIMEOUT มิลลิวินาที
 *
 *  การต่อวงจร
 *   LED แดง -> D2, LED เหลือง -> D3, LED เขียว -> D4 (ผ่าน R 220 Ω)
 *   ปุ่มกด  -> ขาหนึ่งต่อ D7 อีกขาต่อ GND (ใช้ INPUT_PULLUP)
 * ============================================================
 */

// ---------- กำหนดขาที่ต่อกับอุปกรณ์ ----------
const uint8_t LED_RED    = 2;   // LED สีแดง
const uint8_t LED_YELLOW = 4;   // LED สีเหลือง
const uint8_t LED_GREEN  = 3;   // LED สีเขียว
const uint8_t BUTTON_PIN = 8;   // ปุ่มกด

// ---------- ค่าเวลา (มิลลิวินาที) ----------
const unsigned long DEBOUNCE_TIME = 50;    // เวลากันสัญญาณปุ่มเด้ง (bounce)
const unsigned long TAP_TIMEOUT   = 500;   // หยุดกดนานเท่านี้ = จบการนับ

// ---------- ตัวแปรสถานะ ----------
uint8_t tapCount = 0;                 // จำนวนครั้งที่กดในชุดปัจจุบัน
bool lastReading = HIGH;              // ค่าที่อ่านได้จากปุ่มครั้งก่อน (ยังไม่กันเด้ง)
bool buttonState = HIGH;              // สถานะปุ่มที่ผ่านการกันเด้งแล้ว (HIGH = ไม่ได้กด)
unsigned long lastChangeTime = 0;     // เวลาที่ค่าปุ่มเปลี่ยนล่าสุด (ใช้กันเด้ง)
unsigned long lastTapTime = 0;        // เวลาที่กดปุ่มครั้งล่าสุด

// ------------------------------------------------------------
// เปิด/ปิดไฟทั้ง 3 ดวงพร้อมกัน
// ------------------------------------------------------------
void setLeds(bool red, bool yellow, bool green) {
  digitalWrite(LED_RED,    red);
  digitalWrite(LED_YELLOW, yellow);
  digitalWrite(LED_GREEN,  green);
}

// ------------------------------------------------------------
// ตรวจการกดปุ่ม (มีระบบกันเด้ง) และนับจำนวนครั้งที่กด
// ------------------------------------------------------------
void checkButton() {
  bool reading = digitalRead(BUTTON_PIN);

  // ถ้าค่าที่อ่านเปลี่ยน ให้เริ่มจับเวลากันเด้งใหม่
  if (reading != lastReading) {
    lastChangeTime = millis();
    lastReading = reading;
  }

  // ถ้าค่าคงที่นานเกิน DEBOUNCE_TIME ถือว่าเป็นการเปลี่ยนสถานะจริง
  if (millis() - lastChangeTime > DEBOUNCE_TIME && reading != buttonState) {
    buttonState = reading;

    // นับเฉพาะจังหวะที่กดลง (HIGH -> LOW เพราะใช้ INPUT_PULLUP)
    if (buttonState == LOW) {
      tapCount++;
      lastTapTime = millis();
      Serial.print(F("Tap "));
      Serial.println(tapCount);
    }
  }
}

// ------------------------------------------------------------
// เมื่อหยุดกดเกิน TAP_TIMEOUT ให้ตัดสินผลตามจำนวนครั้งที่กด
// ------------------------------------------------------------
void processTaps() {
  // ยังไม่มีการกด หรือยังกดอยู่ / ยังไม่ครบเวลา -> ยังไม่ตัดสิน
  if (tapCount == 0 || buttonState == LOW || millis() - lastTapTime < TAP_TIMEOUT) {
    return;
  }

  Serial.print(F("Total taps : "));
  Serial.print(tapCount);
  Serial.print(F(" -> LED : "));

  switch (tapCount) {
    case 1:
      setLeds(true, false, false);     // กด 1 ครั้ง -> แดง
      Serial.println(F("RED ON"));
      break;
    case 2:
      setLeds(false, true, false);     // กด 2 ครั้ง -> เหลือง
      Serial.println(F("YELLOW ON"));
      break;
    case 3:
      setLeds(false, false, true);     // กด 3 ครั้ง -> เขียว
      Serial.println(F("GREEN ON"));
      break;
    default:
      // กดเกิน 3 ครั้ง -> ไม่เปลี่ยนไฟ
      Serial.println(F("No change (press 1-3 times only)"));
      break;
  }

  tapCount = 0;   // รีเซ็ตเพื่อเริ่มนับชุดใหม่
}

void setup() {
  // ตั้งขา LED เป็นเอาต์พุต
  pinMode(LED_RED,    OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN,  OUTPUT);

  // ตั้งขาปุ่มเป็นอินพุตพร้อมตัวต้านทาน pull-up ภายใน (ไม่กด = HIGH, กด = LOW)
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  setLeds(false, false, false);   // เริ่มต้นดับไฟทั้งหมด

  Serial.begin(9600);
  Serial.println(F("CW3 Ready : tap 1 = RED, 2 = YELLOW, 3 = GREEN"));
}

void loop() {
  checkButton();   // ตรวจและนับการกดปุ่ม
  processTaps();   // ตัดสินผลเมื่อกดครบชุด
}
