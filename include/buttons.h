#pragma once
#include <Arduino.h>
#include "config.h"

enum class ButtonEvent { NONE, SHORT_PRESS, LONG_PRESS };

class ButtonManager {
public:
    void begin(uint8_t leftPin, uint8_t rightPin);
    void update();

    ButtonEvent leftEvent();   // Consumes and returns pending event
    ButtonEvent rightEvent();  // Consumes and returns pending event

private:
    struct Button {
        uint8_t pin = 0;
        bool lastReading = HIGH;
        bool stableState = HIGH;
        unsigned long debounceTime = 0;
        unsigned long pressStart = 0;
        bool longFired = false;
        ButtonEvent pending = ButtonEvent::NONE;
    };

    Button _left, _right;
    void processButton(Button& btn);
};
