// PentacubeUI_Paint.cpp 
#include "PentacubeUI.h"
#include "TallyRushUI.h"
#include <cstring>
// All other necessary includes are brought in through PentacubeUI.h

void PentacubeUI::handlePaint(HDC hdc) {
    // Background is drawn in Main.cpp, no need to draw it here

    switch (uiState) {
    case UI_LAUNCHER:
        gameLauncher.handlePaint(hdc);
        break;
    case UI_MENU:
        paintMenuScene(hdc);
        break;
    case UI_HIGH_SCORE_ENTRY:
        paintHighScoreEntryScene(hdc);
        break;
    case UI_HIGH_SCORES_DISPLAY:
        paintHighScoresDisplayScene(hdc);
        break;
    case UI_HOW_TO_PLAY:
        paintHowToPlayScene(hdc);
        break;
    case UI_PLAYER_SETUP:
        paintPlayerSetupScene(hdc);
        break;
    case UI_TALLYRUSH_ACTIVE:
        if (tallyRushUI) {
            tallyRushUI->handlePaint(hdc);
        }
        break;
    case UI_PLAYING:
        paintGameScene(hdc);
        break;
    }
}

void PentacubeUI::paintMenuScene(HDC hdc) {
    graphics.drawTitle(hdc, 1400, 120);
    graphics.drawTitleDice(hdc, 1400);
}

void PentacubeUI::paintHighScoreEntryScene(HDC hdc) {
    graphics.drawTitle(hdc, 1400, 50);  // Move title up to make more room

    SetBkMode(hdc, TRANSPARENT);

    // Draw score higher up to avoid overlap
    std::ostringstream scoreInfo;
    scoreInfo << "Score: " << pendingScore << " points";
    std::string scoreText = scoreInfo.str();

    HFONT hBigFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hBigFont);

    // Position score text higher and with glow effect like other screens
    SIZE textSize;
    GetTextExtentPoint32A(hdc, scoreText.c_str(), static_cast<int>(scoreText.length()), &textSize);
    int scoreX = (1400 - textSize.cx) / 2;
    int scoreY = 200;  // Much higher than before

    // Add glow effect to score
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, scoreX - 2, scoreY - 2, scoreText.c_str(), static_cast<int>(scoreText.length()));
    TextOutA(hdc, scoreX + 2, scoreY + 2, scoreText.c_str(), static_cast<int>(scoreText.length()));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, scoreX, scoreY, scoreText.c_str(), static_cast<int>(scoreText.length()));

    SelectObject(hdc, oldFont);
    DeleteObject(hBigFont);

    // Add congratulations message and instructions in the same style as other screens
    HFONT hHeaderFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hHeaderFont);

    const char* congratsText = "CONGRATULATIONS!";
    SIZE congratsSize;
    GetTextExtentPoint32A(hdc, congratsText, static_cast<int>(strlen(congratsText)), &congratsSize);
    int congratsX = (1400 - congratsSize.cx) / 2;
    int congratsY = 280;

    // Glow effect for congratulations
    SetTextColor(hdc, RGB(255, 215, 100));  // Gold glow
    TextOutA(hdc, congratsX - 1, congratsY - 1, congratsText, static_cast<int>(strlen(congratsText)));
    TextOutA(hdc, congratsX + 1, congratsY + 1, congratsText, static_cast<int>(strlen(congratsText)));

    SetTextColor(hdc, RGB(255, 255, 150));  // Bright yellow
    TextOutA(hdc, congratsX, congratsY, congratsText, static_cast<int>(strlen(congratsText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hHeaderFont);

    // Add instructions text
    HFONT hInstructFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hInstructFont);

    const char* instructText1 = "You made the high score list!";
    const char* instructText2 = "Enter your name below:";

    SIZE instruct1Size, instruct2Size;
    GetTextExtentPoint32A(hdc, instructText1, static_cast<int>(strlen(instructText1)), &instruct1Size);
    GetTextExtentPoint32A(hdc, instructText2, static_cast<int>(strlen(instructText2)), &instruct2Size);

    int instruct1X = (1400 - instruct1Size.cx) / 2;
    int instruct2X = (1400 - instruct2Size.cx) / 2;
    int instruct1Y = 330;
    int instruct2Y = 360;

    SetTextColor(hdc, RGB(200, 255, 200));  // Light green
    TextOutA(hdc, instruct1X, instruct1Y, instructText1, static_cast<int>(strlen(instructText1)));
    TextOutA(hdc, instruct2X, instruct2Y, instructText2, static_cast<int>(strlen(instructText2)));

    SelectObject(hdc, oldFont);
    DeleteObject(hInstructFont);
}

void PentacubeUI::paintHighScoresDisplayScene(HDC hdc) {
    graphics.drawTitle(hdc, 1400, 50);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    // Create title-sized font for "HIGH SCORES" header
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "HIGH SCORES";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 150;

    // Draw header with glow effect
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, headerX - 2, headerY - 2, headerText, static_cast<int>(strlen(headerText)));
    TextOutA(hdc, headerX + 2, headerY + 2, headerText, static_cast<int>(strlen(headerText)));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, headerX, headerY, headerText, static_cast<int>(strlen(headerText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Display the high scores
    HFONT hListFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Courier New");
    oldFont = (HFONT)SelectObject(hdc, hListFont);

    std::string highScoresText = highScoreManager.getHighScoresDisplay();

    int startY = 220;
    int lineHeight = 25;
    int currentY = startY;

    std::istringstream stream(highScoresText);
    std::string line;

    while (std::getline(stream, line)) {
        SIZE lineSize;
        GetTextExtentPoint32A(hdc, line.c_str(), static_cast<int>(line.length()), &lineSize);
        int lineX = (1400 - lineSize.cx) / 2;

        SetTextColor(hdc, RGB(200, 255, 200));
        TextOutA(hdc, lineX, currentY, line.c_str(), static_cast<int>(line.length()));
        currentY += lineHeight;
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hListFont);
}

void PentacubeUI::paintHowToPlayScene(HDC hdc) {
    graphics.drawTitle(hdc, 1400, 50);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    // Create title-sized font for "HOW TO PLAY" header
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "HOW TO PLAY";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 150;

    // Draw header with glow effect
    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, headerX - 2, headerY - 2, headerText, static_cast<int>(strlen(headerText)));
    TextOutA(hdc, headerX + 2, headerY + 2, headerText, static_cast<int>(strlen(headerText)));

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, headerX, headerY, headerText, static_cast<int>(strlen(headerText)));

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    // Game rules content
    HFONT hRuleFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hRuleFont);

    SetTextColor(hdc, RGB(220, 220, 255));

    const char* rules[] = {
        "PentaCube is like Yahtzee but with 5 dice instead of 5.",
        "",
        "GOAL: Score the highest total by filling in all 13 categories.",
        "",
        "HOW TO PLAY:",
        "• Roll 5 dice up to 3 times per turn",
        "• Click dice to keep them between rolls",
        "• Choose a scoring category after rolling",
        "• Each category can only be used once",
        "",
        "UPPER SECTION (Ones through Sixes):",
        "• Score the sum of matching dice",
        "• Get 35 bonus points for scoring 63+ total",
        "",
        "LOWER SECTION:",
        "• 3 of a Kind: Sum of all dice (if 3+ match)",
        "• 4 of a Kind: Sum of all dice (if 4+ match)",
        "• Full House: 25 points (3 of one + 2 of another)",
        "• Small Straight: 30 points (4 consecutive numbers)",
        "• Large Straight: 40 points (5 consecutive numbers)",
        "• PentaCube: 50 points (all 5 dice the same)",
        "• Chance: Sum of all dice (any combination)",
        "",
        "BONUS PentaCubes: Extra 100 points each!"
    };

    int startY = 220;
    int lineHeight = 22;

    for (int i = 0; i < sizeof(rules) / sizeof(rules[0]); i++) {
        int y = startY + i * lineHeight;
        SIZE lineSize;
        GetTextExtentPoint32A(hdc, rules[i], static_cast<int>(strlen(rules[i])), &lineSize);
        int x = (1400 - lineSize.cx) / 2;

        if (strlen(rules[i]) == 0) continue; // Skip empty lines

        if (strstr(rules[i], "GOAL:") || strstr(rules[i], "HOW TO PLAY:") ||
            strstr(rules[i], "UPPER SECTION") || strstr(rules[i], "LOWER SECTION")) {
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

void PentacubeUI::paintPlayerSetupScene(HDC hdc) {
    graphics.drawTitle(hdc, 1400, 50);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    // Create title-sized font for "PLAYER SETUP" header
    HFONT hTitleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* headerText = "PLAYER SETUP";
    SIZE headerSize;
    GetTextExtentPoint32A(hdc, headerText, static_cast<int>(strlen(headerText)), &headerSize);
    int headerX = (1400 - headerSize.cx) / 2;
    int headerY = 150;

    // Draw header with glow effect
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

void PentacubeUI::paintGameScene(HDC hdc) {
    // Draw the header with current player info at the top
    graphics.drawGameHeader(hdc, 1400, gameState.getPlayerDisplayName(gameState.getCurrentPlayer()));

    // Draw the dice in their new lower position
    const PentacubeDice& dice = gameState.getDice();
    graphics.drawGameDice(hdc, dice.getValues(), dice.getKept());

    // Update text positions to account for new layout
    graphics.drawText(hdc, "UPPER SECTION", 50, 250, true);
    graphics.drawText(hdc, "LOWER SECTION", 50, 260 + 6 * 32 + 20, true);
    graphics.drawText(hdc, "BONUS PENTACUBE", 460, 270 + 6 * 32 + 30 + 5 * 32 - 25, true);
    graphics.drawText(hdc, "SCOREBOARD", 975, 255, true);

    const PentacubeScorecard& currentScorecard = gameState.getScorecard(gameState.getCurrentPlayer());
    int yPos = 250 + 6 * 32 + 30 + 7 * 32 + 50;

    graphics.drawText(hdc, "Upper Total: " + std::to_string(currentScorecard.getUpperTotal()), 50, yPos);
    graphics.drawText(hdc, "Bonus (63+=35): " + std::to_string(currentScorecard.getUpperBonus()), 50, yPos + 25);
    graphics.drawText(hdc, "Lower Total: " + std::to_string(currentScorecard.getLowerTotal()), 50, yPos + 50);
    graphics.drawText(hdc, "Bonus Pentacube: " + std::to_string(currentScorecard.getBonusPentacubeTotal()), 50, yPos + 75);
    graphics.drawText(hdc, "GRAND TOTAL: " + std::to_string(currentScorecard.getGrandTotal()), 50, yPos + 105, true);

    // Draw scoreboard separator line
    HPEN whitePen = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, whitePen);
    MoveToEx(hdc, 875, 275, NULL);
    LineTo(hdc, 1175, 275);
    SelectObject(hdc, oldPen);
    DeleteObject(whitePen);
}