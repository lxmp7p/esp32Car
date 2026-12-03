#include "Wheel.h"

Wheel::Wheel(int pinForwardNumber, int pinBackNumber, int pinSensorsNumber, int pinPwmNumber) {
    pinForward = pinForwardNumber;
    pinBack = pinBackNumber;
    pinSensor = pinSensorsNumber;
    pinPwm = pinPwmNumber;
}

void Wheel::begin() {
    pinMode(pinForward, OUTPUT);
    pinMode(pinBack, OUTPUT);

    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, LOW);

    analogWrite(pinPwm, 255);

    pinMode(pinSensor, INPUT);
    previousState = digitalRead(pinSensor);

    Serial.print("Колесо готово к работе. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
};

void Wheel::startForward() {
    analogWrite(pinPwm, 0);
    digitalWrite(pinBack, LOW);
    digitalWrite(pinForward, HIGH);
    analogWrite(pinPwm, 255);

    Serial.print("Колесо крутится вперед. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
}

void Wheel::startBack() {
    analogWrite(pinPwm, 0);
    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, HIGH);
    analogWrite(pinPwm, 254);
    Serial.print("Колесо крутится назад. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
}

void Wheel::stop() {
    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, LOW);
    analogWrite(pinPwm, 0);
    Serial.print("Колесо остановилось. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
}

int Wheel::getHallValue() {
    return digitalRead(pinSensor);
}

int Wheel::getPreviousState() {
    return previousState;
}

void Wheel::setPreviousState(int state) {
    previousState = state;
}

void Wheel::setSpeed(int speed) {
    speed = constrain(speed, 0, 255);
    analogWrite(pinPwm, speed);
}
