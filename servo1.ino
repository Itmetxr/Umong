#include <Arduino.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include <Firebase_ESP_Client.h>

// ===== WiFi =====
#define WIFI_SSID "guitar"
#define WIFI_PASSWORD "....1234"

// ===== Firebase =====
#define API_KEY "AIzaSyCjx_YksAUm90JXCrjxG16NKh1zVOgGanM"
#define DATABASE_URL "https://umong-8b346-default-rtdb.asia-southeast1.firebasedatabase.app/"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// ===== Hardware =====
#define SERVO_PIN 26
#define trigPin 5
#define echoPin 19
#define buzzer 23

Servo servoMotor;

const int OPEN_ANGLE = 90;
const int CLOSE_ANGLE = 0;

const float BIN_HEIGHT = 30.0;
const float OPEN_DISTANCE = 5.0;

bool statusOpen = false;   // เปลี่ยนชื่อจาก lidOpen
String levelColor = "GREEN";

// ---------- อ่านระยะ ----------
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.0343 / 2.0;
}

void setup() {
  Serial.begin(115200);

  servoMotor.attach(SERVO_PIN);
  servoMotor.write(CLOSE_ANGLE);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);

  // ===== WiFi =====
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  // ===== Firebase =====
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  auth.user.email = "teamproject@gmail.com";
  auth.user.password = "123456";

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Ready");
}

void loop() {
  float raw = readDistance();
  if (raw < 0) return;
  float distance = BIN_HEIGHT - raw;   // ← แก้เป็นแบบนี้
  if (distance < 0) distance = 0;      // ← เพิ่มบรรทัดนี้


  // % เต็มถัง
  float percent = (distance / BIN_HEIGHT) * 100.0;
  percent = constrain(percent, 0, 100);

  // ===== สีสถานะ =====
  if (distance < 3) {
    levelColor = "GREEN";
  }
  else if (distance <= 5) {
    levelColor = "YELLOW";
  }
  else {
    levelColor = "RED";
  }

  // ===== ควบคุม Servo =====
  if (raw <= OPEN_DISTANCE) {
    if (!statusOpen) {
      servoMotor.write(OPEN_ANGLE);
      digitalWrite(buzzer, LOW);   // เปิดฝา → ไม่ร้อง
      statusOpen = true;
    }
  } else {
    if (statusOpen) {
      servoMotor.write(CLOSE_ANGLE);

      // 🔔 buzzer ตอนปิดฝา
      digitalWrite(buzzer, HIGH);
      delay(200);
      digitalWrite(buzzer, LOW);

      statusOpen = false;
    }
  }

  // ===== ส่งขึ้น Firebase =====
  if (Firebase.ready()) {
    Firebase.RTDB.setFloat(&fbdo, "/umong/distance", distance);
    Firebase.RTDB.setFloat(&fbdo, "/umong/percent", percent);
    Firebase.RTDB.setString(&fbdo, "/umong/color", levelColor);
    Firebase.RTDB.setBool(&fbdo, "/umong/status", statusOpen);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" | %: ");
    Serial.print(percent);
    Serial.print(" | Color: ");
    Serial.print(levelColor);
    Serial.print(" | Status: ");
    Serial.println(statusOpen ? "OPEN" : "CLOSE");
  }

  delay(1000);
}
