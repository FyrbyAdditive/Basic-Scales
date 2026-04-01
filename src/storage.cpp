#include "storage.h"

void StorageManager::begin() {
    _prefs.begin(NS, false);
}

bool StorageManager::hasCalibration() {
    return _prefs.getBool("cal_ok", false);
}

void StorageManager::saveCalibration(float factor, long offset) {
    _prefs.putFloat("cal_f", factor);
    _prefs.putLong("cal_o", offset);
    _prefs.putBool("cal_ok", true);
}

float StorageManager::loadCalibrationFactor() {
    return _prefs.getFloat("cal_f", 1.0f);
}

long StorageManager::loadCalibrationOffset() {
    return _prefs.getLong("cal_o", 0);
}

void StorageManager::saveUnit(uint8_t unitIndex) {
    _prefs.putUChar("unit", unitIndex);
}

uint8_t StorageManager::loadUnit() {
    return _prefs.getUChar("unit", 0);
}

void StorageManager::clear() {
    _prefs.clear();
}
