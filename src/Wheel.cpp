#include "Wheel.h"

Wheel::Wheel(int pinForwardNumber, int pinBackNumber, int pinSensorsNumber) {
    pinForward = pinForwardNumber;
    pinBack = pinBackNumber;
    pinSensor = pinSensorsNumber;
}

void Wheel::begin() {
    pinMode(pinForward, OUTPUT);
    pinMode(pinBack, OUTPUT);

    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, LOW);

    pinMode(pinSensor, INPUT);
    previousState = digitalRead(pinSensor);

    Serial.print("Колесо готово к работе. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
};

void Wheel::startForward() {
    digitalWrite(pinBack, LOW);
    digitalWrite(pinForward, HIGH);
    Serial.print("Колесо крутится вперед. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
}

void Wheel::startBack() {
    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, HIGH);
    Serial.print("Колесо крутится назад. Pin Forward: ");
    Serial.print(pinForward);
    Serial.print(".Pin Back: " + pinBack);
    Serial.print(pinBack);
    Serial.print("\n");
}

void Wheel::stop() {
    digitalWrite(pinForward, LOW);
    digitalWrite(pinBack, LOW);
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