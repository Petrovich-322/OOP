#define NOMINMAX
#include <windows.h>
#include "shapes.h"

Cube cube;
Pyramid pyramid;
Shape3D* currentShape = &cube;

LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_KEYDOWN:
        switch (wParam) {
            case '1': 
                currentShape = &cube; 
                break;
            case '2': 
                currentShape = &pyramid; 
                break;
            
            case VK_LEFT: 
                currentShape->Rotate(0.0, -0.05); 
                break;
            case VK_RIGHT: 
                currentShape->Rotate(0.0, 0.05); 
                break;
            case VK_UP: 
                currentShape->Rotate(-0.05, 0.0); 
                break;
            case VK_DOWN: 
                currentShape->Rotate(0.05, 0.0); 
                break;
            
            case VK_ADD:
                case VK_OEM_PLUS: 
                    currentShape->Zoom(-20.0); 
                    break;
                case VK_SUBTRACT:
                    case VK_OEM_MINUS: currentShape->Zoom(20.0); 
                    break;
            
            default: return 0;
        }
        
        InvalidateRect(window, nullptr, TRUE);
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC hdc = BeginPaint(window, &paint);
        RECT client;
        GetClientRect(window, &client);
        
        currentShape->Draw(hdc, (client.right - client.left) / 2, (client.bottom - client.top) / 2);
        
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
        windowClass.lpszClassName, L"3D Рендер — 1: куб, 2: піраміда",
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

