#include <WiFi.h>
#include <Wire.h>
#include <HTTPClient.h>
#include <math.h>

// Wi-Fi
const char* ssid = "iiii";
const char* password = "123456as";
const char* car_ip = "10.254.77.191";
String baseURL = "http://" + String(car_ip);

// MPU6050
const int MPU_ADDR = 0x68;
int16_t accX, accY, accZ;

void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi Connected! IP: " + WiFi.localIP().toString());
}

void sendCommand(String cmd, String info) {
  HTTPClient http;
  http.begin(baseURL + "/" + cmd);
  int code = http.GET();
  http.end();

  Serial.println("⏱️ " + info + " → " + cmd + " → HTTP " + String(code));
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  connectWiFi();

  // Wake up MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
}

void loop() {
  // قراءة التسارع
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);
  accX = Wire.read() << 8 | Wire.read();
  accY = Wire.read() << 8 | Wire.read();
  accZ = Wire.read() << 8 | Wire.read();

  // حساب الزوايا
  float pitch = atan2(accX, accZ) * 180.0 / PI;  // أمام ↔ خلف
  float roll  = atan2(accY, accZ) * 180.0 / PI;  // يمين ↔ يسار

  String status = "Pitch=" + String(pitch, 1) + "  Roll=" + String(roll, 1);

  // أولويات الحركة
  if (pitch > 60) {
    sendCommand("backward", status);
  } else if (pitch < -60) {
    sendCommand("forward", status);
  } else if (roll > 60) {
    sendCommand("right", status);
  } else if (roll < -60) {
    sendCommand("left", status);
  } else {
    sendCommand("stop", status);
  }

  delay(20); // سريع
}
