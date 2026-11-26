#pragma once
#include <Arduino.h>


class Wheel {
private:
    int pinForward;
    int pinBack;
    int previousState;

public:
    int pinSensor;

    Wheel(int pinForward, int pinBack, int pinSensor);

    void begin();
    void startForward();
    void startBack();
    void stop();

    int getHallValue();
    int getPreviousState();
    void setPreviousState(int state);
};