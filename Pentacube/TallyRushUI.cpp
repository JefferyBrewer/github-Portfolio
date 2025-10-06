// TallyRushUI.cpp - Updated with clean menu system
#include "TallyRushUI.h"
#include "PentacubeGraphics.h"
#include <cstring>

TallyRushUI::TallyRushUI() :
    hMainWindow(nullptr),
    uiState(TR_UI_MENU),
    graphics(nullptr),
    animationTimer(0),
    hStartGameButton(nullptr),
    hHowToPlayButton(nullptr),
    hHighScoresButton(nullptr),
    hSelectPlayersButton(nullptr),
    hBackToLauncherButton(nullptr),
    hStartButton(nullptr),
    hBackToMenuButton(nullptr),
    hRollDiceButton(nullptr),
    hBankScoreButton(nullptr),
    hNewGameButton(nullptr),
    hBackButton(nullptr),
    waitingForPlayerChoice(false),
    showGameOverDialog(false) {

    for (int i = 0; i < 8; i++) {
        hPlayerCountButtons[i] = nullptr;
    }
}

TallyRushUI::~TallyRushUI() {
    if (animationTimer) {
        KillTimer(hMainWindow, animationTimer);
        animationTimer = 0;
    }
    destroyScoringButtons();
}

void TallyRushUI::initialize(HWND hwnd, PentacubeGraphics* sharedGraphics) {
    hMainWindow = hwnd;
    graphics = sharedGraphics;

    // CRITICAL: Hide ALL existing child windows first to ensure clean slate
    HWND hChild = GetWindow(hwnd, GW_CHILD);
    while (hChild) {
        ShowWindow(hChild, SW_HIDE);
        hChild = GetWindow(hChild, GW_HWNDNEXT);
    }

    createControls();
    animationTimer = SetTimer(hMainWindow, 3, 100, NULL);
    updateDisplay();
}

void TallyRushUI::createControls() {
    const int buttonWidth = 200;
    const int buttonHeight = 50;
    const int centerX = 700 - buttonWidth / 2;
    const int startY = 450;
    const int spacing = 70;

    // Menu controls - Match PentaCube style exactly
    hStartGameButton = CreateWindow(
        L"BUTTON", L"START GAME",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_TR_START_GAME), NULL, NULL
    );

    hHowToPlayButton = CreateWindow(
        L"BUTTON", L"HOW TO PLAY",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_TR_SHOW_RULES), NULL, NULL
    );

    hHighScoresButton = CreateWindow(
        L"BUTTON", L"HIGH SCORES",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 2, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_TR_HIGH_SCORES), NULL, NULL
    );

    hSelectPlayersButton = CreateWindow(
        L"BUTTON", L"SELECT PLAYERS",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 3, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_TR_SETTINGS), NULL, NULL
    );

    hBackToLauncherButton = CreateWindow(
        L"BUTTON", L"BACK TO LAUNCHER",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        50, 800, 200, 40,
        hMainWindow, HMENU_ID(IDC_TR_BACK_TO_LAUNCHER), NULL, NULL
    );

    // Player setup controls
    for (int i = 0; i < 8; i++) {
        int row = i / 4;
        int col = i % 4;
        hPlayerCountButtons[i] = CreateWindow(
            L"BUTTON", L"2 Players",
            WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
            300 + col * 200, 300 + row * 60, 180, 50,
            hMainWindow, HMENU_ID(IDC_TR_PLAYER_COUNT_BASE + i), NULL, NULL
        );
    }

    hStartButton = CreateWindow(
        L"BUTTON", L"START GAME",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, 500, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_TR_START_GAME), NULL, NULL
    );

    hBackToMenuButton = CreateWindow(
        L"BUTTON", L"BACK",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        50, 800, 120, 40,
        hMainWindow, HMENU_ID(IDC_TR_BACK_TO_MENU), NULL, NULL
    );

    // Game controls
    hRollDiceButton = CreateWindow(
        L"BUTTON", L"ROLL DICE",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        50, 700, 150, 50,
        hMainWindow, HMENU_ID(IDC_TR_ROLL_DICE), NULL, NULL
    );

    hBankScoreButton = CreateWindow(
        L"BUTTON", L"BANK SCORE",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        220, 700, 150, 50,
        hMainWindow, HMENU_ID(IDC_TR_BANK_SCORE), NULL, NULL
    );

    hNewGameButton = CreateWindow(
        L"BUTTON", L"New Game",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        1150, 50, 120, 40,
        hMainWindow, HMENU_ID(IDC_TR_NEW_GAME), NULL, NULL
    );

    hBackButton = CreateWindow(
        L"BUTTON", L"Launcher",
        WS_TABSTOP | WS_CHILD | BS_DEFPUSHBUTTON,
        1280, 50, 100, 40,
        hMainWindow, HMENU_ID(IDC_TR_BACK_TO_LAUNCHER), NULL, NULL
    );

    // Initially disable high scores and player setup
    EnableWindow(hHighScoresButton, FALSE);
    EnableWindow(hSelectPlayersButton, FALSE);
}

void TallyRushUI::updateDisplay() {
    switch (uiState) {
    case TR_UI_MENU:
        showMenuControls(true);
        showPlayerSetupControls(false);
        showGameControls(false);
        ShowWindow(hBackToMenuButton, SW_HIDE);
        SetWindowTextA(hMainWindow, "TallyRush - Main Menu");
        break;
    case TR_UI_HOW_TO_PLAY:
        showMenuControls(false);
        showPlayerSetupControls(false);
        showGameControls(false);
        ShowWindow(hBackToMenuButton, SW_SHOW);
        SetWindowTextA(hMainWindow, "TallyRush - How to Play");
        break;
    case TR_UI_HIGH_SCORES:
        showMenuControls(false);
        showPlayerSetupControls(false);
        showGameControls(false);
        ShowWindow(hBackToMenuButton, SW_SHOW);
        SetWindowTextA(hMainWindow, "TallyRush - High Scores");
        break;
    case TR_UI_PLAYER_SETUP:
        showMenuControls(false);
        showPlayerSetupControls(true);
        showGameControls(false);
        SetWindowTextA(hMainWindow, "TallyRush - Player Setup");
        break;
    case TR_UI_PLAYING:
        showMenuControls(false);
        showPlayerSetupControls(false);
        showGameControls(true);
        updateGameDisplay();
        SetWindowTextA(hMainWindow, "TallyRush - Playing");
        break;
    case TR_UI_GAME_OVER:
        updateGameDisplay();
        SetWindowTextA(hMainWindow, "TallyRush - Game Over");
        break;
    }
    InvalidateRect(hMainWindow, NULL, TRUE);
}

void TallyRushUI::showMenuControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hStartGameButton, cmdShow);
    ShowWindow(hHowToPlayButton, cmdShow);
    ShowWindow(hHighScoresButton, cmdShow);
    ShowWindow(hSelectPlayersButton, cmdShow);
    ShowWindow(hBackToLauncherButton, cmdShow);
}

void TallyRushUI::showPlayerSetupControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;

    for (int i = 0; i < 8; i++) {
        std::string text = std::to_string(i + 2) + " Players";
        SetWindowTextA(hPlayerCountButtons[i], text.c_str());
        ShowWindow(hPlayerCountButtons[i], cmdShow);
    }

    ShowWindow(hStartButton, cmdShow);
    ShowWindow(hBackToMenuButton, cmdShow);
}

void TallyRushUI::showGameControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hRollDiceButton, cmdShow);
    ShowWindow(hBankScoreButton, cmdShow);
    ShowWindow(hNewGameButton, cmdShow);
    ShowWindow(hBackButton, cmdShow);
    ShowWindow(hBackToMenuButton, SW_HIDE); // Don't show back to menu in game

    if (show) {
        updateButtonStates();
        createScoringButtons();
    }
    else {
        destroyScoringButtons();
    }
}

// Hide all TallyRush controls
void TallyRushUI::showAllControls(bool show) {
    showMenuControls(show);
    showPlayerSetupControls(show);
    showGameControls(show);
    // Also hide back to menu button when hiding all
    ShowWindow(hBackToMenuButton, show ? SW_SHOW : SW_HIDE);
}

void TallyRushUI::createScoringButtons() {
    destroyScoringButtons();

    currentScoringOptions = game.getAvailableScoring();

    const int buttonWidth = 300;
    const int buttonHeight = 35;
    const int startX = 400;
    const int startY = 500;

    for (size_t i = 0; i < currentScoringOptions.size(); i++) {
        int y = startY + static_cast<int>(i) * (buttonHeight + 5);

        std::string buttonText = currentScoringOptions[i].description +
            " (" + std::to_string(currentScoringOptions[i].points) + " pts)";

        HWND hButton = CreateWindowA(
            "BUTTON", buttonText.c_str(),
            WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            startX, y, buttonWidth, buttonHeight,
            hMainWindow, HMENU_ID(IDC_TR_SCORING_BUTTON_BASE + i), NULL, NULL
        );

        hScoringButtons.push_back(hButton);
    }
}

void TallyRushUI::destroyScoringButtons() {
    for (HWND button : hScoringButtons) {
        if (button) {
            DestroyWindow(button);
        }
    }
    hScoringButtons.clear();
    currentScoringOptions.clear();
}

void TallyRushUI::updateButtonStates() {
    if (uiState != TR_UI_PLAYING) return;

    bool canRoll = game.canRoll() && !waitingForPlayerChoice;
    bool canBank = game.getCurrentPlayer().getTurnScore() > 0 && !waitingForPlayerChoice;

    EnableWindow(hRollDiceButton, canRoll);
    EnableWindow(hBankScoreButton, canBank);

    if (game.getDice().getUnlockedCount() == 6) {
        SetWindowTextA(hRollDiceButton, "ROLL DICE");
    }
    else {
        std::string text = "ROLL " + std::to_string(game.getDice().getUnlockedCount()) + " DICE";
        SetWindowTextA(hRollDiceButton, text.c_str());
    }
}

void TallyRushUI::updateGameDisplay() {
    updateButtonStates();
    createScoringButtons();

    if (!game.hasScoringDice() && game.getDice().getUnlockedCount() > 0 &&
        !game.getDice().hasBlankDice()) {
        waitingForPlayerChoice = false;
        game.bustTurn();
        updateDisplay();
        return;
    }

    if (game.isGameOver() && !showGameOverDialog) {
        showGameOverDialog = true;
        showGameOver();
    }

    if (!currentScoringOptions.empty() && !game.getDice().hasBlankDice()) {
        waitingForPlayerChoice = true;
    }
}

void TallyRushUI::handleCommand(int commandId, WPARAM wParam) {
    if (commandId >= IDC_TR_SCORING_BUTTON_BASE &&
        commandId < IDC_TR_SCORING_BUTTON_BASE + 100) {
        int index = commandId - IDC_TR_SCORING_BUTTON_BASE;
        onScoringSelection(index);
        return;
    }

    if (commandId >= IDC_TR_PLAYER_COUNT_BASE &&
        commandId < IDC_TR_PLAYER_COUNT_BASE + 8) {
        int numPlayers = (commandId - IDC_TR_PLAYER_COUNT_BASE) + 2;
        onPlayerCountChange(numPlayers);
        return;
    }

    switch (commandId) {
    case IDC_TR_START_GAME:
        if (uiState == TR_UI_MENU) {
            startNewGame(); // Go directly to game for now since player setup is disabled
        }
        else if (uiState == TR_UI_PLAYER_SETUP) {
            startNewGame();
        }
        break;
    case IDC_TR_SHOW_RULES:
        showHowToPlay();
        break;
    case IDC_TR_HIGH_SCORES:
        showHighScores();
        break;
    case IDC_TR_SETTINGS:
        showPlayerSetup();
        break;
    case IDC_TR_BACK_TO_LAUNCHER:
        returnToLauncher();
        break;
    case IDC_TR_BACK_TO_MENU:
        showMenu();
        break;
    case IDC_TR_ROLL_DICE:
        onRollDice();
        break;
    case IDC_TR_BANK_SCORE:
        onBankScore();
        break;
    case IDC_TR_NEW_GAME:
        game.resetGame();
        startNewGame();
        break;
    }
}

void TallyRushUI::onRollDice() {
    if (!game.canRoll() || waitingForPlayerChoice) return;

    game.rollDice();
    waitingForPlayerChoice = false;
    updateDisplay();
}

void TallyRushUI::onBankScore() {
    if (game.getCurrentPlayer().getTurnScore() <= 0 || waitingForPlayerChoice) return;

    game.bankScore();
    waitingForPlayerChoice = false;
    updateDisplay();
}

void TallyRushUI::onScoringSelection(int combinationIndex) {
    if (combinationIndex < 0 || combinationIndex >= static_cast<int>(currentScoringOptions.size())) {
        return;
    }

    game.selectScoringCombination(currentScoringOptions[combinationIndex]);
    waitingForPlayerChoice = false;
    updateDisplay();
}

void TallyRushUI::onPlayerCountChange(int numPlayers) {
    game.setPlayers(numPlayers);

    for (int i = 0; i < 8; i++) {
        std::string text = std::to_string(i + 2) + " Players";
        if (i + 2 == numPlayers) {
            text = ">> " + text + " <<";
        }
        SetWindowTextA(hPlayerCountButtons[i], text.c_str());
    }
}

void TallyRushUI::showMenu() {
    uiState = TR_UI_MENU;
    showGameOverDialog = false;
    updateDisplay();
}

void TallyRushUI::showHowToPlay() {
    uiState = TR_UI_HOW_TO_PLAY;
    updateDisplay();
}

void TallyRushUI::showHighScores() {
    uiState = TR_UI_HIGH_SCORES;
    updateDisplay();
}

void TallyRushUI::showPlayerSetup() {
    uiState = TR_UI_PLAYER_SETUP;
    updateDisplay();
}

void TallyRushUI::startNewGame() {
    uiState = TR_UI_PLAYING;
    waitingForPlayerChoice = false;
    showGameOverDialog = false;
    game.startTurn();
    updateDisplay();
}

void TallyRushUI::showGameOver() {
    std::vector<int> winners = game.getWinners();
    std::ostringstream message;
    message << "Game Over!\n\nFinal Scores:\n";

    std::vector<std::pair<int, int>> playerScores;
    for (size_t i = 0; i < game.getPlayers().size(); i++) {
        playerScores.push_back(std::make_pair(game.getPlayers()[i].getTotalScore(), static_cast<int>(i)));
    }
    std::sort(playerScores.rbegin(), playerScores.rend());

    for (const auto& pair : playerScores) {
        message << game.getPlayers()[pair.second].getName() << ": " << formatScore(pair.first) << "\n";
    }

    message << "\n";
    if (winners.size() == 1) {
        message << game.getPlayers()[winners[0]].getName() << " wins!";
    }
    else {
        message << "It's a tie!";
    }

    MessageBoxA(hMainWindow, message.str().c_str(), "TallyRush - Game Over", MB_OK | MB_ICONINFORMATION);
}

void TallyRushUI::returnToLauncher() {
    PostMessage(hMainWindow, WM_COMMAND, IDC_TR_BACK_TO_LAUNCHER, 0);
}

void TallyRushUI::handleTimer(UINT timerId) {
    if (timerId == animationTimer) {
        if (uiState == TR_UI_PLAYING) {
            // Handle any animations or periodic updates
        }
    }
}

void TallyRushUI::handlePaint(HDC hdc) {
    switch (uiState) {
    case TR_UI_MENU:
        paintMenuScene(hdc);
        break;
    case TR_UI_HOW_TO_PLAY:
        paintHowToPlayScene(hdc);
        break;
    case TR_UI_HIGH_SCORES:
        paintHighScoresScene(hdc);
        break;
    case TR_UI_PLAYER_SETUP:
        paintPlayerSetupScene(hdc);
        break;
    case TR_UI_PLAYING:
    case TR_UI_GAME_OVER:
        paintGameScene(hdc);
        break;
    }
}

void TallyRushUI::handleMouseClick(int x, int y) {
    if (uiState == TR_UI_PLAYING) {
        // Handle dice clicking if needed
    }
}

std::string TallyRushUI::formatScore(int score) const {
    std::ostringstream oss;
    oss << score;
    return oss.str();
}