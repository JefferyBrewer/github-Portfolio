// PentacubeGraphics.h 
#pragma once
#include <windows.h>
#include <vector>
#include <string>

class PentacubeGraphics {
private:
    // Font resources
    HFONT hTitleFont;
    HFONT hSubtitleFont;
    HFONT hGameFont;
    HFONT hBoldFont;

    // Animation state 
    ULONGLONG lastAnimationUpdate;
    ULONGLONG rollStartTime;
    int animationFrame;
    std::vector<int> titleDiceValues;
    std::vector<int> finalDiceValues;
    bool isRolling;
    bool needsRedraw;

public:
    PentacubeGraphics() :
        hTitleFont(nullptr), hSubtitleFont(nullptr), hGameFont(nullptr), hBoldFont(nullptr),
        lastAnimationUpdate(0), rollStartTime(0), animationFrame(0),
        titleDiceValues(5, 1), finalDiceValues(5, 1), isRolling(false), needsRedraw(true) {

        // Initialize dice with different starting values
        for (int i = 0; i < 5; i++) {
            titleDiceValues[i] = (i % 6) + 1; // Start with 1,2,3,4,5
            finalDiceValues[i] = (rand() % 6) + 1; // Random final values
        }

        createFonts();

        // Start first roll after delay - using GetTickCount64
        rollStartTime = GetTickCount64() + 2000;
    }

    ~PentacubeGraphics() {
        // Clean up fonts
        if (hTitleFont) DeleteObject(hTitleFont);
        if (hSubtitleFont) DeleteObject(hSubtitleFont);
        if (hGameFont) DeleteObject(hGameFont);
        if (hBoldFont) DeleteObject(hBoldFont);
    }

    void createFonts() {
        // Create title font (large, bold)
        hTitleFont = CreateFont(72, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");

        // Create subtitle font (medium)
        hSubtitleFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");

        // Create game font (normal text)
        hGameFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");

        // Create bold font (headings)
        hBoldFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    }

    // Draw the unified gradient background for all screens
    void drawGradientBackground(HDC hdc, RECT rect) {
        int height = rect.bottom - rect.top;

        for (int y = 0; y < height; y += 4) {
            float ratio = (float)y / height;

            // Purple to blue gradient (same as title screen)
            int r = (int)(102 + (118 - 102) * ratio);
            int g = (int)(126 + (75 - 126) * ratio);
            int b = (int)(234 + (162 - 234) * ratio);

            HBRUSH lineBrush = CreateSolidBrush(RGB(r, g, b));
            RECT lineRect = { rect.left, rect.top + y, rect.right, rect.top + y + 4 };
            FillRect(hdc, &lineRect, lineBrush);
            DeleteObject(lineBrush);
        }
    }

    // Draw the animated title (used on multiple screens)
    void drawTitle(HDC hdc, int windowWidth, int yOffset = 50) {
        SetBkMode(hdc, TRANSPARENT);

        HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

        const char* titleText = "PENTACUBE";
        int titleLen = static_cast<int>(strlen(titleText));

        // Calculate centered position
        SIZE textSize;
        GetTextExtentPoint32A(hdc, titleText, titleLen, &textSize);
        int titleX = (windowWidth - textSize.cx) / 2;
        int titleY = yOffset;

        // Glow effect
        SetTextColor(hdc, RGB(180, 180, 220));
        TextOutA(hdc, titleX - 2, titleY - 2, titleText, titleLen);
        TextOutA(hdc, titleX + 2, titleY + 2, titleText, titleLen);

        // Main title text
        SetTextColor(hdc, RGB(255, 255, 255));
        TextOutA(hdc, titleX, titleY, titleText, titleLen);

        SelectObject(hdc, oldFont);

        // Draw subtitle only on menu screen (larger yOffset means menu)
        if (yOffset > 100) {
            HFONT oldSubFont = (HFONT)SelectObject(hdc, hSubtitleFont);
            const char* subtitleText = "Roll • Score • Conquer";
            int subtitleLen = static_cast<int>(strlen(subtitleText));

            GetTextExtentPoint32A(hdc, subtitleText, subtitleLen, &textSize);
            int subtitleX = (windowWidth - textSize.cx) / 2;
            int subtitleY = titleY + 90;

            SetTextColor(hdc, RGB(200, 200, 255));
            TextOutA(hdc, subtitleX, subtitleY, subtitleText, subtitleLen);

            SelectObject(hdc, oldSubFont);
        }
    }

    // Draw enhanced 3D-style dice
    void drawDice(HDC hdc, int x, int y, int size, int value, bool isKept = false) {
        // Draw shadow first
        RECT shadowRect = { x + 4, y + 4, x + size + 4, y + size + 4 };
        HBRUSH shadowBrush = CreateSolidBrush(RGB(80, 80, 120));
        FillRect(hdc, &shadowRect, shadowBrush);
        DeleteObject(shadowBrush);

        // Main dice face - white or light blue if kept
        COLORREF diceColor = isKept ? RGB(220, 255, 220) : RGB(255, 255, 255);
        RECT diceRect = { x, y, x + size, y + size };
        HBRUSH diceBrush = CreateSolidBrush(diceColor);
        FillRect(hdc, &diceRect, diceBrush);
        DeleteObject(diceBrush);

        // 3D effect - highlight top and left edges
        HPEN highlightPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
        HPEN oldPen = (HPEN)SelectObject(hdc, highlightPen);
        MoveToEx(hdc, x, y + size - 1, NULL);
        LineTo(hdc, x, y);
        LineTo(hdc, x + size - 1, y);
        SelectObject(hdc, oldPen);
        DeleteObject(highlightPen);

        // 3D effect - shadow bottom and right edges
        HPEN shadowPen = CreatePen(PS_SOLID, 2, RGB(180, 180, 180));
        oldPen = (HPEN)SelectObject(hdc, shadowPen);
        MoveToEx(hdc, x + size - 1, y, NULL);
        LineTo(hdc, x + size - 1, y + size - 1);
        LineTo(hdc, x, y + size - 1);
        SelectObject(hdc, oldPen);
        DeleteObject(shadowPen);

        // Main border
        HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(120, 120, 120));
        oldPen = (HPEN)SelectObject(hdc, borderPen);
        Rectangle(hdc, x, y, x + size, y + size);
        SelectObject(hdc, oldPen);
        DeleteObject(borderPen);

        // Draw dots
        drawDiceDots(hdc, x, y, size, value, isKept);
    }

    // Enhanced dice dots with better visual appearance
    void drawDiceDots(HDC hdc, int x, int y, int size, int value, bool isKept = false) {
        COLORREF dotColor = isKept ? RGB(255, 20, 60) : RGB(0, 0, 0);
        HBRUSH dotBrush = CreateSolidBrush(dotColor);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, dotBrush);

        int dotSize = size / 8; // Slightly larger dots
        int centerX = x + size / 2;
        int centerY = y + size / 2;
        int offset = size / 3;

        // Draw dots with slight 3D effect
        auto drawDot = [&](int dotX, int dotY) {
            // Shadow dot
            Ellipse(hdc, dotX - dotSize + 1, dotY - dotSize + 1,
                dotX + dotSize + 1, dotY + dotSize + 1);
            // Main dot
            HBRUSH mainDotBrush = CreateSolidBrush(dotColor);
            HBRUSH tempOld = (HBRUSH)SelectObject(hdc, mainDotBrush);
            Ellipse(hdc, dotX - dotSize, dotY - dotSize, dotX + dotSize, dotY + dotSize);
            SelectObject(hdc, tempOld);
            DeleteObject(mainDotBrush);
            };

        switch (value) {
        case 1:
            drawDot(centerX, centerY);
            break;
        case 2:
            drawDot(centerX - offset, centerY - offset);
            drawDot(centerX + offset, centerY + offset);
            break;
        case 3:
            drawDot(centerX - offset, centerY - offset);
            drawDot(centerX, centerY);
            drawDot(centerX + offset, centerY + offset);
            break;
        case 4:
            drawDot(centerX - offset, centerY - offset);
            drawDot(centerX + offset, centerY - offset);
            drawDot(centerX - offset, centerY + offset);
            drawDot(centerX + offset, centerY + offset);
            break;
        case 5:
            drawDot(centerX - offset, centerY - offset);
            drawDot(centerX + offset, centerY - offset);
            drawDot(centerX, centerY);
            drawDot(centerX - offset, centerY + offset);
            drawDot(centerX + offset, centerY + offset);
            break;
        case 6:
            drawDot(centerX - offset, centerY - offset);
            drawDot(centerX + offset, centerY - offset);
            drawDot(centerX - offset, centerY);
            drawDot(centerX + offset, centerY);
            drawDot(centerX - offset, centerY + offset);
            drawDot(centerX + offset, centerY + offset);
            break;
        }

        SelectObject(hdc, oldBrush);
        DeleteObject(dotBrush);
    }

    // Draw title screen dice with animation
    void drawTitleDice(HDC hdc, int windowWidth) {
        const int diceSize = 60; // Larger for title
        const int diceSpacing = 80;
        const int startX = (windowWidth - (5 * diceSpacing - (diceSpacing - diceSize))) / 2;
        const int diceY = 280;

        for (int i = 0; i < 5; i++) {
            int x = startX + i * diceSpacing;
            drawDice(hdc, x, diceY, diceSize, titleDiceValues[i]);
        }
    }

    // Draw game dice (used in actual gameplay) - CENTERED AND 10% LARGER
    void drawGameDice(HDC hdc, const std::vector<int>& values, const std::vector<bool>& kept) {
        const int diceSize = 75;
        const int diceSpacing = 105;
        const int windowWidth = 1400;
        const int totalDiceWidth = 5 * diceSpacing - (diceSpacing - diceSize);
        const int startX = (windowWidth - totalDiceWidth) / 2; // CENTERED
        const int diceY = 120; // Same Y position

        for (int i = 0; i < 5 && i < values.size(); i++) {
            int x = startX + i * diceSpacing;
            if (values[i] > 0) {
                // Draw normal dice with value
                drawDice(hdc, x, diceY, diceSize, values[i], kept[i]);
            }
            else {
                // Draw placeholder dice (empty/unrolled)
                drawPlaceholderDice(hdc, x, diceY, diceSize);
            }
        }
    }

    // Method to draw placeholder dice
    void drawPlaceholderDice(HDC hdc, int x, int y, int size) {
        // Draw shadow first
        RECT shadowRect = { x + 4, y + 4, x + size + 4, y + size + 4 };
        HBRUSH shadowBrush = CreateSolidBrush(RGB(80, 80, 120));
        FillRect(hdc, &shadowRect, shadowBrush);
        DeleteObject(shadowBrush);

        // Main dice face - lighter gray for unrolled dice
        COLORREF diceColor = RGB(240, 240, 240);
        RECT diceRect = { x, y, x + size, y + size };
        HBRUSH diceBrush = CreateSolidBrush(diceColor);
        FillRect(hdc, &diceRect, diceBrush);
        DeleteObject(diceBrush);

        // 3D effect - highlight top and left edges
        HPEN highlightPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
        HPEN oldPen = (HPEN)SelectObject(hdc, highlightPen);
        MoveToEx(hdc, x, y + size - 1, NULL);
        LineTo(hdc, x, y);
        LineTo(hdc, x + size - 1, y);
        SelectObject(hdc, oldPen);
        DeleteObject(highlightPen);

        // 3D effect - shadow bottom and right edges
        HPEN shadowPen = CreatePen(PS_SOLID, 2, RGB(180, 180, 180));
        oldPen = (HPEN)SelectObject(hdc, shadowPen);
        MoveToEx(hdc, x + size - 1, y, NULL);
        LineTo(hdc, x + size - 1, y + size - 1);
        LineTo(hdc, x, y + size - 1);
        SelectObject(hdc, oldPen);
        DeleteObject(shadowPen);

        // Main border
        HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(120, 120, 120));
        oldPen = (HPEN)SelectObject(hdc, borderPen);
        Rectangle(hdc, x, y, x + size, y + size);
        SelectObject(hdc, oldPen);
        DeleteObject(borderPen);

        // Draw a question mark or "?" to indicate unrolled dice
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(150, 150, 150));

        // Create a font for the question mark
        HFONT hFont = CreateFont(size / 2, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
        HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

        // Center the question mark
        const char* qMark = "?";
        SIZE textSize;
        GetTextExtentPoint32A(hdc, qMark, 1, &textSize);
        int textX = x + (size - textSize.cx) / 2;
        int textY = y + (size - textSize.cy) / 2;

        TextOutA(hdc, textX, textY, qMark, 1);

        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
    }

    // Update animation state 
    void updateAnimation() {
        ULONGLONG currentTime = GetTickCount64();

        // Check if it's time to start a new rolling sequence
        if (!isRolling && currentTime >= rollStartTime) {
            isRolling = true;

            // Set new target values for this roll
            for (int i = 0; i < 5; i++) {
                finalDiceValues[i] = (rand() % 6) + 1;
            }
            needsRedraw = true;
        }

        // Handle rolling animation
        if (isRolling && currentTime - lastAnimationUpdate > 80) { // Faster animation
            // Rapidly change dice values during roll
            for (int i = 0; i < 5; i++) {
                titleDiceValues[i] = (rand() % 6) + 1;
            }

            animationFrame++;
            lastAnimationUpdate = currentTime;
            needsRedraw = true;

            // Stop rolling after 18 frames (about 1.5 seconds)
            if (animationFrame >= 18) {
                isRolling = false;
                animationFrame = 0;

                // Set dice to final values
                for (int i = 0; i < 5; i++) {
                    titleDiceValues[i] = finalDiceValues[i];
                }

                // Schedule next roll in 3.5 seconds
                rollStartTime = currentTime + 3500;
                needsRedraw = true;
            }
        }
    }

    // Check if redraw is needed
    bool needsRedrawUpdate() {
        if (needsRedraw) {
            needsRedraw = false;
            return true;
        }
        return false;
    }

    // Draw game screen header 
    void drawGameHeader(HDC hdc, int windowWidth, const std::string& currentPlayerName) {
        // Draw smaller title at the very top
        drawTitle(hdc, windowWidth, 10);

        // Current player info moved to top of scoreboard area (around x=1020)
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));

        HFONT oldFont = (HFONT)SelectObject(hdc, getBoldFont());

        std::string playerText = "Current Player: " + currentPlayerName;
        int textLen = static_cast<int>(playerText.length());

        SIZE textSize;
        GetTextExtentPoint32A(hdc, playerText.c_str(), textLen, &textSize);
        int x = 70; // Moved to scoreboard area
        int y = 70;   // Top of scoreboard area

        TextOutA(hdc, x, y, playerText.c_str(), textLen);

        std::string instructionText = "Click dice Above to keep/unkeep them";
        SetTextColor(hdc, RGB(200, 200, 255));
        HFONT normalFont = (HFONT)SelectObject(hdc, getGameFont());

        SIZE instrSize;
        GetTextExtentPoint32A(hdc, instructionText.c_str(), static_cast<int>(instructionText.length()), &instrSize);
        int centerX = (windowWidth - instrSize.cx) / 2;
        TextOutA(hdc, centerX, 240, instructionText.c_str(), static_cast<int>(instructionText.length())); // Same line as roll button

        SelectObject(hdc, oldFont);
    }

    // Draw text with specific font
    void drawText(HDC hdc, const std::string& text, int x, int y, bool bold = false) {
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));

        HFONT font = bold ? hBoldFont : hGameFont;
        HFONT oldFont = (HFONT)SelectObject(hdc, font);

        TextOutA(hdc, x, y, text.c_str(), static_cast<int>(text.length()));

        SelectObject(hdc, oldFont);
    }

    // Hit testing for dice clicks 
    int getDiceIndexAtPoint(int x, int y) const {
        const int diceSize = 75;
        const int diceSpacing = 105;
        const int windowWidth = 1400;
        const int totalDiceWidth = 5 * diceSpacing - (diceSpacing - diceSize);
        const int startX = (windowWidth - totalDiceWidth) / 2;
        const int diceY = 120;

        for (int i = 0; i < 5; i++) {
            int left = startX + i * diceSpacing;
            int top = diceY;
            int right = left + diceSize;
            int bottom = top + diceSize;

            if (x >= left && x <= right && y >= top && y <= bottom) {
                return i; // return die index [0..4]
            }
        }
        return -1; // no die hit
    }

    // Get fonts for external use
    HFONT getTitleFont() const { return hTitleFont; }
    HFONT getGameFont() const { return hGameFont; }
    HFONT getBoldFont() const { return hBoldFont; }
};