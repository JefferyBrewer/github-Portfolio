// PentacubeGameLauncher.cpp - Updated with proper paint control
#include "PentacubeGameLauncher.h"
#include "PentacubeGraphics.h"
#include <cstring>

PentacubeGameLauncher::PentacubeGameLauncher() :
    hMainWindow(nullptr),
    launcherState(LAUNCHER_MAIN),
    animationTimer(0),
    hPentaCubeButton(nullptr),
    hGame2Button(nullptr),
    hGame3Button(nullptr),
    hGame4Button(nullptr),
    hExitButton(nullptr) {

    initializeGameList();
}

PentacubeGameLauncher::~PentacubeGameLauncher() {
    if (animationTimer) {
        KillTimer(hMainWindow, animationTimer);
        animationTimer = 0;
    }
}

void PentacubeGameLauncher::initialize(HWND hwnd) {
    hMainWindow = hwnd;
    createControls();
    animationTimer = SetTimer(hMainWindow, 2, 80, NULL);
    updateDisplay();
}

void PentacubeGameLauncher::initializeGameList() {
    gameList.clear();

    GameInfo pentacube;
    pentacube.title = "PentaCube";
    pentacube.description = "Roll • Score • Conquer\nClassic dice game with strategic scoring";
    pentacube.status = "Available";
    pentacube.available = true;
    gameList.push_back(pentacube);

    GameInfo tallyrush;
    tallyrush.title = "TallyRush";
    tallyrush.description = "Fast-Paced Dice Scoring Action\nRoll, score combinations, and race to 10,000!";
    tallyrush.status = "Available";
    tallyrush.available = true;
    gameList.push_back(tallyrush);

    GameInfo game3;
    game3.title = "Game 3";
    game3.description = "Coming Soon\nAnother amazing game experience";
    game3.status = "Planned";
    game3.available = false;
    gameList.push_back(game3);

    GameInfo game4;
    game4.title = "Game 4";
    game4.description = "Coming Soon\nMore gaming fun awaits";
    game4.status = "Concept";
    game4.available = false;
    gameList.push_back(game4);
}

void PentacubeGameLauncher::createControls() {
    const int buttonWidth = 300;
    const int buttonHeight = 80;  // Same height for both games
    const int centerX = 700 - buttonWidth / 2;
    const int startY = 300;
    const int spacing = 100;

    // PentaCube button
    hPentaCubeButton = CreateWindow(
        L"BUTTON", L"PentaCube",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY, buttonWidth, buttonHeight,
        hMainWindow, HMENU_ID(IDC_LAUNCH_PENTACUBE), NULL, NULL
    );

    // TallyRush button - NOW MATCHES PentaCube button size
    hGame2Button = CreateWindow(
        L"BUTTON", L"TallyRush",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing, buttonWidth, buttonHeight,  // Same height as PentaCube
        hMainWindow, HMENU_ID(IDC_LAUNCH_TALLYRUSH), NULL, NULL
    );

    // Game 3 button (smaller, disabled)
    hGame3Button = CreateWindow(
        L"BUTTON", L"Game 3",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 2, buttonWidth, buttonHeight - 20,
        hMainWindow, HMENU_ID(IDC_LAUNCH_GAME3), NULL, NULL
    );

    // Game 4 button (smaller, disabled)
    hGame4Button = CreateWindow(
        L"BUTTON", L"Game 4",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        centerX, startY + spacing * 3, buttonWidth, buttonHeight - 20,
        hMainWindow, HMENU_ID(IDC_LAUNCH_GAME4), NULL, NULL
    );

    // Exit button (smaller, bottom right)
    hExitButton = CreateWindow(
        L"BUTTON", L"Exit",
        WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        1200, 800, 100, 40,
        hMainWindow, HMENU_ID(IDC_LAUNCHER_EXIT), NULL, NULL
    );

    // Enable both main games, disable others
    EnableWindow(hPentaCubeButton, TRUE);
    EnableWindow(hGame2Button, TRUE);   // TallyRush is ready!
    EnableWindow(hGame3Button, FALSE);
    EnableWindow(hGame4Button, FALSE);
}

void PentacubeGameLauncher::updateDisplay() {
    switch (launcherState) {
    case LAUNCHER_MAIN:
        showLauncherControls(true);
        SetWindowTextA(hMainWindow, "DICE GAMES - Select Your Adventure");
        break;
    case LAUNCHER_PENTACUBE_RUNNING:
        showLauncherControls(false);
        break;
    case LAUNCHER_TALLYRUSH_RUNNING:
        showLauncherControls(false);
        break;
    }
    InvalidateRect(hMainWindow, NULL, TRUE);
}

void PentacubeGameLauncher::showLauncherControls(bool show) {
    int cmdShow = show ? SW_SHOW : SW_HIDE;
    ShowWindow(hPentaCubeButton, cmdShow);
    ShowWindow(hGame2Button, cmdShow);
    ShowWindow(hGame3Button, cmdShow);
    ShowWindow(hGame4Button, cmdShow);
    ShowWindow(hExitButton, cmdShow);
}

void PentacubeGameLauncher::handleCommand(int commandId, WPARAM wParam) {
    switch (commandId) {
    case IDC_LAUNCH_PENTACUBE:
        launchPentaCube();
        break;
    case IDC_LAUNCH_TALLYRUSH:
        launchTallyRush();
        break;
    case IDC_LAUNCH_GAME3:
        MessageBoxA(hMainWindow, "Game 3 is in the planning phase!\nExciting features coming soon.",
            "Coming Soon", MB_OK | MB_ICONINFORMATION);
        break;
    case IDC_LAUNCH_GAME4:
        MessageBoxA(hMainWindow, "Game 4 is still in the concept stage!\nMore details to follow.",
            "Coming Soon", MB_OK | MB_ICONINFORMATION);
        break;
    case IDC_LAUNCHER_EXIT:
        PostMessage(hMainWindow, WM_CLOSE, 0, 0);
        break;
    }
}

void PentacubeGameLauncher::launchPentaCube() {
    launcherState = LAUNCHER_PENTACUBE_RUNNING;
    updateDisplay();
}

void PentacubeGameLauncher::launchTallyRush() {
    launcherState = LAUNCHER_TALLYRUSH_RUNNING;
    updateDisplay();
}

void PentacubeGameLauncher::returnToLauncher() {
    launcherState = LAUNCHER_MAIN;
    updateDisplay();

    // CRITICAL: Make sure launcher controls are visible again
    showLauncherControls(true);
}

void PentacubeGameLauncher::handleTimer(UINT timerId) {
    if (timerId == animationTimer && launcherState == LAUNCHER_MAIN) {
        graphics.updateAnimation();
        if (graphics.needsRedrawUpdate()) {
            InvalidateRect(hMainWindow, NULL, FALSE);
        }
    }
}

void PentacubeGameLauncher::handlePaint(HDC hdc) {
    // CRITICAL FIX: Only paint launcher content when in LAUNCHER_MAIN state
    if (launcherState != LAUNCHER_MAIN) {
        return;  // Don't paint anything if launcher is not active
    }

    // Background is now drawn in Main.cpp, so just paint the launcher scene
    paintLauncherScene(hdc);
}

void PentacubeGameLauncher::paintLauncherScene(HDC hdc) {
    drawLauncherTitle(hdc);
    drawGameDescriptions(hdc);
}

void PentacubeGameLauncher::drawLauncherTitle(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    HFONT hTitleFont = CreateFont(64, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial Black");
    HFONT oldFont = (HFONT)SelectObject(hdc, hTitleFont);

    const char* titleText = "DICE GAMES!";
    int titleLen = static_cast<int>(strlen(titleText));

    SIZE textSize;
    GetTextExtentPoint32A(hdc, titleText, titleLen, &textSize);
    int titleX = (1400 - textSize.cx) / 2;
    int titleY = 100;

    SetTextColor(hdc, RGB(180, 180, 220));
    TextOutA(hdc, titleX - 2, titleY - 2, titleText, titleLen);
    TextOutA(hdc, titleX + 2, titleY + 2, titleText, titleLen);

    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutA(hdc, titleX, titleY, titleText, titleLen);

    SelectObject(hdc, oldFont);
    DeleteObject(hTitleFont);

    HFONT hSubtitleFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    oldFont = (HFONT)SelectObject(hdc, hSubtitleFont);

    const char* subtitleText = "Choose Your Gaming Experience";
    int subtitleLen = static_cast<int>(strlen(subtitleText));

    GetTextExtentPoint32A(hdc, subtitleText, subtitleLen, &textSize);
    int subtitleX = (1400 - textSize.cx) / 2;
    int subtitleY = titleY + 80;

    SetTextColor(hdc, RGB(200, 200, 255));
    TextOutA(hdc, subtitleX, subtitleY, subtitleText, subtitleLen);

    SelectObject(hdc, oldFont);
    DeleteObject(hSubtitleFont);
}

void PentacubeGameLauncher::drawGameDescriptions(HDC hdc) {
    SetBkMode(hdc, TRANSPARENT);

    HFONT hDescFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hDescFont);

    int rightColumnX = 1050;
    int startY = 280;
    int gameSpacing = 100;

    for (size_t i = 0; i < gameList.size(); i++) {
        int y = startY + static_cast<int>(i) * gameSpacing;

        SetTextColor(hdc, gameList[i].available ? RGB(255, 255, 150) : RGB(180, 180, 180));
        HFONT hTitleFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
        HFONT tempOld = (HFONT)SelectObject(hdc, hTitleFont);

        TextOutA(hdc, rightColumnX, y, gameList[i].title.c_str(),
            static_cast<int>(gameList[i].title.length()));

        SelectObject(hdc, tempOld);
        DeleteObject(hTitleFont);

        SetTextColor(hdc, gameList[i].available ? RGB(255, 255, 255) : RGB(150, 150, 150));
        SelectObject(hdc, hDescFont);

        std::string desc = gameList[i].description;
        size_t newlinePos = desc.find('\n');
        if (newlinePos != std::string::npos) {
            std::string line1 = desc.substr(0, newlinePos);
            std::string line2 = desc.substr(newlinePos + 1);

            TextOutA(hdc, rightColumnX, y + 25, line1.c_str(), static_cast<int>(line1.length()));
            TextOutA(hdc, rightColumnX, y + 45, line2.c_str(), static_cast<int>(line2.length()));
        }
        else {
            TextOutA(hdc, rightColumnX, y + 25, desc.c_str(), static_cast<int>(desc.length()));
        }

        SetTextColor(hdc, gameList[i].available ? RGB(150, 255, 150) : RGB(255, 200, 100));
        TextOutA(hdc, rightColumnX, y + 65, gameList[i].status.c_str(),
            static_cast<int>(gameList[i].status.length()));
    }

    SelectObject(hdc, oldFont);
    DeleteObject(hDescFont);
}

void PentacubeGameLauncher::handleMouseMove(int x, int y) {
    // Future hover effects can go here
}