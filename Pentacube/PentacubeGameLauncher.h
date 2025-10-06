// PentacubeGameLauncher.h 
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "PentacubeGraphics.h"

// Control IDs for launcher
#define IDC_LAUNCH_PENTACUBE 5001
#define IDC_LAUNCH_TALLYRUSH 5002  // Changed from IDC_LAUNCH_GAME2
#define IDC_LAUNCH_GAME3 5003
#define IDC_LAUNCH_GAME4 5004
#define IDC_LAUNCHER_EXIT 5005

#ifndef HMENU_ID
#define HMENU_ID(x) (HMENU)(INT_PTR)(x)
#endif

enum LauncherUIState {
    LAUNCHER_MAIN,
    LAUNCHER_PENTACUBE_RUNNING,
    LAUNCHER_TALLYRUSH_RUNNING  // Add TallyRush state
};

class PentacubeGameLauncher {
private:
    HWND hMainWindow;
    LauncherUIState launcherState;
    PentacubeGraphics graphics;

    // Animation timer for launcher effects
    UINT_PTR animationTimer;

    // UI Controls for launcher
    HWND hPentaCubeButton;
    HWND hGame2Button;  // This will be the TallyRush button
    HWND hGame3Button;
    HWND hGame4Button;
    HWND hExitButton;

    // Game titles and descriptions
    struct GameInfo {
        std::string title;
        std::string description;
        std::string status;
        bool available;
    };

    std::vector<GameInfo> gameList;

public:
    PentacubeGameLauncher();
    ~PentacubeGameLauncher();

    // Core functions
    void initialize(HWND hwnd);
    void createControls();
    void updateDisplay();
    void handleCommand(int commandId, WPARAM wParam);
    void handleTimer(UINT timerId);
    void handlePaint(HDC hdc);
    void handleMouseMove(int x, int y);

    // Navigation functions
    void launchPentaCube();
    void launchTallyRush();  // Add TallyRush launcher
    void returnToLauncher();
    bool isInLauncher() const { return launcherState == LAUNCHER_MAIN; }
    bool isTallyRushRunning() const { return launcherState == LAUNCHER_TALLYRUSH_RUNNING; }  // Add state check

    // Control visibility
    void showLauncherControls(bool show);

    // Paint functions
    void paintLauncherScene(HDC hdc);
    void drawGameButton(HDC hdc, int index, int x, int y, int width, int height, bool hovered = false);
    void drawLauncherTitle(HDC hdc);
    void drawGameDescriptions(HDC hdc);

private:
    void initializeGameList();
    int getButtonIndexAtPoint(int x, int y) const;
};