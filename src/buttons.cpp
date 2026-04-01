#include "buttons.h"

void ButtonManager::begin(uint8_t leftPin, uint8_t rightPin) {
    _left.pin = leftPin;
    _right.pin = rightPin;
    pinMode(leftPin, INPUT_PULLUP);
    pinMode(rightPin, INPUT_PULLUP);
}

void ButtonManager::update() {
    processButton(_left);
    processButton(_right);
}

ButtonEvent ButtonManager::leftEvent() {
    ButtonEvent e = _left.pending;
    _left.pending = ButtonEvent::NONE;
    return e;
}

ButtonEvent ButtonManager::rightEvent() {
    ButtonEvent e = _right.pending;
    _right.pending = ButtonEvent::NONE;
    return e;
}

void ButtonManager::processButton(Button& btn) {
    bool reading = digitalRead(btn.pin);
    unsigned long now = millis();

    // Debounce
    if (reading != btn.lastReading) {
        btn.debounceTime = now;
    }
    btn.lastReading = reading;

    if ((now - btn.debounceTime) < DEBOUNCE_MS) return;

    bool prevStable = btn.stableState;
    btn.stableState = reading;

    // Pressed (active LOW): transition HIGH -> LOW
    if (prevStable == HIGH && btn.stableState == LOW) {
        btn.pressStart = now;
        btn.longFired = false;
    }

    // Held: check for long press while still pressed
    if (btn.stableState == LOW && !btn.longFired) {
        if ((now - btn.pressStart) >= LONG_PRESS_MS) {
            btn.pending = ButtonEvent::LONG_PRESS;
            btn.longFired = true;
        }
    }

    // Released: transition LOW -> HIGH
    if (prevStable == LOW && btn.stableState == HIGH) {
        if (!btn.longFired) {
            btn.pending = ButtonEvent::SHORT_PRESS;
        }
    }
}
