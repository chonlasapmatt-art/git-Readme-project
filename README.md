# 🌬️ BreathFlow Light Box  
### เครื่องควบคุมการหายใจเพื่อสุขภาพ

![Platform](https://img.shields.io/badge/Platform-Arduino-blue)
![Sensor](https://img.shields.io/badge/Sensor-LDR-orange)
![Control](https://img.shields.io/badge/Control-Relay-green)
![Status](https://img.shields.io/badge/Status-Working-success)

---

## �️ Images

สาธิตรูปภาพที่เกี่ยวข้องกับโครงการ:

![แผนผังงาน](image/แผนพังงาน.png)

![การต่อวงจร](image/การต่อวงจร.jpg)

![ไฟแดง](image/ไฟแดง.jpg) ![ไฟเขียว](image/ไฟเขียว.jpg)

---

## �📌 Overview

โครงการนี้เป็นส่วนหนึ่งของวิชา **เทคโนโลยีระบบสมองกลฝังตัวและไอโอที** ระดับชั้น ปวช.2  
เพื่อพัฒนาระบบสมองกลฝังตัวสำหรับควบคุมการทำงานของ **เครื่องควบคุมการหายใจเพื่อสุขภาพ (BreathFlow Light Box)**

ระบบใช้เซนเซอร์แสง (LDR) ตรวจจับความสว่างของสภาพแวดล้อม แล้วสั่งงาน Relay เพื่อเปิด-ปิดไฟ LED อัตโนมัติ ซึ่งสามารถประยุกต์ใช้เป็นไฟช่วยกำหนดจังหวะการหายใจหรือไฟแสดงสถานะของอุปกรณ์ได้

---

## ✨ Features

- 🌞 ตรวจจับความเข้มแสงอัตโนมัติ  
- 💡 เปิด-ปิดไฟอัตโนมัติ  
- 🔌 ควบคุมผ่าน Relay  
- 📊 แสดงค่าผ่าน Serial Monitor  
- 🧠 ใช้งานด้วยไมโครคอนโทรลเลอร์  

---

## 🛠️ Hardware Components

| # | Component | Qty | Note |
|---|-----------|-----|------|
| 1 | ESP32 | 1 | Main Controller |
| 2 | Resistor | 7 | ตัวต้านทาน |
| 3 | Relay Module 5V | 1 | Switch Control |
| 4 | LED / 220V Lamp | 7 | Output Light |
| 5 | Breadboard & Jumper Wires | 1 set | Wiring |
| 6 | Jumper Wires | 15 | Additional |

---

## 🔌 Wiring Diagram

```
ESP32 / Arduino      LDR Module
-----------------    ----------
5V  ----------------> VCC
GND ----------------> GND
A0  ----------------> AO

ESP32 / Arduino      Relay Module
-----------------    ------------
5V  ----------------> VCC
GND ----------------> GND
GPIO13 -------------> IN
```

---

## ⚙️ Configuration

```cpp
const int ldrPin = A0;
const int relayPin = 13;
const int threshold = 500;
```

### 🎯 Threshold Guide

| ค่า | ความหมาย |
|-----|----------|
| ต่ำ | ไวต่อความมืด |
| สูง | ต้องมืดมากถึงจะติด |

---

## 🧠 Program Logic

### 🔹 setup()

- ตั้งค่า relay เป็น OUTPUT  
- เริ่ม Serial Monitor  
- แสดงข้อความเริ่มต้นระบบ  

---

### 🔹 loop()

1. อ่านค่าจาก LDR (0–1023)  
2. เปรียบเทียบกับ threshold  
3. ถ้าแสงน้อย → เปิดไฟ  
4. ถ้าแสงมาก → ปิดไฟ  
5. หน่วงเวลา 1 วินาที  

---

## 🔄 System Flowchart

```mermaid
flowchart TD
    A[Start] --> B[Read LDR]
    B --> C{Light < Threshold?}
    C -- Yes --> D[Relay ON]
    C -- No --> E[Relay OFF]
    D --> F[Delay 1s]
    E --> F
    F --> B
```

---

## 💻 Source Code

```cpp
/*
Smart Lighting System (LDR + Relay)
ระบบเปิด-ปิดไฟอัตโนมัติ
*/

const int ldrPin = A0;      // ขาเชื่อมต่อเซนเซอร์แสง
const int relayPin = 13;    // ขาเชื่อมต่อ Relay
const int threshold = 500;  // ค่าความเข้มแสงที่ใช้ตัดสินใจ

void setup() {
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("System Starting...");
}

void loop() {
  int lightLevel = analogRead(ldrPin);

  Serial.print("Current Light Level: ");
  Serial.println(lightLevel);

  if (lightLevel < threshold) {
    digitalWrite(relayPin, HIGH);
    Serial.println("Status: DARK - Light ON");
  } else {
    digitalWrite(relayPin, LOW);
    Serial.println("Status: LIGHT - Light OFF");
  }

  delay(1000);
}
```

---

## 🧪 Testing Checklist

- [x] ตรวจสอบอุปกรณ์  
- [x] ต่อวงจร  
- [x] อัปโหลดโค้ด  
- [ ] ทดสอบในที่มืด  
- [ ] ทดสอบในที่สว่าง  

---

## 👥 Group Members

| # | Name | Student ID | Role |
|---|------|------------|------|
| 1 | ธนโชติ ทองชำนาญ | 45907 | Team Leader / Software |
| 2 | พิพิธภู วงค์ษา | 45902 | Circuit & Testing |
| 3 | ชลทรัพย์ มัททวีวงศ์ | 45859 | Documentation |
| 4 | นภัสกร ธรรมรัตน์ | 45954 | Circuit Assembly |
| 5 | กันตพัชร ชูรักษ์ | 45883 | Procurement |

---

## 🎓 Class Information

**Course:** เทคโนโลยีระบบสมองกลฝังตัวและไอโอที  
**Level:** ปวช.2  
**Project:** BreathFlow Light Box

---

> 💡 Developed for educational purposes.