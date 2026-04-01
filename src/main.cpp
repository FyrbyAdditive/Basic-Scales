#include <Arduino.h>
#include "config.h"
#include "display.h"
#include "scale.h"
#include "buttons.h"
#include "storage.h"

// --- Global instances ---
DisplayManager display;
ScaleManager   scale;
ButtonManager  buttons;
StorageManager storage;

// --- State ---
AppState state = AppState::SPLASH;
unsigned long stateEnteredAt = 0;

void enterState(AppState newState) {
    state = newState;
    stateEnteredAt = millis();
}

// --- Setup ---
void setup() {
    Serial.begin(115200);
    Serial.println("Basic Scales - starting...");

    display.begin();
    buttons.begin(PIN_BTN_LEFT, PIN_BTN_RIGHT);
    scale.begin(PIN_HX711_DOUT, PIN_HX711_SCK);
    storage.begin();

    // Load saved unit preference
    uint8_t savedUnit = storage.loadUnit();
    if (savedUnit < static_cast<uint8_t>(WeightUnit::_COUNT)) {
        scale.setUnit(static_cast<WeightUnit>(savedUnit));
    }

    display.showSplash();
    enterState(AppState::SPLASH);
}

// --- Loop ---
void loop() {
    buttons.update();
    unsigned long now = millis();
    unsigned long elapsed = now - stateEnteredAt;

    ButtonEvent leftEvt  = buttons.leftEvent();
    ButtonEvent rightEvt = buttons.rightEvent();

    switch (state) {

    case AppState::SPLASH:
        if (elapsed >= SPLASH_DURATION_MS) {
            if (storage.hasCalibration()) {
                // Load saved calibration
                float factor = storage.loadCalibrationFactor();
                long  offset = storage.loadCalibrationOffset();
                scale.setCalibration(factor, offset);
                Serial.printf("Loaded calibration: factor=%.2f offset=%ld\n", factor, offset);
                enterState(AppState::WEIGHING);
            } else {
                enterState(AppState::CALIBRATION_NEEDED);
            }
        }
        break;

    case AppState::CALIBRATION_NEEDED:
        display.showCalibrationNeeded();
        if (leftEvt == ButtonEvent::SHORT_PRESS) {
            enterState(AppState::CALIB_STEP1);
        }
        break;

    case AppState::CALIB_STEP1:
        display.showCalibrationStep(1, "Remove all weight\nfrom the scale", true);
        if (leftEvt == ButtonEvent::SHORT_PRESS) {
            // Show working indicator
            display.showCalibrationStep(1, "Zeroing...", false);
            scale.calibrateZero(20);
            Serial.printf("Tare offset: %ld\n", scale.getCalibrationOffset());
            enterState(AppState::CALIB_STEP2);
        }
        break;

    case AppState::CALIB_STEP2:
        display.showCalibrationStep(2, "Place 1kg weight\non the scale", true);
        if (leftEvt == ButtonEvent::SHORT_PRESS) {
            display.showCalibrationStep(2, "Calibrating...", false);
            float factor = scale.calibrateKnown(CALIB_WEIGHT_GRAMS, 20);
            long  offset = scale.getCalibrationOffset();
            storage.saveCalibration(factor, offset);
            Serial.printf("Calibration saved: factor=%.2f offset=%ld\n", factor, offset);
            enterState(AppState::CALIB_DONE);
        }
        break;

    case AppState::CALIB_DONE:
        display.showCalibrationDone();
        if (elapsed >= CALIB_DONE_DURATION_MS) {
            enterState(AppState::WEIGHING);
        }
        break;

    case AppState::WEIGHING:
    case AppState::OVERWEIGHT: {
        // Update scale reading (non-blocking)
        scale.update();

        float grams = scale.getRawGrams();
        bool overweight = scale.isOverweight();

        // Auto-transition between WEIGHING and OVERWEIGHT
        if (overweight && state == AppState::WEIGHING) {
            enterState(AppState::OVERWEIGHT);
        } else if (!overweight && state == AppState::OVERWEIGHT) {
            enterState(AppState::WEIGHING);
        }

        // Handle buttons
        if (leftEvt == ButtonEvent::SHORT_PRESS) {
            scale.tare();
            Serial.println("Tared");
        }

        if (rightEvt == ButtonEvent::SHORT_PRESS) {
            WeightUnit newUnit = scale.nextUnit();
            storage.saveUnit(static_cast<uint8_t>(newUnit));
            Serial.printf("Unit: %s\n", scale.getUnitLabel());
        }

        if (rightEvt == ButtonEvent::LONG_PRESS) {
            Serial.println("Entering re-calibration");
            enterState(AppState::CALIB_STEP1);
            break;
        }

        // Render
        display.showWeighing(
            scale.getConverted(),
            scale.getUnitLabel(),
            scale.isTared(),
            scale.isStable(),
            overweight
        );

        // Serial debug output (throttled)
        static unsigned long lastPrint = 0;
        if (now - lastPrint > 500) {
            Serial.printf("%.1f g (%.3f %s) raw_adc=%ld factor=%.2f offset=%ld %s%s\n",
                grams,
                scale.getConverted(),
                scale.getUnitLabel(),
                scale.getRawADC(),
                scale.getCalibrationFactor(),
                scale.getCalibrationOffset(),
                scale.isTared() ? "[TARE] " : "",
                overweight ? "[OVER]" : "");
            lastPrint = now;
        }
        break;
    }

    } // switch
}
