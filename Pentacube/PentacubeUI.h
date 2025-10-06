// PentacubeUI.h 
#pragma once
#define NOMINMAX
#include <windows.h>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include "PentacubeGameCore.h"
#include "PentacubeAI.h"
#include "PentacubeHighScoreManager.h"
#include "PentacubeGraphics.h"
#include "PentacubeGameLauncher.h"

// Forward declaration to avoid circular includes
class TallyRushUI;

// Control IDs
#define IDC_ROLL_BUTTON 1001
#define IDC_UPPER_SCORE_BUTTON_BASE 2000
#define IDC_LOWER_SCORE_BUTTON_BASE 2100
#define IDC_BONUS_PENTACUBE_BOX1 2201
#define IDC_BONUS_PENTACUBE_BOX2 2202
#define IDC_BONUS_PENTACUBE_BOX3 2203
#define IDC_AI_TOGGLE_BASE 2300
#define IDC_NEW_GAME 3000
#define IDC_PLAYER_COUNT_BASE 3100
#define IDC_START_GAME 3200
#define IDC_BACK_TO_MENU 3300
#define IDC_SHOW_RULES 3500
#define IDC_HIGH_SCORES 3600
#define IDC_SETTINGS 3700
#define IDC_ENTER_NAME_EDIT 3800
#define IDC_SAVE_SCORE_BUTTON 3900
#define IDC_PLAYER_NAME_EDIT_BASE 4000
#define IDC_PLAYER_NAME_LABEL_BASE 4100
#define IDC_CUSTOMIZE_NAMES 4200
#define IDC_CLEAR_SCORES 4300
#define IDC_BACK_TO_LAUNCHER 4400

#ifndef HMENU_ID
#define HMENU_ID(x) (HMENU)(INT_PTR)(x)
#endif

enum GameUIState {
    UI_LAUNCHER,
    UI_MENU,
    UI_PLAYING,
    UI_HIGH_SCORE_ENTRY,
    UI_PLAYER_SETUP,
    UI_HIGH_SCORES_DISPLAY,
    UI_HOW_TO_PLAY,
    UI_TALLYRUSH_ACTIVE  // Add TallyRush state
};

class PentacubeUI {
private:
    HWND hMainWindow;
    GameUIState uiState;
    PentacubeGameState gameState;
    PentacubeAI aiPlayer;
    PentacubeGraphics graphics;
    PentacubeGameLauncher gameLauncher;
    TallyRushUI* tallyRushUI;  // Pointer to TallyRush UI instance

    // High score system
    PentacubeHighScoreManager highScoreManager;
    int pendingScore;
    int pendingPlayerIndex;

    // Animation timer
    UINT_PTR animationTimer;

    // UI Controls
    HWND hRollButton;
    HWND hUpperSectionButtons[6];
    HWND hLowerSectionButtons[7];
    HWND hBonusPentacubeBoxes[3];
    HWND hNewGameButton;
    HWND hBackToMenuButton;
    HWND hPlayerCountButtons[8];
    HWND hStartGameButton;
    HWND hPlayerCountLabel;
    HWND hScoreboardLabels[8];
    HWND hScoreboardScores[8];
    HWND hAIToggleButtons[8];

    // Menu buttons
    HWND hRulesButton;
    HWND hHighScoresButton;
    HWND hSettingsButton;
    HWND hBackToLauncherButton;

    // High score entry controls
    HWND hNameEntryLabel;
    HWND hNameEntryEdit;
    HWND hSaveScoreButton;
    HWND hSkipScoreButton;

    // Player setup controls
    HWND hPlayerNameLabels[8];
    HWND hPlayerNameEdits[8];
    HWND hPlayerNameInstructions;
    HWND hSaveNamesButton;

    // High scores display controls
    HWND hClearScoresButton;

    // Category names
    const char* upperSectionNames[6] = {
        "Ones", "Twos", "Threes", "Fours", "Fives", "Sixes"
    };

    const char* lowerSectionNames[7] = {
        "3 of a Kind", "4 of a Kind", "Full House", "Small Straight",
        "Large Straight", "Pentacube", "Chance"
    };

public:
    PentacubeUI();
    ~PentacubeUI();

    // Core functions
    void initialize(HWND hwnd);
    void createControls();
    void updateDisplay();
    void handleCommand(int commandId, WPARAM wParam);
    void handleTimer(UINT timerId);
    void handleMouseClick(int x, int y);
    void handlePaint(HDC hdc);

    // Launcher functions
    void initializeLauncher();
    void handleLauncherCommand(int commandId);
    void launchPentaCubeFromLauncher();
    void launchTallyRushFromLauncher();  // Add TallyRush launcher
    void returnToLauncher();

    // Control visibility functions
    void showMenuControls(bool show);
    void showHighScoreEntryControls(bool show);
    void showHighScoresDisplayControls(bool show);
    void showHowToPlayControls(bool show);
    void showPlayerSetupControls(bool show);
    void showGameControls(bool show);
    void showAllControls(bool show);  // NEW: Hide/show all controls

    // Command handlers
    void handleMenuCommand(int commandId);
    void handleHighScoreCommand(int commandId);
    void handleHighScoresDisplayCommand(int commandId);
    void handleHowToPlayCommand(int commandId);
    void handlePlayerSetupCommand(int commandId);
    void handleGameCommand(int commandId);

    // Paint handlers
    void paintMenuScene(HDC hdc);
    void paintHighScoreEntryScene(HDC hdc);
    void paintHighScoresDisplayScene(HDC hdc);
    void paintHowToPlayScene(HDC hdc);
    void paintPlayerSetupScene(HDC hdc);
    void paintGameScene(HDC hdc);

    // Game functions
    void updateGameDisplay();
    void updateMenuDisplay();
    void updatePlayerSetupDisplay();
    void savePlayerNames();

    // High score functions
    void showGameOverMessage();
    void checkForHighScores();
    void showHighScoreEntry();
    void saveHighScore();
    void clearHighScores();
};