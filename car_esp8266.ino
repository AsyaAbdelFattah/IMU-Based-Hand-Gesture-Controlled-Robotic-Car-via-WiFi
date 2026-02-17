#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Wi-Fi
const char* ssid = "iiii";
const char* password = "123456as";

#define ENA D7
#define ENB D8
#define IN1 D1
#define IN2 D2
#define IN3 D5
#define IN4 D6

ESP8266WebServer server(80);

void setupMotors() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void turnLeft() {
  analogWrite(ENA, 150); analogWrite(ENB,150);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA,150); analogWrite(ENB, 150);
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void moveForward() {
  analogWrite(ENA, 150); analogWrite(ENB,150);
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, 150); analogWrite(ENB, 150);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
}

void setupRoutes() {
  server.on("/", []() {
    server.send(200, "text/plain", "Car Ready");
  });
  server.on("/forward", []() {
    moveForward(); server.send(200, "text/plain", "Moving forward");
  });
  server.on("/backward", []() {
    moveBackward(); server.send(200, "text/plain", "Moving backward");
  });
  server.on("/left", []() {
    turnLeft(); server.send(200, "text/plain", "Turning left");
  });
  server.on("/right", []() {
    turnRight(); server.send(200, "text/plain", "Turning right");
  });
  server.on("/stop", []() {
    stopMotors(); server.send(200, "text/plain", "Stopped");
  });
}

void setup() {
  Serial.begin(115200);
  Serial.println("🚀 ESP is starting...");

  setupMotors();
  Serial.println("Motors initialized.");

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  setupRoutes();
  Serial.println("HTTP server started.");
  server.begin();
}


void loop() {
  server.handleClient();
}
