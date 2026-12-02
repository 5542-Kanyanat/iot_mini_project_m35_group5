#include <Adafruit_NeoPixel.h>

// กำหนดขาเซนเซอร์
#define TRIG_PIN 10
#define ECHO_PIN 11
#define PIR_PIN 2

// กำหนดขามอเตอร์ L298N
#define IN1 5
#define IN2 6
#define IN3 8
#define IN4 12

// กำหนดขาปุ่มกด
#define BUTTON_PIN 7

// กำหนดขา LED Strip
#define LED_PIN 9
#define NUM_LEDS 8

Adafruit_NeoPixel strip(
  NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800
);

bool robotOn = false;
bool lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  strip.begin();
  strip.show();

  stopMotor();
}

// อ่านระยะทางจาก HC-SR04
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return 999;

  return duration * 0.0343 / 2;
}

// มอเตอร์เดินหน้า
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// มอเตอร์ถอยหลัง
void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// เลี้ยวซ้าย
void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// หยุดมอเตอร์
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ไฟ LED แสดงสถานะ
void setLED(int r, int g, int b) {
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void loop() {

  // ตรวจสอบปุ่มเปิด-ปิด
  bool buttonState = digitalRead(BUTTON_PIN);

  if (buttonState != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > 50) {
    static bool buttonHandled = false;

    if (buttonState == LOW && !buttonHandled) {
      robotOn = !robotOn;
      buttonHandled = true;
    }

    if (buttonState == HIGH) {
      buttonHandled = false;
    }
  }

  lastButtonState = buttonState;

  // ถ้าปิดระบบ
  if (!robotOn) {
    stopMotor();
    setLED(0, 0, 0);
    return;
  }

  // ตรวจจับการเคลื่อนไหวด้วย PIR
  int motion = digitalRead(PIR_PIN);

  if (motion == LOW) {
    stopMotor();
    setLED(0, 0, 255);
    return;
  }

  // ตรวจสอบระยะสิ่งกีดขวาง
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= 20) {

    // พบสิ่งกีดขวาง
    stopMotor();
    setLED(255, 0, 0);
    delay(200);

    // ถอยหลัง
    backward();
    delay(350);

    stopMotor();
    delay(150);

    // เลี้ยวซ้าย
    turnLeft();
    delay(450);

    stopMotor();
    delay(150);

  } else {

    // ไม่มีสิ่งกีดขวาง
    forward();
    setLED(0, 255, 0);

  }
}


