#include "viewer.h"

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

VIEWER& VIEWER::GetInstance() {
    static VIEWER instance;
    return instance;
}

void VIEWER::onKeyDown(HWND hWnd, WPARAM wParam, LPARAM lParam) {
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

        default: return;
    }

    InvalidateRect(hWnd, nullptr, FALSE);
}

void VIEWER::onLButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    isDragging = true;
    previousMousePosition = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
    
    SetCapture(hWnd);
    SetCursor(LoadCursorW(nullptr, IDC_SIZEALL));
}

void VIEWER::onMouseMove(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    if (isDragging) {
        const POINT currentPosition{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        const int deltaX = currentPosition.x - previousMousePosition.x;
        const int deltaY = currentPosition.y - previousMousePosition.y;
        
        camera.Rotate(-deltaY * 0.01, -deltaX * 0.01);
        previousMousePosition = currentPosition;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

void VIEWER::onLButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    isDragging = false;
    ReleaseCapture();
    SetCursor(LoadCursorW(nullptr, IDC_ARROW));
}

void VIEWER::onCaptureChanged(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    isDragging = false;
}

void VIEWER::onPaint(HWND hWnd) {
    PAINTSTRUCT paint;
    HDC hdc = BeginPaint(hWnd, &paint);
    RECT client;
    
    GetClientRect(hWnd, &client);
    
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

    EndPaint(hWnd, &paint);
}

void VIEWER::onMouseWheel(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    camera.Zoom(-delta / WHEEL_DELTA * 25.0);
    InvalidateRect(hWnd, nullptr, FALSE);
}

