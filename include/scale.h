#pragma once
#include <HX711.h>

enum class WeightUnit : uint8_t {
    GRAMS,
    KILOGRAMS,
    OUNCES,
    POUNDS,
    TAEL,
    CARAT,
    TROY_OZ,
    _COUNT
};

class ScaleManager {
public:
    void begin(uint8_t dout, uint8_t sck);
    bool isReady();

    // Reading
    bool update();                   // Non-blocking: returns true if new reading taken
    float getRawGrams() const;       // Last smoothed reading in grams
    float getConverted() const;      // Last reading in current unit

    // Tare
    void tare(uint8_t samples = 10);
    bool isTared() const;

    // Units
    void setUnit(WeightUnit unit);
    WeightUnit getUnit() const;
    WeightUnit nextUnit();
    const char* getUnitLabel() const;
    static const char* unitLabel(WeightUnit unit);

    // Weight status
    bool isOverweight() const;
    bool isStable() const;

    // Calibration
    void calibrateZero(uint8_t samples = 20);
    float calibrateKnown(float knownMassGrams, uint8_t samples = 20);
    void setCalibration(float factor, long offset);
    float getCalibrationFactor();
    long getCalibrationOffset();
    long getRawADC();

private:
    HX711 _hx711;
    WeightUnit _unit = WeightUnit::GRAMS;
    float _smoothedGrams = 0.0f;
    float _lastRawGrams = 0.0f;
    bool _tared = false;

    // Stability tracking
    float _stableHistory[8] = {};
    uint8_t _stableIdx = 0;
    bool _stableFull = false;

    static float convert(float grams, WeightUnit unit);
};
