#pragma once
#include <U8g2lib.h>

enum class AppState {
    SPLASH,
    CALIBRATION_NEEDED,
    CALIB_STEP1,
    CALIB_STEP2,
    CALIB_DONE,
    WEIGHING,
    OVERWEIGHT
};

class DisplayManager {
public:
    void begin();

    void showSplash();
    void showCalibrationNeeded();
    void showCalibrationStep(int step, const char* instruction, bool waiting);
    void showCalibrationDone();
    void showWeighing(float value, const char* unitLabel, bool tared,
                      bool stable, bool overweight);

private:
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C _u8g2{U8G2_R0, U8X8_PIN_NONE};

    void drawButtonLabels(const char* left, const char* right);
    void drawStatusBar(const char* leftText, const char* rightText);
    void drawSeparator(int y);
    void drawCentered(const char* text, int y, const uint8_t* font);
    static void formatWeight(char* buf, size_t len, float value);
};
