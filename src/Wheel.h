#pragma once
#include <Arduino.h>


class Wheel {
private:
    int pinForward;
    int pinBack;
    int previousState;
    int pinPwm;

public:
    int pinSensor;

    Wheel(int pinForward, int pinBack, int pinSensor, int pinPwm);

    void begin();
    void startForward();
    void startBack();
    void stop();

    int getHallValue();
    int getPreviousState();
    void setPreviousState(int state);

    void setSpeed(int speed);
};