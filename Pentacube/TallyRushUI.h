// TallyRushUI.h
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>
#include "TallyRushGame.h"

// Forward declaration to avoid circular includes
class PentacubeGraphics;

// Control IDs for TallyRush
#define IDC_TR_ROLL_DICE 6001
#define IDC_TR_BANK_SCORE 6002
#define IDC_TR_NEW_GAME 6003
#define IDC_TR_START_GAME 6004
#define IDC_TR_BACK_TO_LAUNCHER 6005
#define IDC_TR_BACK_TO_MENU 6006
#define IDC_TR_PLAYER_COUNT_BASE 6100
#define IDC_TR_SCORING_BUTTON_BASE 6200
#define IDC_TR_SHOW_RULES 6300
#define IDC_TR_HIGH_SCORES 6301
#define IDC_TR_SETTINGS 6302

#ifndef HMENU_ID
#define HMENU_ID(x) (HMENU)(INT_PTR)(x)
#endif

enum TallyRushUIState {
    TR_UI_MENU,
    TR_UI_HOW_TO_PLAY,      // Add missing state
    TR_UI_HIGH_SCORES,      // Add missing state
    TR_UI_PLAYER_SETUP,
    TR_UI_PLAYING,
    TR_UI_GAME_OVER
};

class TallyRushUI {
private:
    HWND hMainWindow;
    TallyRushUIState uiState;
    TallyRushGame game;
    PentacubeGraphics* graphics;  // Shared graphics instance

    // Animation timer
    UINT_PTR animationTimer;

    // UI Controls
    HWND hStartGameButton;
    HWND hHowToPlayButton;       // Add missing button
    HWND hHighScoresButton;      // Add missing button  
    HWND hSelectPlayersButton;   // Add missing button
    HWND hBackToLauncherButton;
    HWND hPlayerCountButtons[8];
    HWND hStartButton;
    HWND hBackToMenuButton;
    HWND hRollDiceButton;
    HWND hBankScoreButton;
    HWND hNewGameButton;
    HWND hBackButton;

    // Dynamic scoring buttons
    std::vector<HWND> hScoringButtons;
    std::vector<TallyRushScoringCombination> currentScoringOptions;

    // Game state
    bool waitingForPlayerChoice;
    bool showGameOverDialog;

public:
    TallyRushUI();
    ~TallyRushUI();

    // Core functions
    void initialize(HWND hwnd, PentacubeGraphics* sharedGraphics);
    void createControls();
    void updateDisplay();
    void handleCommand(int commandId, WPARAM wParam);
    void handleTimer(UINT timerId);
    void handleMouseClick(int x, int y);
    void handlePaint(HDC hdc);

    // Control visibility functions
    void showMenuControls(bool show);
    void showPlayerSetupControls(bool show);
    void showGameControls(bool show);
    void showAllControls(bool show);  // Hide/show all controls

    // Dynamic button management
    void createScoringButtons();
    void destroyScoringButtons();
    void updateButtonStates();

    // Game event handlers
    void onRollDice();
    void onBankScore();
    void onScoringSelection(int combinationIndex);
    void onPlayerCountChange(int numPlayers);

    // State management
    void showMenu();
    void showHowToPlay();           // Add missing method
    void showHighScores();          // Add missing method
    void showPlayerSetup();
    void startNewGame();
    void showGameOver();
    void returnToLauncher();

    // Game display functions
    void updateGameDisplay();

    // Paint handlers
    void paintMenuScene(HDC hdc);
    void paintPlayerSetupScene(HDC hdc);
    void paintGameScene(HDC hdc);
    void paintHowToPlayScene(HDC hdc);
    void paintHighScoresScene(HDC hdc);  // Add missing method

    // Dice rendering
    void drawGameDice(HDC hdc);
    void drawDice(HDC hdc, int x, int y, int size, int value, bool locked);

    // Status display
    void displayGameStatus(HDC hdc);
    void displayPlayerScores(HDC hdc);

    // Utility functions
    std::string formatScore(int score) const;
};