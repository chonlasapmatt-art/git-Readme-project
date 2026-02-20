const int ldrPin = A0;      // ขาเชื่อมต่อเซนเซอร์แสง
const int relayPin = 13;    // ขาเชื่อมต่อ Relay
const int threshold = 500;  // ค่าความเข้มแสงที่ใช้ตัดสินใจ (ปรับเปลี่ยนได้)

void setup() {
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("System Starting...");
}

void loop() {
  int lightLevel = analogRead(ldrPin); // อ่านค่าจากเซนเซอร์ (0-1023)

  Serial.print("Current Light Level: ");
  Serial.println(lightLevel);

  if (lightLevel < threshold) {
    // ถ้าแสงน้อย (มืด) -> เปิดไฟ
    digitalWrite(relayPin, HIGH); 
    Serial.println("Status: DARK - Light ON");
  } else {
    // ถ้าแสงมาก (สว่าง) -> ปิดไฟ
    digitalWrite(relayPin, LOW);
    Serial.println("Status: LIGHT - Light OFF");
  }

  delay(1000); // หน่วงเวลา 1 วินาที
}