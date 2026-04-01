#pragma once
#include <Arduino.h>

// --- Pin Assignments (adjust to match your Grove Shield wiring) ---
constexpr uint8_t PIN_HX711_DOUT = D0;   // HX711 data out
constexpr uint8_t PIN_HX711_SCK  = D1;   // HX711 serial clock
constexpr uint8_t PIN_BTN_LEFT   = D3;   // Left button (Tare) - active LOW
constexpr uint8_t PIN_BTN_RIGHT  = D2;   // Right button (Function) - active LOW

// I2C for OLED: D4 (SDA) / D5 (SCL) - handled by Wire defaults

// --- Scale ---
constexpr float MAX_WEIGHT_GRAMS   = 5000.0f;
constexpr float ZERO_SNAP_GRAMS    = 0.5f;
constexpr float SMOOTHING_ALPHA    = 0.3f;
constexpr float CALIB_WEIGHT_GRAMS = 1000.0f;  // 1 kg calibration weight

// --- Button Timing ---
constexpr unsigned long DEBOUNCE_MS   = 50;
constexpr unsigned long LONG_PRESS_MS = 3000;

// --- Display ---
constexpr unsigned long SPLASH_DURATION_MS     = 1500;
constexpr unsigned long CALIB_DONE_DURATION_MS  = 1500;

// Button label X positions (centered under physical buttons)
constexpr int BTN_LEFT_CENTER_X  = 16;   // 128 / 8
constexpr int BTN_RIGHT_CENTER_X = 112;  // 128 - 16
