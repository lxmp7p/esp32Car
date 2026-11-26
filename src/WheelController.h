#pragma once
#include <Arduino.h>


class WheelController {
private:
    int pinForward;
    int pinBack;
    int previousState;

public:
    int pinSensor;
    WheelController(int pinForward, int pinBack, int pinSensor);
    void begin();
    void startForward();
    void startBack();
    void stop();
    int getHallValue();
    int getPreviousState();
    void setPreviousState(int state);
};