#include <Servo.h>
#include <SoftwareSerial.h>
#include <string.h>
#include <stdio.h>

SoftwareSerial espSerial(2, 3);

#define TRIG_PIN 8
#define ECHO_PIN 9

#define SERVO1_PIN 5
#define SERVO2_PIN 6
#define SERVO3_PIN 10

#define MOTOR_IN1 11
#define MOTOR_IN2 12

Servo servo1;
Servo servo2;
Servo servo3;

bool picked = false;

const char* esp32IP = "192.168.1.105";

void sendAT(const char* cmd, int waitTime) {
  espSerial.println(cmd);

  unsigned long start = millis();
  while (millis() - start < waitTime) {
    while (espSerial.available()) {
      Serial.write(espSerial.read());
    }
  }
}

void connectWiFi() {
  sendAT("AT", 1000);
  sendAT("AT+CWMODE=1", 1000);
  sendAT("AT+CWJAP=\"Sabari\",\"12457801\"", 10000);
  Serial.println("ESP8266 Connected");
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.034 / 2.0;

  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

void stopGripperMotor() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
}

void gripperClose() {
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
}

void gripperOpen() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, HIGH);
}

bool sendHttpCommand(const char* path) {
  sendAT("AT+CIPCLOSE", 1000);

  char tcpCmd[80];
  sprintf(tcpCmd, "AT+CIPSTART=\"TCP\",\"%s\",80", esp32IP);
  sendAT(tcpCmd, 3000);

  char request[150];
  sprintf(request,
          "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n",
          path, esp32IP);

  char sendCmd[30];
  sprintf(sendCmd, "AT+CIPSEND=%d", strlen(request));
  sendAT(sendCmd, 2000);

  espSerial.print(request);
  delay(1500);

  sendAT("AT+CIPCLOSE", 1000);

  Serial.print("Sent: ");
  Serial.println(path);

  return true;
}

void sendStopCommand() {
  sendHttpCommand("/stop");
}

void sendForwardCommand() {
  sendHttpCommand("/forward");
}

void pickObject() {
  Serial.println("Picking object...");

  servo1.write(90);
  delay(700);

  servo2.write(140);
  delay(700);

  servo3.write(40);
  delay(700);

  gripperClose();
  delay(1000);

  stopGripperMotor();

  servo3.write(90);
  delay(700);

  servo2.write(90);
  delay(700);

  servo1.write(140);
  delay(700);

  gripperOpen();
  delay(1000);

  stopGripperMotor();

  servo1.write(90);
  servo2.write(90);
  servo3.write(90);
  delay(500);
}

void setup() {
  Serial.begin(9600);
  espSerial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo3.attach(SERVO3_PIN);

  servo1.write(90);
  servo2.write(90);
  servo3.write(90);

  stopGripperMotor();
  connectWiFi();

  Serial.println("System Ready");
}

void loop() {
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance <= 10 && !picked) {
    sendStopCommand();
    delay(500);

    pickObject();
    delay(500);

    sendForwardCommand();
    picked = true;
  }

  if (distance > 15) {
    picked = false;
  }

  delay(200);
}