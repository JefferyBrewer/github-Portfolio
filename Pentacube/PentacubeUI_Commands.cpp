// PentacubeUI_Commands.cpp 
#include "PentacubeUI.h"

void PentacubeUI::handleCommand(int commandId, WPARAM wParam) {
    if (uiState == UI_MENU) {
        handleMenuCommand(commandId);
    }
    else if (uiState == UI_HIGH_SCORE_ENTRY) {
        handleHighScoreCommand(commandId);
    }
    else if (uiState == UI_PLAYER_SETUP) {
        handlePlayerSetupCommand(commandId);
    }
    else if (uiState == UI_HIGH_SCORES_DISPLAY) {
        handleHighScoresDisplayCommand(commandId);
    }
    else if (uiState == UI_HOW_TO_PLAY) {
        handleHowToPlayCommand(commandId);
    }
    else {
        handleGameCommand(commandId);
    }
}

void PentacubeUI::handleMenuCommand(int commandId) {
    if (commandId == IDC_START_GAME) {
        gameState.reset();
        uiState = UI_PLAYING;
        updateDisplay();
    }
    else if (commandId == IDC_HIGH_SCORES) {
        uiState = UI_HIGH_SCORES_DISPLAY;
        updateDisplay();
    }
    else if (commandId == IDC_SHOW_RULES) {
        uiState = UI_HOW_TO_PLAY;
        updateDisplay();
    }
    else if (commandId == IDC_SETTINGS) {
        uiState = UI_PLAYER_SETUP;
        updateDisplay();
    }
    else if (commandId == IDC_BACK_TO_LAUNCHER) {
        // Return to the main launcher
        PostMessage(hMainWindow, WM_COMMAND, IDC_BACK_TO_LAUNCHER, 0);
    }
}

void PentacubeUI::handleHighScoreCommand(int commandId) {
    if (commandId == IDC_SAVE_SCORE_BUTTON) {
        saveHighScore();
    }
    else if (commandId == IDC_BACK_TO_MENU) {
        pendingScore = 0;
        pendingPlayerIndex = -1;
        uiState = UI_MENU;
        updateDisplay();
    }
}

void PentacubeUI::handleHighScoresDisplayCommand(int commandId) {
    if (commandId == IDC_CLEAR_SCORES) {
        clearHighScores();
    }
    else if (commandId == IDC_BACK_TO_MENU) {
        uiState = UI_MENU;
        updateDisplay();
    }
}

void PentacubeUI::handleHowToPlayCommand(int commandId) {
    if (commandId == IDC_BACK_TO_MENU) {
        uiState = UI_MENU;
        updateDisplay();
    }
}

void PentacubeUI::handlePlayerSetupCommand(int commandId) {
    if (commandId >= IDC_PLAYER_COUNT_BASE && commandId < IDC_PLAYER_COUNT_BASE + 8) {
        gameState.setNumPlayers(commandId - IDC_PLAYER_COUNT_BASE + 1);
        updateDisplay();
    }
    else if (commandId == IDC_START_GAME) {
        savePlayerNames();
        gameState.reset();
        uiState = UI_PLAYING;
        updateDisplay();
    }
    else if (commandId == IDC_BACK_TO_MENU) {
        uiState = UI_MENU;
        updateDisplay();
    }
    else if (commandId >= IDC_AI_TOGGLE_BASE && commandId < IDC_AI_TOGGLE_BASE + 8) {
        int playerIndex = commandId - IDC_AI_TOGGLE_BASE;
        if (playerIndex < gameState.getNumPlayers() && playerIndex > 0) {
            PlayerType currentType = gameState.getPlayerType(playerIndex);
            PlayerType newType = (currentType == HUMAN) ? AI_MEDIUM : HUMAN;
            gameState.setPlayerType(playerIndex, newType);
            updateDisplay();
        }
    }
}

void PentacubeUI::handleGameCommand(int commandId) {
    if (commandId == IDC_ROLL_BUTTON) {
        gameState.rollDice();
        updateDisplay();
    }
    else if (commandId >= IDC_UPPER_SCORE_BUTTON_BASE &&
        commandId < IDC_UPPER_SCORE_BUTTON_BASE + 6) {
        int category = commandId - IDC_UPPER_SCORE_BUTTON_BASE;
        gameState.scoreUpper(category);
        updateDisplay();
    }
    else if (commandId >= IDC_LOWER_SCORE_BUTTON_BASE &&
        commandId < IDC_LOWER_SCORE_BUTTON_BASE + 7) {
        int category = commandId - IDC_LOWER_SCORE_BUTTON_BASE;
        gameState.scoreLower(category);
        updateDisplay();
    }
    else if (commandId >= IDC_BONUS_PENTACUBE_BOX1 && commandId <= IDC_BONUS_PENTACUBE_BOX3) {
        gameState.scoreBonusPentacube();
        updateDisplay();
    }
    else if (commandId == IDC_NEW_GAME) {
        gameState.reset();
        updateDisplay();
    }
    else if (commandId == IDC_BACK_TO_MENU) {
        uiState = UI_MENU;
        updateDisplay();
    }
    else if (commandId == IDC_BACK_TO_LAUNCHER) {
        // Return to the main launcher from any game screen
        PostMessage(hMainWindow, WM_COMMAND, IDC_BACK_TO_LAUNCHER, 0);
    }
}