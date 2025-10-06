// main.cpp - Updated to properly hide launcher controls
#define NOMINMAX
#include <windows.h>
#include <ctime>
#include "PentacubeGameLauncher.h"
#include "PentacubeUI.h"
#include "TallyRushUI.h"

// Window dimensions
const int WINDOW_WIDTH = 1400;
const int WINDOW_HEIGHT = 912;

// Global managers
PentacubeGameLauncher g_launcher;
PentacubeUI g_pentacubeUI;
TallyRushUI g_tallyRushUI;
PentacubeGraphics g_graphics;

enum AppState {
    APP_LAUNCHER,
    APP_PENTACUBE,
    APP_TALLYRUSH
};

AppState g_currentApp = APP_LAUNCHER;
bool g_pentacubeInitialized = false;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        // Initialize the launcher first
        g_launcher.initialize(hwnd);
        g_currentApp = APP_LAUNCHER;
        break;

    case WM_LBUTTONDOWN: {
        int x = LOWORD(lParam);
        int y = HIWORD(lParam);

        switch (g_currentApp) {
        case APP_LAUNCHER:
            // Launcher doesn't need mouse clicks
            break;
        case APP_PENTACUBE:
            g_pentacubeUI.handleMouseClick(x, y);
            break;
        case APP_TALLYRUSH:
            g_tallyRushUI.handleMouseClick(x, y);
            break;
        }
        break;
    }

    case WM_COMMAND: {
        int commandId = LOWORD(wParam);

        // Handle launcher commands that switch apps
        if (commandId == IDC_LAUNCH_PENTACUBE && g_currentApp == APP_LAUNCHER) {
            // CRITICAL: Hide launcher controls FIRST
            g_launcher.showLauncherControls(false);

            g_pentacubeUI.initialize(hwnd);
            g_pentacubeInitialized = true;
            g_currentApp = APP_PENTACUBE;
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        else if (commandId == IDC_LAUNCH_TALLYRUSH && g_currentApp == APP_LAUNCHER) {
            // CRITICAL: Hide launcher controls FIRST
            g_launcher.showLauncherControls(false);

            // Hide PentaCube controls if they were previously initialized
            if (g_pentacubeInitialized) {
                g_pentacubeUI.showAllControls(false);
            }

            g_tallyRushUI.initialize(hwnd, &g_graphics);
            g_currentApp = APP_TALLYRUSH;
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        else if (commandId == IDC_TR_BACK_TO_LAUNCHER && g_currentApp == APP_TALLYRUSH) {
            // Hide TallyRush controls
            g_tallyRushUI.showAllControls(false);

            // Return to launcher
            g_currentApp = APP_LAUNCHER;
            g_launcher.returnToLauncher();
            g_launcher.showLauncherControls(true);  // Make sure launcher controls are visible
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        else if (commandId == IDC_BACK_TO_LAUNCHER && g_currentApp == APP_PENTACUBE) {
            // Hide PentaCube controls
            g_pentacubeUI.showAllControls(false);

            // Return to launcher
            g_currentApp = APP_LAUNCHER;
            g_launcher.returnToLauncher();
            g_launcher.showLauncherControls(true);  // Make sure launcher controls are visible
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }

        // Forward commands to the appropriate app
        switch (g_currentApp) {
        case APP_LAUNCHER:
            g_launcher.handleCommand(commandId, wParam);
            break;
        case APP_PENTACUBE:
            g_pentacubeUI.handleCommand(commandId, wParam);
            break;
        case APP_TALLYRUSH:
            g_tallyRushUI.handleCommand(commandId, wParam);
            break;
        }
        break;
    }

    case WM_TIMER: {
        switch (g_currentApp) {
        case APP_LAUNCHER:
            g_launcher.handleTimer(static_cast<UINT>(wParam));
            break;
        case APP_PENTACUBE:
            g_pentacubeUI.handleTimer(static_cast<UINT>(wParam));
            break;
        case APP_TALLYRUSH:
            g_tallyRushUI.handleTimer(static_cast<UINT>(wParam));
            break;
        }
        break;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Draw gradient background first for all apps
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        g_graphics.drawGradientBackground(hdc, clientRect);

        // Only paint the current active app
        switch (g_currentApp) {
        case APP_LAUNCHER:
            g_launcher.handlePaint(hdc);
            break;
        case APP_PENTACUBE:
            g_pentacubeUI.handlePaint(hdc);
            break;
        case APP_TALLYRUSH:
            g_tallyRushUI.handlePaint(hdc);
            break;
        }

        EndPaint(hwnd, &ps);
        break;
    }

    case WM_SIZE:
        InvalidateRect(hwnd, NULL, TRUE);
        break;

    case WM_ERASEBKGND:
        return TRUE;

    case WM_KEYDOWN:
        // Forward keyboard shortcuts to the appropriate app
        switch (g_currentApp) {
        case APP_LAUNCHER:
            // No keyboard shortcuts for launcher
            break;
        case APP_PENTACUBE:
            switch (wParam) {
            case VK_F1:
                PostMessage(hwnd, WM_COMMAND, IDC_SHOW_RULES, 0);
                break;
            case VK_F2:
                PostMessage(hwnd, WM_COMMAND, IDC_NEW_GAME, 0);
                break;
            case VK_ESCAPE:
                PostMessage(hwnd, WM_COMMAND, IDC_BACK_TO_MENU, 0);
                break;
            case VK_SPACE:
                PostMessage(hwnd, WM_COMMAND, IDC_ROLL_BUTTON, 0);
                break;
            }
            break;
        case APP_TALLYRUSH:
            switch (wParam) {
            case VK_ESCAPE:
                PostMessage(hwnd, WM_COMMAND, IDC_TR_BACK_TO_LAUNCHER, 0);
                break;
            case VK_SPACE:
                PostMessage(hwnd, WM_COMMAND, IDC_TR_ROLL_DICE, 0);
                break;
            }
            break;
        }
        break;

    case WM_CLOSE:
        if (MessageBoxA(hwnd, "Are you sure you want to quit Dice Games?", "Confirm Exit",
            MB_YESNO | MB_ICONQUESTION) == IDYES) {
            DestroyWindow(hwnd);
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

_Use_decl_annotations_
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    srand(static_cast<unsigned int>(time(nullptr)));

    const wchar_t CLASS_NAME[] = L"DiceGamesWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.style = CS_HREDRAW | CS_VREDRAW;

    if (!RegisterClass(&wc)) {
        MessageBoxA(NULL, "Failed to register window class!", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    RECT windowRect = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, FALSE);
    int adjustedWidth = windowRect.right - windowRect.left;
    int adjustedHeight = windowRect.bottom - windowRect.top;

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int windowX = (screenWidth - adjustedWidth) / 2;
    int windowY = (screenHeight - adjustedHeight) / 2;

    HWND hMainWindow = CreateWindowEx(
        WS_EX_APPWINDOW,
        CLASS_NAME,
        L"Dice Games",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
        windowX, windowY,
        adjustedWidth, adjustedHeight,
        NULL, NULL, hInstance, NULL
    );

    if (hMainWindow == NULL) {
        MessageBoxA(NULL, "Failed to create main window!", "Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(hMainWindow, nCmdShow);
    UpdateWindow(hMainWindow);

    MSG msg = {};
    BOOL messageResult;

    while ((messageResult = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (messageResult == -1) {
            MessageBoxA(NULL, "Error in message loop!", "Error", MB_OK | MB_ICONERROR);
            break;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return static_cast<int>(msg.wParam);
}