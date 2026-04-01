#include "display.h"
#include "config.h"
#include <Wire.h>

void DisplayManager::begin() {
    _u8g2.begin();
    _u8g2.setContrast(200);
}

void DisplayManager::showSplash() {
    _u8g2.clearBuffer();
    _u8g2.setFont(u8g2_font_logisoso22_tr);
    const char* title = "SCALES";
    int w = _u8g2.getStrWidth(title);
    _u8g2.drawStr((128 - w) / 2, 42, title);
    _u8g2.setFont(u8g2_font_5x8_tr);
    const char* sub = "v1.0";
    w = _u8g2.getStrWidth(sub);
    _u8g2.drawStr((128 - w) / 2, 58, sub);
    _u8g2.sendBuffer();
}

void DisplayManager::showCalibrationNeeded() {
    _u8g2.clearBuffer();
    drawCentered("CALIBRATION", 14, u8g2_font_7x13B_tr);
    drawSeparator(17);
    drawCentered("No calibration", 34, u8g2_font_6x10_tr);
    drawCentered("data found", 46, u8g2_font_6x10_tr);
    drawSeparator(50);
    drawButtonLabels("START", "");
    _u8g2.sendBuffer();
}

void DisplayManager::showCalibrationStep(int step, const char* instruction, bool waiting) {
    _u8g2.clearBuffer();

    // Title bar
    char title[20];
    snprintf(title, sizeof(title), "CALIBRATE %d/2", step);
    drawCentered(title, 14, u8g2_font_7x13B_tr);
    drawSeparator(17);

    // Instruction text - split on newline if present
    _u8g2.setFont(u8g2_font_6x10_tr);
    const char* nl = strchr(instruction, '\n');
    if (nl) {
        // Two lines
        char line1[32];
        int len = nl - instruction;
        if (len > 31) len = 31;
        strncpy(line1, instruction, len);
        line1[len] = '\0';
        int w1 = _u8g2.getStrWidth(line1);
        _u8g2.drawStr((128 - w1) / 2, 33, line1);
        int w2 = _u8g2.getStrWidth(nl + 1);
        _u8g2.drawStr((128 - w2) / 2, 45, nl + 1);
    } else {
        int w = _u8g2.getStrWidth(instruction);
        _u8g2.drawStr((128 - w) / 2, 38, instruction);
    }

    drawSeparator(50);

    if (waiting) {
        drawButtonLabels("OK", "");
    } else {
        drawCentered("...", 62, u8g2_font_6x10_tr);
    }

    _u8g2.sendBuffer();
}

void DisplayManager::showCalibrationDone() {
    _u8g2.clearBuffer();
    drawCentered("CALIBRATION", 14, u8g2_font_7x13B_tr);
    drawSeparator(17);
    _u8g2.setFont(u8g2_font_open_iconic_check_2x_t);
    _u8g2.drawGlyph(56, 40, 0x40); // checkmark
    drawCentered("Complete!", 54, u8g2_font_6x10_tr);
    _u8g2.sendBuffer();
}

void DisplayManager::showWeighing(float value, const char* unitLabel,
                                   bool tared, bool stable, bool overweight) {
    _u8g2.clearBuffer();

    // Status bar
    drawStatusBar(tared ? "TARE" : "", unitLabel);
    drawSeparator(13);

    // Overweight border
    if (overweight) {
        _u8g2.drawFrame(0, 0, 128, 64);
        _u8g2.drawFrame(1, 1, 126, 62);
    }

    // Weight value - large font, right-aligned with margin
    _u8g2.setFont(u8g2_font_logisoso28_tr);

    char buf[16];
    formatWeight(buf, sizeof(buf), value);

    int w = _u8g2.getStrWidth(buf);
    _u8g2.drawStr(124 - w, 45, buf);

    // Stability dot
    if (stable && !overweight) {
        _u8g2.drawDisc(4, 36, 2);
    }

    // Overweight indicator in status area
    if (overweight) {
        _u8g2.setFont(u8g2_font_6x10_tr);
        const char* ovr = "OVER!";
        int ow = _u8g2.getStrWidth(ovr);
        _u8g2.drawStr((128 - ow) / 2, 11, ovr);
    }

    drawSeparator(50);

    // Button labels
    drawButtonLabels(tared ? "ZERO" : "TARE", "UNIT");

    _u8g2.sendBuffer();
}

// --- Private helpers ---

void DisplayManager::drawButtonLabels(const char* left, const char* right) {
    _u8g2.setFont(u8g2_font_5x8_tr);
    if (left && left[0]) {
        int w = _u8g2.getStrWidth(left);
        _u8g2.drawStr(BTN_LEFT_CENTER_X - w / 2, 62, left);
    }
    if (right && right[0]) {
        int w = _u8g2.getStrWidth(right);
        _u8g2.drawStr(BTN_RIGHT_CENTER_X - w / 2, 62, right);
    }
}

void DisplayManager::drawStatusBar(const char* leftText, const char* rightText) {
    _u8g2.setFont(u8g2_font_6x10_tr);
    if (leftText && leftText[0]) {
        _u8g2.drawStr(2, 11, leftText);
    }
    if (rightText && rightText[0]) {
        int w = _u8g2.getStrWidth(rightText);
        _u8g2.drawStr(126 - w, 11, rightText);
    }
}

void DisplayManager::drawSeparator(int y) {
    _u8g2.drawHLine(0, y, 128);
}

void DisplayManager::drawCentered(const char* text, int y, const uint8_t* font) {
    _u8g2.setFont(font);
    int w = _u8g2.getStrWidth(text);
    _u8g2.drawStr((128 - w) / 2, y, text);
}

void DisplayManager::formatWeight(char* buf, size_t len, float value) {
    float absVal = fabsf(value);
    if (absVal < 10.0f) {
        snprintf(buf, len, "%.2f", value);
    } else if (absVal < 100.0f) {
        snprintf(buf, len, "%.1f", value);
    } else if (absVal < 10000.0f) {
        snprintf(buf, len, "%.1f", value);
    } else {
        snprintf(buf, len, "%.0f", value);
    }
}
