#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Sabari";
const char* password = "12457801";

WebServer server(80);

#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void handleStop() {
  stopMotors();
  server.send(200, "text/plain", "STOP");
  Serial.println("STOP received");
}

void handleForward() {
  moveForward();
  server.send(200, "text/plain", "FORWARD");
  Serial.println("FORWARD received");
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  connectWiFi();

  server.on("/stop", handleStop);
  server.on("/forward", handleForward);
  server.begin();

  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi lost...");
    WiFi.reconnect();
    delay(2000);
  }
}