// TallyRushUI_Paint.cpp - Complete Implementation with Clean Menu
#include "TallyRushUI.h"
#include "PentacubeGraphics.h"
#include <cstring>

void TallyRushUI::paintMenuScene(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    // Draw title
    HFONT hTitleFont = CreateFont(72, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* titleText = "TALLYRUSH";
    int titleLen = static_cast<int>(strlen(titleText));

    SIZE textSize;
    GetTextExtentPoint32A(hdc, titleText, titleLen, &textSize);
    int titleX = (1400 - textSize.cx) / 2;
    int titleY = 120;

    // Glow effect
    SetTextColor(hdc, RGB(220, 150, 100));
    TextOutA(hdc, titleX - 2, titleY - 2, titleText, titleLen);
    TextOutA(hdc, titleX + 2, titleY + 2, titleText, titleLen);

    // Main title text
    SetTextColor(hdc, RGB(255, 200, 100));
    TextOutA(hdc, titleX, titleY, titleText, titleLen);

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Subtitle
    HFONT hSubtitleFont = CreateFont(32, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hSubtitleFont);

    const char* subtitleText = "Roll, Risk, Reward!";
    int subtitleLen = static_cast<int>(strlen(subtitleText));

    GetTextExtentPoint32A(hdc, subtitleText, subtitleLen, &textSize);
    int subtitleX = (1400 - textSize.cx) / 2;
    int subtitleY = titleY + 90;

    SetTextColor(hdc, RGB(255, 220, 180));
    TextOutA(hdc, subtitleX, subtitleY, subtitleText, subtitleLen);

    SelectObject(hdc, oldFont);
    DeleteObject(hSubtitleFont);

    // Clean simple description
    HFONT hDescFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hDescFont);

    const char* descText = "Fast-paced dice scoring action - Race to 10,000 points!";
    int descLen = static_cast<int>(strlen(descText));

    GetTextExtentPoint32A(hdc, descText, descLen, &textSize);
    int descX = (1400 - textSize.cx) / 2;
    int descY = 290;

    SetTextColor(hdc, RGB(200, 200, 255));
    TextOutA(hdc, descX, descY, descText, descLen);

    SelectObject(hdc, oldFont);
    DeleteObject(hDescFont);
}

void TallyRushUI::paintPlayerSetupScene(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    // Draw title
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "TALLYRUSH SETUP";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 100;

    // Glow effect
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, headerX - 2, headerY - 2, headerText, static_cast<int>(strlen(headerText)));
    TextOutA(hdc, headerX + 2, headerY + 2, headerText, static_cast<int>(strlen(headerText)));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, headerX, headerY, headerText, static_cast<int>(strlen(headerText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Instructions
    HFONT hInstructFont = CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hInstructFont);

    const char* instructText = "SELECT NUMBER OF PLAYERS";
    SIZE instructSize;
    GetTextExtentPoint32A(hdc, instructText, static_cast<int>(strlen(instructText)), &instructSize);
    int instructX = (1400 - instructSize.cx) / 2;
    int instructY = 220;

    SetTextColor(hdc, RGB(255, 255, 150));
    TextOutA(hdc, instructX, instructY, instructText, static_cast<int>(strlen(instructText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hInstructFont);
}

void TallyRushUI::paintHowToPlayScene(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    // Draw title
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "HOW TO PLAY TALLYRUSH";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 50;

    // Glow effect
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, headerX - 2, headerY - 2, headerText, static_cast<int>(strlen(headerText)));
    TextOutA(hdc, headerX + 2, headerY + 2, headerText, static_cast<int>(strlen(headerText)));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, headerX, headerY, headerText, static_cast<int>(strlen(headerText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Game rules content
    HFONT hRuleFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hRuleFont);

    SetTextColor(hdc, RGB(220, 220, 255));

    const char* rules[] = {
        "OBJECTIVE: Score 10,000 points to win!",
        "",
        "BASIC GAMEPLAY:",
        "• Roll 6 dice on your turn",
        "• Select scoring combinations to lock dice",
        "• Choose to bank points or risk them by rolling again",
        "• Must score 500+ points to get on the board first time",
        "",
        "SCORING COMBINATIONS:",
        "• Single 1 = 100 points",
        "• Single 5 = 50 points",
        "• Three 1s = 1,000 points",
        "• Three 2s = 200 points",
        "• Three 3s = 300 points",
        "• Three 4s = 400 points",
        "• Three 5s = 500 points",
        "• Three 6s = 600 points",
        "• Four of a kind = 2x three of a kind",
        "• Five of a kind = 4x three of a kind",
        "• Six of a kind = 10,000 points 'Fire Toss' (instant win!)",
        "• Straight (1-2-3-4-5-6) = 1,500 points",
        "• Three pairs = 1,500 points",
        "",
        "SPECIAL RULES:",
        "• 'Mucked It': No scoring dice = lose all turn points",
		"• Score all 6 dice to roll again with all dice",
        "• Final round starts when someone reaches 10,000",
        "• Everyone gets one more turn to try to beat the leader"
    };

    int startY = 110;
    int lineHeight = 20;

    for (int i = 0; i < sizeof(rules) / sizeof(rules[0]); i++) {
        int y = startY + i * lineHeight;

        if (strlen(rules[i]) == 0) continue; // Skip empty lines

        SIZE lineSize;
        GetTextExtentPoint32A(hdc, rules[i], static_cast<int>(strlen(rules[i])), &lineSize);
        int x = (1400 - lineSize.cx) / 2;

        if (strstr(rules[i], "OBJECTIVE:") || strstr(rules[i], "BASIC GAMEPLAY:") ||
            strstr(rules[i], "SCORING COMBINATIONS:") || strstr(rules[i], "SPECIAL RULES:")) {
            SetTextColor(hdc, RGB(255, 255, 150)); // Highlight headers
        }
        else {
            SetTextColor(hdc, RGB(220, 220, 255)); // Normal text
        }

        TextOutA(hdc, x, y, rules[i], static_cast<int>(strlen(rules[i])));
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hRuleFont);
}

void TallyRushUI::paintHighScoresScene(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    // Draw title
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "HIGH SCORES";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 150;

    // Glow effect
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, headerX - 2, headerY - 2, headerText, static_cast<int>(strlen(headerText)));
    TextOutA(hdc, headerX + 2, headerY + 2, headerText, static_cast<int>(strlen(headerText)));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, headerX, headerY, headerText, static_cast<int>(strlen(headerText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Placeholder text for now
    HFONT hPlaceholderFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hPlaceholderFont);

    const char* placeholderText = "High Scores Coming Soon!";
    SIZE placeholderSize;
    GetTextExtentPoint32A(hdc, placeholderText, static_cast<int>(strlen(placeholderText)), &placeholderSize);
    int placeholderX = (1400 - placeholderSize.cx) / 2;
    int placeholderY = 350;

    SetTextColor(hdc, RGB(200, 200, 255));
    TextOutA(hdc, placeholderX, placeholderY, placeholderText, static_cast<int>(strlen(placeholderText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hPlaceholderFont);
}

void TallyRushUI::paintGameScene(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    // Draw game title at top
    HFONT hTitleFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* gameTitle = "TALLYRUSH";
    SIZE titleSize;
    GetTextExtentPoint32A(hdc, gameTitle, static_cast<int>(strlen(gameTitle)), &titleSize);
    int titleX = (1400 - titleSize.cx) / 2;

    SetTextColor(hdc, RGB(255, 200, 100));
    TextOutA(hdc, titleX, 20, gameTitle, static_cast<int>(strlen(gameTitle)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Draw dice
    drawGameDice(hdc);

    // Display current game status
    displayGameStatus(hdc);

    // Display player scores
    displayPlayerScores(hdc);

    // Draw section headers
    HFONT hHeaderFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hHeaderFont);

    SetTextColor(hdc, RGB(255, 255, 150));
    TextOutA(hdc, 400, 470, "SCORING OPTIONS:", 16);

    SelectObject(hdc, oldFont);
    DeleteObject(hHeaderFont);
}

void TallyRushUI::drawGameDice(HDC hdc) {
    const TallyRushDice& dice = game.getDice();
    const std::vector<int>& values = dice.getValues();
    const std::vector<bool>& locked = dice.getLocked();

    const int diceSize = 70;
    const int diceSpacing = 90;
    const int startX = 150;
    const int diceY = 150;

    for (int i = 0; i < 6; i++) {
        int x = startX + i * diceSpacing;
        if (values[i] > 0) {
            drawDice(hdc, x, diceY, diceSize, values[i], locked[i]);
        }
        else {
            // Draw placeholder
            drawDice(hdc, x, diceY, diceSize, 0, false);
        }
    }
}

void TallyRushUI::drawDice(HDC hdc, int x, int y, int size, int value, bool locked) {
    // Draw shadow
    RECT shadowRect = { x + 3, y + 3, x + size + 3, y + size + 3 };
    HBRUSH shadowBrush = CreateSolidBrush(RGB(60, 60, 80));
    FillRect(hdc, &shadowRect, shadowBrush);
    DeleteObject(shadowBrush);

    // Main dice face - different colors for locked vs unlocked
    COLORREF diceColor;
    if (value == 0) {
        diceColor = RGB(200, 200, 200);  // Placeholder
    }
    else if (locked) {
        diceColor = RGB(255, 220, 150);  // Locked - warm yellow
    }
    else {
        diceColor = RGB(255, 255, 255);  // Unlocked - white
    }

    RECT diceRect = { x, y, x + size, y + size };
    HBRUSH diceBrush = CreateSolidBrush(diceColor);
    FillRect(hdc, &diceRect, diceBrush);
    DeleteObject(diceBrush);

    // 3D effect borders
    HPEN highlightPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, highlightPen);
    MoveToEx(hdc, x, y + size - 1, NULL);
    LineTo(hdc, x, y);
    LineTo(hdc, x + size - 1, y);
    SelectObject(hdc, oldPen);
    DeleteObject(highlightPen);

    HPEN shadowPen = CreatePen(PS_SOLID, 2, RGB(150, 150, 150));
    oldPen = (HPEN)SelectObject(hdc, shadowPen);
    MoveToEx(hdc, x + size - 1, y, NULL);
    LineTo(hdc, x + size - 1, y + size - 1);
    LineTo(hdc, x, y + size - 1);
    SelectObject(hdc, oldPen);
    DeleteObject(shadowPen);

    // Main border
    HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(100, 100, 100));
    oldPen = (HPEN)SelectObject(hdc, borderPen);
    Rectangle(hdc, x, y, x + size, y + size);
    SelectObject(hdc, oldPen);
    DeleteObject(borderPen);

    // Draw dots or placeholder
    if (value == 0) {
        // Draw "?" for placeholder
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(120, 120, 120));

        HFONT hFont = CreateFont(size / 2, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
        HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

        const char* qMark = "?";
        SIZE textSize;
        GetTextExtentPoint32A(hdc, qMark, 1, &textSize);
        int textX = x + (size - textSize.cx) / 2;
        int textY = y + (size - textSize.cy) / 2;

        TextOutA(hdc, textX, textY, qMark, 1);

        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
    }
    else {
        // Draw dice dots
        COLORREF dotColor = locked ? RGB(180, 50, 50) : RGB(0, 0, 0);
        HBRUSH dotBrush = CreateSolidBrush(dotColor);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, dotBrush);

        int dotSize = size / 10;
        int centerX = x + size / 2;
        int centerY = y + size / 2;
        int offset = size / 3;

        auto drawDot = [&](int dotX, int dotY) {
            Ellipse(hdc, dotX - dotSize, dotY - dotSize, dotX + dotSize, dotY + dotSize);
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
}

void TallyRushUI::displayGameStatus(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    HFONT hStatusFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hStatusFont);

    // Current player
    std::string playerText = "Current Player: " + game.getCurrentPlayer().getName();
    SetTextColor(hdc, RGB(255, 255, 150));
    TextOutA(hdc, 50, 100, playerText.c_str(), static_cast<int>(playerText.length()));

    // Turn score
    std::string turnText = "Turn Score: " + formatScore(game.getCurrentPlayer().getTurnScore());
    SetTextColor(hdc, RGB(150, 255, 150));
    TextOutA(hdc, 50, 130, turnText.c_str(), static_cast<int>(turnText.length()));

    // Game status
    if (waitingForPlayerChoice) {
        SetTextColor(hdc, RGB(255, 200, 100));
        TextOutA(hdc, 50, 300, "Choose a scoring combination or roll again!", 42);
    }
    else if (!game.hasScoringDice() && game.getDice().getUnlockedCount() > 0) {
        SetTextColor(hdc, RGB(255, 100, 100));
        TextOutA(hdc, 50, 300, "BUST! No scoring dice - turn over!", 34);
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hStatusFont);
}

void TallyRushUI::displayPlayerScores(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    HFONT hPlayerFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hPlayerFont);

    const std::vector<TallyRushPlayer>& players = game.getPlayers();

    SetTextColor(hdc, RGB(255, 255, 150));
    TextOutA(hdc, 900, 120, "PLAYER SCORES:", 14);

    for (size_t i = 0; i < players.size(); i++) {
        int y = 150 + static_cast<int>(i) * 60;

        // Highlight current player
        if (static_cast<int>(i) == game.getCurrentPlayerIndex()) {
            SetTextColor(hdc, RGB(255, 255, 100));
        }
        else {
            SetTextColor(hdc, RGB(200, 200, 255));
        }

        std::string nameText = players[i].getName() + ":";
        TextOutA(hdc, 900, y, nameText.c_str(), static_cast<int>(nameText.length()));

        std::string scoreText = formatScore(players[i].getTotalScore()) + " pts";
        if (players[i].getTurnScore() > 0) {
            scoreText += " (+" + formatScore(players[i].getTurnScore()) + ")";
        }
        TextOutA(hdc, 900, y + 20, scoreText.c_str(), static_cast<int>(scoreText.length()));
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hPlayerFont);
}