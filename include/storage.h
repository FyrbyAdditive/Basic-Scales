#pragma once
#include <Preferences.h>
#include <stdint.h>

class StorageManager {
public:
    void begin();

    bool hasCalibration();
    void saveCalibration(float factor, long offset);
    float loadCalibrationFactor();
    long loadCalibrationOffset();

    void saveUnit(uint8_t unitIndex);
    uint8_t loadUnit();

    void clear();

private:
    Preferences _prefs;
    static constexpr const char* NS = "scales";
};
