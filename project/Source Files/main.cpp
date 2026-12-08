#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include "shapes.h"

Cube cube;
Pyramid pyramid;
Octahedron octahedron;
Sphere sphere;
Camera camera;
Floor groundPlane;
Shape3D* currentShape = &cube;
bool isDragging = false;
POINT previousMousePosition{};

LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_LBUTTONDOWN:
        isDragging = true;
        previousMousePosition = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        SetCapture(window);
        SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
        return 0;

    case WM_MOUSEMOVE:
        if (isDragging) {
            const POINT currentPosition{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            const int deltaX = currentPosition.x - previousMousePosition.x;
            const int deltaY = currentPosition.y - previousMousePosition.y;
            camera.Rotate(-deltaY * 0.01, -deltaX * 0.01);
            previousMousePosition = currentPosition;
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;

    case WM_LBUTTONUP:
        isDragging = false;
        ReleaseCapture();
        SetCursor(LoadCursorW(nullptr, IDC_ARROW));
        return 0;

    case WM_CAPTURECHANGED:
        isDragging = false;
        return 0;

    case WM_MOUSEWHEEL: {
        const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        camera.Zoom(-static_cast<double>(delta) / WHEEL_DELTA * 25.0);
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    }

    case WM_KEYDOWN:
        switch (wParam) {
            case '1': currentShape = &cube; break;
            case '2': currentShape = &pyramid; break;
        case '3': currentShape = &octahedron; break;
        case '4': currentShape = &sphere; break;
            case VK_LEFT: camera.Rotate(0.0, -0.05); break;
            case VK_RIGHT: camera.Rotate(0.0, 0.05); break;
            case VK_UP: camera.Rotate(-0.05, 0.0); break;
            case VK_DOWN: camera.Rotate(0.05, 0.0); break;
            case VK_ADD:
            case VK_OEM_PLUS: camera.Zoom(-20.0); break;
            case VK_SUBTRACT:
            case VK_OEM_MINUS: camera.Zoom(20.0); break;
            default: return 0;
        }
        
        InvalidateRect(window, nullptr, FALSE);
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC hdc = BeginPaint(window, &paint);
        RECT client;
        
        GetClientRect(window, &client);
        
        const int width = client.right - client.left;
        const int height = client.bottom - client.top;

        HDC bufferDC = CreateCompatibleDC(hdc);
        HBITMAP bufferBitmap = CreateCompatibleBitmap(hdc, width, height);
        HGDIOBJ oldBitmap = SelectObject(bufferDC, bufferBitmap);
        
        FillRect(bufferDC, &client, GetSysColorBrush(COLOR_WINDOW));
        if (camera.IsAbove(-175.0)) {
            groundPlane.Draw(bufferDC, width / 2, height / 2, camera);
            currentShape->Draw(bufferDC, width / 2, height / 2, camera);
        } else {
            currentShape->Draw(bufferDC, width / 2, height / 2, camera);
            groundPlane.Draw(bufferDC, width / 2, height / 2, camera);
        }
        BitBlt(hdc, 0, 0, width, height, bufferDC, 0, 0, SRCCOPY);
        
        SelectObject(bufferDC, oldBitmap);
        DeleteObject(bufferBitmap);
        DeleteDC(bufferDC);

        EndPaint(window, &paint);
        return 0;
    }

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







