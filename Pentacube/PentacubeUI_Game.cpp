// PentacubeUI_Game.cpp 
#include "PentacubeUI.h"

void PentacubeUI::updateGameDisplay() {
    if (gameState.getPlayerType(gameState.getCurrentPlayer()) != HUMAN &&
        !gameState.isGameOver()) {
        Sleep(500);
        aiPlayer.executeTurn(gameState);
        updateDisplay();
        return;
    }

    const PentacubeDice& dice = gameState.getDice();
    const PentacubeScorecard& currentScorecard = gameState.getScorecard(gameState.getCurrentPlayer());

    if (gameState.canRoll()) {
        std::string rollText = "Roll (" + std::to_string(gameState.getRollsRemaining()) + " left)";
        SetWindowTextA(hRollButton, rollText.c_str());
        EnableWindow(hRollButton, TRUE);
    }
    else {
        SetWindowTextA(hRollButton, "No Rolls Left");
        EnableWindow(hRollButton, FALSE);
    }

    for (int i = 0; i < 6; i++) {
        std::string text = upperSectionNames[i];
        text += ": ";
        if (currentScorecard.getUpperScored()[i]) {
            text += std::to_string(currentScorecard.getUpperScores()[i]);
            EnableWindow(hUpperSectionButtons[i], FALSE);
        }
        else {
            text += std::to_string(currentScorecard.previewUpperScore(i, dice));
            EnableWindow(hUpperSectionButtons[i], gameState.canScore());
        }
        SetWindowTextA(hUpperSectionButtons[i], text.c_str());
    }

    for (int i = 0; i < 7; i++) {
        std::string text = lowerSectionNames[i];
        text += ": ";
        if (currentScorecard.getLowerScored()[i]) {
            text += std::to_string(currentScorecard.getLowerScores()[i]);
            EnableWindow(hLowerSectionButtons[i], FALSE);
        }
        else {
            text += std::to_string(currentScorecard.previewLowerScore(i, dice));
            EnableWindow(hLowerSectionButtons[i], gameState.canScore());
        }
        SetWindowTextA(hLowerSectionButtons[i], text.c_str());
    }

    for (int i = 0; i < 3; i++) {
        if (currentScorecard.getBonusPentacubes()[i]) {
            SetWindowTextA(hBonusPentacubeBoxes[i], "X");
            EnableWindow(hBonusPentacubeBoxes[i], FALSE);
        }
        else {
            SetWindowTextA(hBonusPentacubeBoxes[i], "");
            bool canScore = currentScorecard.canScoreBonusPentacube(dice) && gameState.canScore();
            EnableWindow(hBonusPentacubeBoxes[i], canScore);
        }
    }

    for (int i = 0; i < gameState.getNumPlayers(); i++) {
        const PentacubeScorecard& scorecard = gameState.getScorecard(i);
        std::string playerText = gameState.getPlayerDisplayName(i);
        if (i == gameState.getCurrentPlayer()) {
            playerText = ">> " + playerText + " <<";
        }
        SetWindowTextA(hScoreboardLabels[i], playerText.c_str());

        std::ostringstream scoreStream;
        scoreStream << "Total: " << scorecard.getGrandTotal() << "\n";
        scoreStream << "Upper: " << scorecard.getUpperTotal();
        if (scorecard.getUpperBonus() > 0) {
            scoreStream << " (+35)";
        }
        scoreStream << "\nLower: " << scorecard.getLowerTotal();
        if (scorecard.getBonusPentacubeTotal() > 0) {
            scoreStream << "\nBonus Y: " << scorecard.getBonusPentacubeTotal();
        }
        SetWindowTextA(hScoreboardScores[i], scoreStream.str().c_str());
    }

    if (gameState.isGameOver()) {
        showGameOverMessage();
    }
}

void PentacubeUI::updateMenuDisplay() {
    for (int i = 0; i < 8; i++) {
        std::string text = std::to_string(i + 1) + " Player";
        if (i + 1 > 1) text += "s";
        if (i + 1 == gameState.getNumPlayers()) {
            text = ">> " + text + " <<";
        }
        SetWindowTextA(hPlayerCountButtons[i], text.c_str());
    }
}

void PentacubeUI::updatePlayerSetupDisplay() {
    // Update player count buttons
    updateMenuDisplay();

    // Update AI toggle buttons
    for (int i = 0; i < gameState.getNumPlayers(); i++) {
        std::string toggleText;
        if (i == 0) {
            toggleText = "Human";
            EnableWindow(hAIToggleButtons[i], FALSE);
        }
        else {
            toggleText = gameState.getPlayerType(i) == HUMAN ? "Human" : "AI";
            EnableWindow(hAIToggleButtons[i], TRUE);
        }
        SetWindowTextA(hAIToggleButtons[i], toggleText.c_str());
    }
}

void PentacubeUI::savePlayerNames() {
    for (int i = 0; i < gameState.getNumPlayers(); i++) {
        char nameBuffer[64];
        GetWindowTextA(hPlayerNameEdits[i], nameBuffer, sizeof(nameBuffer));
        std::string playerName(nameBuffer);
        playerName.erase(0, playerName.find_first_not_of(" \t"));
        playerName.erase(playerName.find_last_not_of(" \t") + 1);
        if (!playerName.empty()) {
            gameState.setPlayerName(i, playerName);
        }
        else {
            gameState.setPlayerName(i, "Player " + std::to_string(i + 1));
        }
    }
}

void PentacubeUI::showGameOverMessage() {
    std::vector<int> winners = gameState.getWinners();
    std::ostringstream message;
    message << "Game Over!\n\nFinal Scores:\n";

    std::vector<std::pair<int, int>> playerScores;
    for (int i = 0; i < gameState.getNumPlayers(); i++) {
        playerScores.push_back(std::make_pair(gameState.getScorecard(i).getGrandTotal(), i));
    }
    std::sort(playerScores.rbegin(), playerScores.rend());

    for (const auto& pair : playerScores) {
        message << gameState.getPlayerDisplayName(pair.second) << ": " << pair.first << " points\n";
    }

    message << "\n";
    if (winners.size() == 1) {
        message << gameState.getPlayerDisplayName(winners[0]) << " Wins!";
    }
    else {
        message << "It's a tie between: ";
        for (size_t i = 0; i < winners.size(); i++) {
            if (i > 0) message << ", ";
            message << gameState.getPlayerDisplayName(winners[i]);
        }
        message << "!";
    }

    MessageBoxA(hMainWindow, message.str().c_str(), "Game Over", MB_OK);
    checkForHighScores();
}

void PentacubeUI::checkForHighScores() {
    for (int i = 0; i < gameState.getNumPlayers(); i++) {
        if (gameState.getPlayerType(i) == HUMAN) {
            int score = gameState.getScorecard(i).getGrandTotal();
            if (highScoreManager.isHighScore(score)) {
                pendingScore = score;
                pendingPlayerIndex = i;
                showHighScoreEntry();
                return;
            }
        }
    }
}

void PentacubeUI::showHighScoreEntry() {
    uiState = UI_HIGH_SCORE_ENTRY;
    std::string defaultName = gameState.getPlayerName(pendingPlayerIndex);
    SetWindowTextA(hNameEntryEdit, defaultName.c_str());
    updateDisplay();
    SetFocus(hNameEntryEdit);
    SendMessage(hNameEntryEdit, EM_SETSEL, 0, -1);
}

void PentacubeUI::saveHighScore() {
    char nameBuffer[256];
    GetWindowTextA(hNameEntryEdit, nameBuffer, sizeof(nameBuffer));

    std::string playerName(nameBuffer);
    if (playerName.empty()) {
        playerName = "Anonymous";
    }
    if (playerName.length() > 16) {
        playerName = playerName.substr(0, 16);
    }

    if (highScoreManager.addHighScore(playerName, pendingScore)) {
        std::ostringstream congratsMsg;
        congratsMsg << "Congratulations!\n\n";
        congratsMsg << playerName << " scored " << pendingScore << " points!\n";
        congratsMsg << "Ranked #" << highScoreManager.getScoreRank(pendingScore) << " on the high score list!";
        MessageBoxA(hMainWindow, congratsMsg.str().c_str(), "High Score Saved!", MB_OK | MB_ICONINFORMATION);
    }

    pendingScore = 0;
    pendingPlayerIndex = -1;
    uiState = UI_HIGH_SCORES_DISPLAY;
    updateDisplay();
}

void PentacubeUI::clearHighScores() {
    int result = MessageBoxA(hMainWindow,
        "Are you sure you want to clear all high scores?\nThis action cannot be undone!",
        "Clear High Scores", MB_YESNO | MB_ICONWARNING);

    if (result == IDYES) {
        highScoreManager.clearHighScores();
        MessageBoxA(hMainWindow, "All high scores have been cleared.", "Scores Cleared", MB_OK | MB_ICONINFORMATION);
        updateDisplay();
    }
}