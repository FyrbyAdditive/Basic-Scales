#include "scale.h"
#include "config.h"
#include <math.h>

// Conversion factors: multiply grams by these to get target unit
static constexpr float FACTORS[] = {
    1.0f,           // GRAMS
    0.001f,         // KILOGRAMS
    0.03527396f,    // OUNCES
    0.00220462f,    // POUNDS
    1.0f / 37.799f, // TAEL (Chinese/HK)
    5.0f,           // CARAT
    1.0f / 31.1035f // TROY_OZ
};

static const char* LABELS[] = {
    "g", "kg", "oz", "lb", "tl", "ct", "t oz"
};

void ScaleManager::begin(uint8_t dout, uint8_t sck) {
    _hx711.begin(dout, sck);
}

bool ScaleManager::isReady() {
    return _hx711.is_ready();
}

bool ScaleManager::update() {
    if (!_hx711.is_ready()) return false;

    _lastRawGrams = _hx711.get_units(1);

    // Guard against NaN from bad scale factor
    if (isnan(_lastRawGrams) || isinf(_lastRawGrams)) {
        return false;
    }

    // Exponential smoothing
    _smoothedGrams = SMOOTHING_ALPHA * _lastRawGrams
                   + (1.0f - SMOOTHING_ALPHA) * _smoothedGrams;

    // Zero snap
    if (fabsf(_smoothedGrams) < ZERO_SNAP_GRAMS) {
        _smoothedGrams = 0.0f;
    }

    // Stability tracking
    _stableHistory[_stableIdx] = _smoothedGrams;
    _stableIdx = (_stableIdx + 1) % 8;
    if (_stableIdx == 0) _stableFull = true;

    return true;
}

float ScaleManager::getRawGrams() const {
    return _smoothedGrams;
}

float ScaleManager::getConverted() const {
    return convert(_smoothedGrams, _unit);
}

void ScaleManager::tare(uint8_t samples) {
    _hx711.tare(samples);
    _tared = true;
    _smoothedGrams = 0.0f;
    // Reset stability history
    for (auto& v : _stableHistory) v = 0.0f;
    _stableIdx = 0;
    _stableFull = false;
}

bool ScaleManager::isTared() const {
    return _tared;
}

void ScaleManager::setUnit(WeightUnit unit) {
    _unit = unit;
}

WeightUnit ScaleManager::getUnit() const {
    return _unit;
}

WeightUnit ScaleManager::nextUnit() {
    uint8_t next = (static_cast<uint8_t>(_unit) + 1)
                 % static_cast<uint8_t>(WeightUnit::_COUNT);
    _unit = static_cast<WeightUnit>(next);
    return _unit;
}

const char* ScaleManager::getUnitLabel() const {
    return unitLabel(_unit);
}

const char* ScaleManager::unitLabel(WeightUnit unit) {
    return LABELS[static_cast<uint8_t>(unit)];
}

bool ScaleManager::isOverweight() const {
    return fabsf(_smoothedGrams) > MAX_WEIGHT_GRAMS;
}

bool ScaleManager::isStable() const {
    if (!_stableFull) return false;
    float minVal = _stableHistory[0], maxVal = _stableHistory[0];
    for (int i = 1; i < 8; i++) {
        if (_stableHistory[i] < minVal) minVal = _stableHistory[i];
        if (_stableHistory[i] > maxVal) maxVal = _stableHistory[i];
    }
    return (maxVal - minVal) < 0.5f;  // Within 0.5g spread
}

void ScaleManager::calibrateZero(uint8_t samples) {
    _hx711.tare(samples);
}

float ScaleManager::calibrateKnown(float knownMassGrams, uint8_t samples) {
    float reading = _hx711.get_value(samples);
    Serial.printf("HX711 raw value: %.2f, known mass: %.2f\n", reading, knownMassGrams);
    float factor = reading / knownMassGrams;
    if (factor == 0.0f || isnan(factor) || isinf(factor)) {
        Serial.println("ERROR: invalid calibration factor, using fallback");
        factor = 1.0f;
    }
    _hx711.set_scale(factor);
    return factor;
}

void ScaleManager::setCalibration(float factor, long offset) {
    _hx711.set_scale(factor);
    _hx711.set_offset(offset);
}

float ScaleManager::getCalibrationFactor() {
    return _hx711.get_scale();
}

long ScaleManager::getCalibrationOffset() {
    return _hx711.get_offset();
}

long ScaleManager::getRawADC() {
    return _hx711.read();
}

float ScaleManager::convert(float grams, WeightUnit unit) {
    return grams * FACTORS[static_cast<uint8_t>(unit)];
}
