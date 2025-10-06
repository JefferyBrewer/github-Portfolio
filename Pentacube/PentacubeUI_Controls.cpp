// PentacubeUI_Controls.cpp 
#include "PentacubeUI.h"
#include "TallyRushUI.h"  // Include here where actually needed
// All necessary includes are brought in through PentacubeUI.h

void PentacubeUI::showMenuControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hStartGameButton, cmdShow);
    ShowWindow(hRulesButton, cmdShow);
    ShowWindow(hHighScoresButton, cmdShow);
    ShowWindow(hSettingsButton, cmdShow);
    ShowWindow(hBackToLauncherButton, cmdShow);
}

void PentacubeUI::showHighScoreEntryControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hNameEntryLabel, cmdShow);
    ShowWindow(hNameEntryEdit, cmdShow);
    ShowWindow(hSaveScoreButton, cmdShow);
    ShowWindow(hSkipScoreButton, cmdShow);
    if (show) {
        SetFocus(hNameEntryEdit);
        SendMessage(hNameEntryEdit, EM_SETSEL, 0, -1);
    }
}

void PentacubeUI::showHighScoresDisplayControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hClearScoresButton, cmdShow);

    if (show) {
        // Reposition back to menu button for high scores screen (center bottom)
        SetWindowPos(hBackToMenuButton, NULL, 600, 750, 200, 50, SWP_NOZORDER);
        SetWindowTextA(hBackToMenuButton, "MAIN MENU");
    }
    ShowWindow(hBackToMenuButton, cmdShow);
}

void PentacubeUI::showHowToPlayControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hBackToMenuButton, cmdShow);
}

void PentacubeUI::showPlayerSetupControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;

    // Show player count selection
    ShowWindow(hPlayerCountLabel, cmdShow);
    for (int i = 0; i < 8; i++) {
        ShowWindow(hPlayerCountButtons[i], cmdShow);
    }

    // Show player name editing for current number of players
    ShowWindow(hPlayerNameInstructions, cmdShow);
    for (int i = 0; i < 8; i++) {
        bool shouldShow = show && (i < gameState.getNumPlayers());
        ShowWindow(hPlayerNameLabels[i], shouldShow ? SW_SHOW : SW_HIDE);
        ShowWindow(hPlayerNameEdits[i], shouldShow ? SW_SHOW : SW_HIDE);
        ShowWindow(hAIToggleButtons[i], shouldShow ? SW_SHOW : SW_HIDE);
        if (shouldShow && show) {
            std::string currentName = gameState.getPlayerName(i);
            SetWindowTextA(hPlayerNameEdits[i], currentName.c_str());
        }
    }

    // Show start game and back buttons
    ShowWindow(hSaveNamesButton, cmdShow);
    ShowWindow(hBackToMenuButton, cmdShow);

    if (show) {
        SetFocus(hPlayerNameEdits[0]);
        SendMessage(hPlayerNameEdits[0], EM_SETSEL, 0, -1);
    }
}

void PentacubeUI::showGameControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hRollButton, cmdShow);
    ShowWindow(hNewGameButton, cmdShow);

    if (show) {
        // Reposition back to menu button for game screens (top right)
        SetWindowPos(hBackToMenuButton, NULL, 1290, 50, 100, 40, SWP_NOZORDER);
        SetWindowTextA(hBackToMenuButton, "Main Menu");
    }
    ShowWindow(hBackToMenuButton, cmdShow);

    for (int i = 0; i < 6; i++) {
        ShowWindow(hUpperSectionButtons[i], cmdShow);
    }
    for (int i = 0; i < 7; i++) {
        ShowWindow(hLowerSectionButtons[i], cmdShow);
    }
    for (int i = 0; i < 3; i++) {
        ShowWindow(hBonusPentacubeBoxes[i], cmdShow);
    }
    for (int i = 0; i < 8; i++) {
        bool shouldShow = (i < gameState.getNumPlayers()) && show;
        ShowWindow(hScoreboardLabels[i], shouldShow ? SW_SHOW : SW_HIDE);
        ShowWindow(hScoreboardScores[i], shouldShow ? SW_SHOW : SW_HIDE);
    }
}

// NEW METHOD: Hide all PentaCube controls
void PentacubeUI::showAllControls(bool show) {
    showMenuControls(show);
    showPlayerSetupControls(show);
    showHighScoreEntryControls(show);
    showHighScoresDisplayControls(show);
    showHowToPlayControls(show);
    showGameControls(show);
}

void PentacubeUI::updateDisplay() {
    switch (uiState) {
    case UI_LAUNCHER:
        showGameControls(false);
        showHighScoreEntryControls(false);
        showPlayerSetupControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(false);
        showMenuControls(false);
        // Launcher controls are handled by the gameLauncher object itself
        gameLauncher.updateDisplay();
        SetWindowTextA(hMainWindow, "Dice Games - Select Your Adventure");
        break;
    case UI_MENU:
        showGameControls(false);
        showHighScoreEntryControls(false);
        showPlayerSetupControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(false);
        showMenuControls(true);
        SetWindowTextA(hMainWindow, "PentaCube");
        break;
    case UI_HIGH_SCORE_ENTRY:
        showGameControls(false);
        showMenuControls(false);
        showPlayerSetupControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(false);
        showHighScoreEntryControls(true);
        SetWindowTextA(hMainWindow, "New High Score!");
        break;
    case UI_PLAYER_SETUP:
        showGameControls(false);
        showMenuControls(false);
        showHighScoreEntryControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(false);
        showPlayerSetupControls(true);
        updatePlayerSetupDisplay();
        SetWindowTextA(hMainWindow, "Player Setup");
        break;
    case UI_HIGH_SCORES_DISPLAY:
        showGameControls(false);
        showMenuControls(false);
        showHighScoreEntryControls(false);
        showPlayerSetupControls(false);
        showHowToPlayControls(false);
        showHighScoresDisplayControls(true);
        SetWindowTextA(hMainWindow, "High Scores");
        break;
    case UI_HOW_TO_PLAY:
        showGameControls(false);
        showMenuControls(false);
        showHighScoreEntryControls(false);
        showPlayerSetupControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(true);
        SetWindowTextA(hMainWindow, "How to Play");
        break;
    case UI_TALLYRUSH_ACTIVE:
        // Hide all PentaCube controls when TallyRush is active
        showAllControls(false);
        if (tallyRushUI) {
            tallyRushUI->updateDisplay();
        }
        SetWindowTextA(hMainWindow, "TallyRush");
        break;
    case UI_PLAYING:
        showMenuControls(false);
        showPlayerSetupControls(false);
        showHighScoreEntryControls(false);
        showHighScoresDisplayControls(false);
        showHowToPlayControls(false);
        showGameControls(true);
        updateGameDisplay();
        break;
    }
    InvalidateRect(hMainWindow, NULL, TRUE);
}