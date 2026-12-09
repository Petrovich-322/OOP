#pragma once

#include <windows.h>

class VIEWER
{
    private:
        VIEWER() = default;
    public:
        static VIEWER& GetInstance();
        
        void onPaint(HWND hWnd);
        
        void onLButtonDown(HWND hWnd, WPARAM wParam, LPARAM lParam);
        void onMouseMove(HWND hWnd, WPARAM wParam, LPARAM lParam);
        void onLButtonUp(HWND hWnd, WPARAM wParam, LPARAM lParam);
        void onMouseWheel(HWND hWnd, WPARAM wParam, LPARAM lParam);
        void onKeyDown(HWND hWnd, WPARAM wParam, LPARAM lParam);

        void onCaptureChanged(HWND hWnd, WPARAM wParam, LPARAM lParam);
};