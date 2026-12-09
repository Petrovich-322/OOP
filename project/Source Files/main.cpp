#include <windows.h>

#include "viewer.h"

LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    VIEWER& Viewer = VIEWER::GetInstance();

    switch (message) {
        case WM_LBUTTONDOWN:
            Viewer.onLButtonDown(window, wParam, lParam);
            return 0;

        case WM_MOUSEMOVE:
            Viewer.onMouseMove(window, wParam, lParam);
            return 0;

        case WM_LBUTTONUP:
            Viewer.onLButtonUp(window, wParam, lParam);
            return 0;

        case WM_CAPTURECHANGED:
            Viewer.onCaptureChanged(window, wParam, lParam);
            return 0;

        case WM_MOUSEWHEEL:
            Viewer.onMouseWheel(window, wParam, lParam);
            return 0;

        case WM_KEYDOWN:
            Viewer.onKeyDown(window, wParam, lParam);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: 
            Viewer.onPaint(window);
            return 0;   

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(window, message, wParam, lParam);
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = L"3DRendererClass";

    if (!RegisterClassExW(&windowClass)) return 1;
    HWND window = CreateWindowW(
        windowClass.lpszClassName, L"3D Рендер — 1: куб, 2: піраміда, 3: октаедр, 4: сфера",
        WS_OVERLAPPEDWINDOW, 100, 100, 800, 600,
        nullptr, nullptr, instance, nullptr);
    if (!window) return 1;

    ShowWindow(window, showCommand);
    UpdateWindow(window);
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}







