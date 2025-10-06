// PentacubeUI_Launcher.cpp 
#include "PentacubeUI.h"
#include "TallyRushUI.h"

void PentacubeUI::initializeLauncher() {
    gameLauncher.initialize(hMainWindow);
}

void PentacubeUI::handleLauncherCommand(int commandId) {
    if (commandId == IDC_LAUNCH_PENTACUBE) {
        launchPentaCubeFromLauncher();
    }
    else if (commandId == IDC_LAUNCH_TALLYRUSH) {
        launchTallyRushFromLauncher();
    }
    else {
        // Forward other launcher commands to the launcher
        gameLauncher.handleCommand(commandId, 0);
    }
}

void PentacubeUI::launchPentaCubeFromLauncher() {
    // Transition from launcher to PentaCube menu
    uiState = UI_MENU;
    gameLauncher.launchPentaCube();
    updateDisplay();
}

void PentacubeUI::launchTallyRushFromLauncher() {
    // Transition from launcher to TallyRush
    uiState = UI_TALLYRUSH_ACTIVE;

    // Initialize TallyRush UI if not already done
    if (!tallyRushUI) {
        tallyRushUI = new TallyRushUI();
        tallyRushUI->initialize(hMainWindow, &graphics);
    }

    // Hide all PentaCube controls
    showAllControls(false);

    gameLauncher.launchTallyRush();
    updateDisplay();
}

void PentacubeUI::returnToLauncher() {
    // Return from any game to launcher
    uiState = UI_LAUNCHER;
    gameLauncher.returnToLauncher();
    updateDisplay();
}