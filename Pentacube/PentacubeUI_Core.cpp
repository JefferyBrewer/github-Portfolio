// PentacubeUI_Core.cpp 
#include "PentacubeUI.h"
#include "TallyRushUI.h"
#include <cstring>

PentacubeUI::PentacubeUI() : hMainWindow(nullptr), uiState(UI_MENU),  // Start at MENU instead of LAUNCHER
pendingScore(0), pendingPlayerIndex(-1), animationTimer(0),
tallyRushUI(nullptr),  // Initialize TallyRush UI pointer
// Initialize all UI control handles to nullptr
hStartGameButton(nullptr),
hRulesButton(nullptr),
hHighScoresButton(nullptr),
hSettingsButton(nullptr),
hBackToLauncherButton(nullptr),
hClearScoresButton(nullptr),
hNameEntryLabel(nullptr),
hNameEntryEdit(nullptr),
hSaveScoreButton(nullptr),
hSkipScoreButton(nullptr),
hPlayerNameInstructions(nullptr),
hPlayerCountLabel(nullptr),
hSaveNamesButton(nullptr),
hRollButton(nullptr),
hNewGameButton(nullptr),
hBackToMenuButton(nullptr) {

    // Initialize arrays to nullptr
    for (int i = 0; i < 8; i++) {
        hPlayerCountButtons[i] = nullptr;
        hPlayerNameLabels[i] = nullptr;
        hPlayerNameEdits[i] = nullptr;
        hAIToggleButtons[i] = nullptr;
        hScoreboardLabels[i] = nullptr;
        hScoreboardScores[i] = nullptr;
    }

    for (int i = 0; i < 6; i++) {
        hUpperSectionButtons[i] = nullptr;
    }

    for (int i = 0; i < 7; i++) {
        hLowerSectionButtons[i] = nullptr;
    }

    for (int i = 0; i < 3; i++) {
        hBonusPentacubeBoxes[i] = nullptr;
    }
}

PentacubeUI::~PentacubeUI() {
    if (animationTimer) {
        KillTimer(hMainWindow, animationTimer);
        animationTimer = 0;
    }

    // Clean up TallyRush UI
    if (tallyRushUI) {
        delete tallyRushUI;
        tallyRushUI = nullptr;
    }
}

void PentacubeUI::initialize(HWND hwnd) {
    hMainWindow = hwnd;

    // CRITICAL: Hide ALL existing child windows first
    HWND hChild = GetWindow(hwnd, GW_CHILD);
    while (hChild) {
        ShowWindow(hChild, SW_HIDE);
        hChild = GetWindow(hChild, GW_HWNDNEXT);
    }

    createControls();
    gameState.setNumPlayers(2);
    animationTimer = SetTimer(hMainWindow, 1, 80, NULL);
    updateDisplay();
}

void PentacubeUI::createControls() {
    const int buttonWidth = 200;
    const int buttonHeight = 50;
    const int centerX = 700 - buttonWidth / 2;
    const int startY = 450;
    const int spacing = 70;

    // Menu buttons
    hStartGameButton = CreateWindow(
        L"BUTTON", L"START GAME",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_START_GAME), NULL, NULL
    );

    hRulesButton = CreateWindow(
        L"BUTTON", L"HOW TO PLAY",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_SHOW_RULES), NULL, NULL
    );

    hHighScoresButton = CreateWindow(
        L"BUTTON", L"HIGH SCORES",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 2, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_HIGH_SCORES), NULL, NULL
    );

    hSettingsButton = CreateWindow(
        L"BUTTON", L"SELECT PLAYERS",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 3, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_SETTINGS), NULL, NULL
    );

    // Add "Back to Launcher" button - positioned at bottom
    hBackToLauncherButton = CreateWindow(
        L"BUTTON", L"BACK TO LAUNCHER",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        50, 800, 200, 40,
        hMainWindow, HMENU_ID(IDC_BACK_TO_LAUNCHER), NULL, NULL
    );

    // High scores display controls
    hClearScoresButton = CreateWindow(
        L"BUTTON", L"Clear Scores",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        20, 20, 120, 30,
        hMainWindow, HMENU_ID(IDC_CLEAR_SCORES), NULL, NULL
    );

    // High score entry controls
    hNameEntryLabel = CreateWindow(
        L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        -1000, -1000, 1, 1,
        hMainWindow, NULL, NULL, NULL
    );

    hNameEntryEdit = CreateWindow(
        L"EDIT", L"",
        WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        centerX, startY + 100, buttonWidth, 30,
        hMainWindow, HMENU_ID(IDC_ENTER_NAME_EDIT), NULL, NULL
    );

    int buttonSpacing = 20;
    int saveButtonWidth = 120;
    int skipButtonWidth = 80;
    int totalButtonWidth = saveButtonWidth + buttonSpacing + skipButtonWidth;
    int buttonStartX = centerX + (buttonWidth - totalButtonWidth) / 2;

    hSaveScoreButton = CreateWindow(
        L"BUTTON", L"SAVE SCORE",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        buttonStartX, startY + 140, saveButtonWidth, 40,
        hMainWindow, HMENU_ID(IDC_SAVE_SCORE_BUTTON), NULL, NULL
    );

    hSkipScoreButton = CreateWindow(
        L"BUTTON", L"SKIP",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        buttonStartX + saveButtonWidth + buttonSpacing, startY + 140, skipButtonWidth, 40,
        hMainWindow, HMENU_ID(IDC_BACK_TO_MENU), NULL, NULL
    );

    // Player setup controls 
    hPlayerNameInstructions = CreateWindow(
        L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        -1000, -1000, 1, 1,
        hMainWindow, NULL, NULL, NULL
    );

    hPlayerCountLabel = CreateWindow(
        L"STATIC", L"",
        WS_CHILD | SS_CENTER,
        -1000, -1000, 1, 1,
        hMainWindow, NULL, NULL, NULL
    );

    for (int i = 0; i < 8; i++) {
        int row = i / 4;
        int col = i % 4;
        hPlayerCountButtons[i] = CreateWindow(
            L"BUTTON", L"1 Player",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            400 + col * 150, 240 + row * 50, 120, 40,
            hMainWindow, HMENU_ID(IDC_PLAYER_COUNT_BASE + i), NULL, NULL
        );
    }

    for (int i = 0; i < 8; i++) {
        int row = i / 2;
        int col = i % 2;
        int x = 150 + col * 450;
        int y = 400 + row * 50;

        hPlayerNameLabels[i] = CreateWindow(
            L"STATIC", L"",
            WS_CHILD | SS_RIGHT,
            -1000, -1000, 1, 1,
            hMainWindow, HMENU_ID(IDC_PLAYER_NAME_LABEL_BASE + i), NULL, NULL
        );

        hPlayerNameEdits[i] = CreateWindow(
            L"EDIT", L"",
            WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
            x, y, 180, 25,
            hMainWindow, HMENU_ID(IDC_PLAYER_NAME_EDIT_BASE + i), NULL, NULL
        );

        hAIToggleButtons[i] = CreateWindow(
            L"BUTTON", L"Human",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            x + 190, y, 80, 25,
            hMainWindow, HMENU_ID(IDC_AI_TOGGLE_BASE + i), NULL, NULL
        );

        SendMessage(hPlayerNameEdits[i], EM_LIMITTEXT, 20, 0);
    }

    hSaveNamesButton = CreateWindow(
        L"BUTTON", L"START GAME",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        600, 720, 200, 50,
        hMainWindow, HMENU_ID(IDC_START_GAME), NULL, NULL
    );

    // Game controls
    hRollButton = CreateWindow(
        L"BUTTON", L"Roll (3 left)",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        625, 270, 150, 40,
        hMainWindow, HMENU_ID(IDC_ROLL_BUTTON), NULL, NULL
    );

    // Scoring buttons
    for (int i = 0; i < 6; i++) {
        hUpperSectionButtons[i] = CreateWindow(
            L"BUTTON", L"Category",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            50, 270 + i * 32, 400, 28,
            hMainWindow, HMENU_ID(IDC_UPPER_SCORE_BUTTON_BASE + i), NULL, NULL
        );
    }

    for (int i = 0; i < 7; i++) {
        hLowerSectionButtons[i] = CreateWindow(
            L"BUTTON", L"Category",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            50, 270 + 6 * 32 + 30 + i * 32, 400, 28,
            hMainWindow, HMENU_ID(IDC_LOWER_SCORE_BUTTON_BASE + i), NULL, NULL
        );
    }

    for (int i = 0; i < 3; i++) {
        hBonusPentacubeBoxes[i] = CreateWindow(
            L"BUTTON", L"",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            460 + i * 35, 270 + 6 * 32 + 30 + 5 * 32, 30, 28,
            hMainWindow, HMENU_ID(IDC_BONUS_PENTACUBE_BOX1 + i), NULL, NULL
        );
    }

    // Scoreboard controls
    for (int i = 0; i < 8; i++) {
        hScoreboardLabels[i] = CreateWindow(
            L"STATIC", L"Player 1",
            WS_CHILD | SS_CENTER,
            900, 280 + i * 75, 180, 20,
            hMainWindow, NULL, NULL, NULL
        );

        hScoreboardScores[i] = CreateWindow(
            L"STATIC", L"Total: 0",
            WS_CHILD | SS_LEFT,
            900, 300 + i * 75, 180, 45,
            hMainWindow, NULL, NULL, NULL
        );
    }

    hNewGameButton = CreateWindow(
        L"BUTTON", L"New Game",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        1180, 50, 100, 40,
        hMainWindow, HMENU_ID(IDC_NEW_GAME), NULL, NULL
    );

    hBackToMenuButton = CreateWindow(
        L"BUTTON", L"Main Menu",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        1290, 50, 100, 40,
        hMainWindow, HMENU_ID(IDC_BACK_TO_MENU), NULL, NULL
    );
}

void PentacubeUI::handleTimer(UINT timerId) {
    if (timerId == animationTimer) {
        graphics.updateAnimation();
        if (graphics.needsRedrawUpdate() && uiState == UI_MENU) {
            InvalidateRect(hMainWindow, NULL, FALSE);
        }
    }
}

void PentacubeUI::handleMouseClick(int x, int y) {
    if (uiState == UI_PLAYING) {
        int diceIndex = graphics.getDiceIndexAtPoint(x, y);
        if (diceIndex >= 0) {
            gameState.toggleDiceKeep(diceIndex);
            updateDisplay();
            RECT diceRect = { 50, 150, 450, 220 };
            InvalidateRect(hMainWindow, &diceRect, FALSE);
        }
    }
}