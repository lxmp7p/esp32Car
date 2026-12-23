#include <Arduino.h>
#include <WiFi.h>
#include <WiFiAP.h>
#include <WebServer.h>
#include "ServoController.h"
#include "Wheel.h"
#include "creds.h"
#include "frontend.h"

ServoController horizontalServo(50, 30, 90);
ServoController verticalServo(19, 30, 0);

WebServer server(80);

Wheel wheelA(17, 16, 15, 14); //Заднее правое
Wheel wheelB(23, 22, 18, 13); //Заднее левое
Wheel wheelC(26, 25, 34, 4); //Переднее левое
Wheel wheelD(32, 33, 36, 21); //Переднее правое

const int WiFiButtonPin = 27;
const unsigned long HoldTime = 3000;
const int maxSpeed = 255;

bool wasPressed = false;
bool wifiFuncCalled = false;
bool wifiApDisabled = false;
unsigned long pressedAt = 0;

int value;

void runWenicle(int pin) {
  delay(100);
  digitalWrite(pin, HIGH);
  Serial.print(">>> КОЛЕСО ВКЛ, пин: ");
  Serial.println(pin);
}

void stop() {
  wheelA.stop();
  wheelB.stop();
  wheelC.stop();
  wheelD.stop();
  server.send(200, "text/plain", "STOP");
}

void runForward() {
  stop();
  wheelA.startForward();
  wheelC.startForward();
  wheelB.startForward();
  wheelD.startForward();

  wheelA.setSpeed(maxSpeed);
  wheelB.setSpeed(maxSpeed);
  wheelC.setSpeed(maxSpeed);
  wheelD.setSpeed(maxSpeed);

  // Плавный разгон всех колёс одновременно
  // for (int speed = 100; speed <= 255; speed += 10) {
  //     wheelA.setSpeed(speed);
  //     wheelB.setSpeed(speed);
  //     wheelC.setSpeed(speed);
  //     wheelD.setSpeed(speed);

  //     delay(50);
  // }
  server.send(200, "text/plain", "RUN FORWARD");
}

void runBack() {
  stop();
  wheelA.startBack();
  wheelC.startBack();
  wheelB.startBack();
  wheelD.startBack();

  wheelA.setSpeed(maxSpeed);
  wheelB.setSpeed(maxSpeed);
  wheelC.setSpeed(maxSpeed);
  wheelD.setSpeed(maxSpeed);

  // Плавный разгон всех колёс одновременно
  // for (int speed = 100; speed <= 250; speed += 10) {
  //     wheelA.setSpeed(speed);
  //     wheelB.setSpeed(speed);
  //     wheelC.setSpeed(speed);
  //     wheelD.setSpeed(speed);

  //     delay(50);
  // }
  server.send(200, "text/plain", "RUN BACK");
}

void runRight() {
  stop();
  wheelA.startBack();
  wheelB.startBack();
  delay(100);
  wheelC.startForward();
  wheelD.startForward();
  server.send(200, "text/plain", "RIGHT");
}

void runLeft() {
  stop();
  wheelC.startBack();
  wheelD.startBack();
  delay(100);
  wheelA.startForward();
  wheelB.startForward();
  server.send(200, "text/plain", "LEFT");
}

void connectWifi() {
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("HTTP-сервер запущен");
  Serial.println(WiFi.localIP());

  server.begin(); 
}

void createWifi() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(WIFI_SSID_AP, WIFI_PASSWORD_AP)) {
    Serial.println("Ошибка при старте точки доступа"); 
    while (true) delay(1000); 
  }
  IPAddress ip = WiFi.softAPIP();
  Serial.print("Точка доступа запущена. IP: ");
  Serial.println(ip);

  server.begin(); 
}

void setup() {
  Serial.begin(115200);

  wheelA.begin();

  wheelB.begin();

  wheelC.begin();

  wheelD.begin();

  pinMode(WiFiButtonPin, INPUT);

  horizontalServo.begin();
  verticalServo.begin();

  server.on("/", []() {
    server.send(200, "text/html", INDEX_HTML);
  });

  server.on("/forward", runForward);
  server.on("/back", runBack);
  server.on("/left", runLeft);
  server.on("/right", runRight);
  server.on("/stop", stop);

  server.on("/run_a",  HTTP_GET, []() { 
    wheelA.startForward();
    server.send(200, "text/plain", "run A");
  });
  server.on("/run_b",  HTTP_GET, []() { 
    wheelB.startForward();
    server.send(200, "text/plain", "run B");
  });
  server.on("/run_c",  HTTP_GET, []() { 
    wheelC.startForward();
    server.send(200, "text/plain", "run C");
  });
  server.on("/run_d",  HTTP_GET, []() { 
    wheelD.startForward();
    server.send(200, "text/plain", "run D");
  });

  server.on("/camera_left",  HTTP_GET, []() {
     horizontalServo.left();
     server.send(200, "text/plain", "Horizontal: left");
  });
  server.on("/camera_right",  HTTP_GET, []() {
     horizontalServo.right();
     server.send(200, "text/plain", "Horizontal: right");
  });

  server.on("/camera_down",  HTTP_GET, []() {
     verticalServo.left();
     server.send(200, "text/plain", "Vertical: left");
  });
  server.on("/camera_up",  HTTP_GET, []() {
     verticalServo.right();
     server.send(200, "text/plain", "Vertical: left");
  });

  connectWifi();
  analogWriteFrequency(2000);

}

int messageInSend = false;
int messageOutSend = false;

int wheelACount = 0;
int wheelBCount = 0;
int wheelCCount = 0;
int wheelDCount = 0;

void loop() {

  // Колесо A
  int currentStateA = wheelA.getHallValue();
  int previousStateA = wheelA.getPreviousState();

  if (previousStateA == HIGH && currentStateA == LOW) {
    wheelACount++;
    Serial.print("Wheel A срабатывание №");
    Serial.println(wheelACount);
  }

  wheelA.setPreviousState(currentStateA);


  // Колесо B
  int currentStateB = wheelB.getHallValue();
  int previousStateB = wheelB.getPreviousState();

  if (previousStateB == HIGH && currentStateB == LOW) {
    wheelBCount++;
    Serial.print("Wheel B срабатывание №");
    Serial.println(wheelBCount);
  }

  wheelB.setPreviousState(currentStateB);


  // Колесо C
  int currentStateC = wheelC.getHallValue();
  int previousStateC = wheelC.getPreviousState();

  if (previousStateC == HIGH && currentStateC == LOW) {
    wheelCCount++;
    Serial.print("Wheel C срабатывание №");
    Serial.println(wheelCCount);
  }

  wheelC.setPreviousState(currentStateC);


  // Колесо D
  int currentStateD = wheelD.getHallValue();
  int previousStateD = wheelD.getPreviousState();

  if (previousStateD == HIGH && currentStateD == LOW) {
    wheelDCount++;
    Serial.print("Wheel D срабатывание №");
    Serial.println(wheelDCount);
  }

  wheelD.setPreviousState(currentStateD);


  // Кнопка Wi-Fi
  bool isPressed = digitalRead(WiFiButtonPin) == HIGH;

  if (isPressed && !wasPressed) {
    pressedAt = millis();
    wifiFuncCalled = false;
  }

  if (!isPressed) {
    if (messageOutSend == false) {
      Serial.println("Кнопка отжата");
      messageInSend = false;
      messageOutSend = true;
    }
  } else {
    if (messageInSend == false) {
      Serial.println("Кнопка нажата");
      messageInSend = true;
      messageOutSend = false;
    }
  }

  if (isPressed && !wifiFuncCalled && millis() - pressedAt >= HoldTime) {
    if (wifiApDisabled == true) {
      createWifi();
      wifiApDisabled = false;
    } else {
      connectWifi();
      wifiApDisabled = true;
    }
    wifiFuncCalled = true;
  }

  wasPressed = isPressed;

  server.handleClient();
}