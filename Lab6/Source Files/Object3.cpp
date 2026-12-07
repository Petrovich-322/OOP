#include "framework.h"
#include "resource.h"
#include <string>
#include <commctrl.h>
#include <vector>
#include <sstream>
#include <cmath>

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];

HWND hList = nullptr;

std::vector<double> ReadDataFromClipboard();

std::vector<double> data;


LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    hInst = hInstance;
    data = ReadDataFromClipboard();

    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    LoadStringW(hInstance, IDS_OBJECT3_TITLE, szTitle, MAX_LOADSTRING);
    WNDCLASSEXW wcex = { sizeof(wcex) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"Object3";
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"Object3", 
        szTitle, 
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 
        0, 600, 400, NULL, 
        NULL, hInstance, NULL
    );
    if (!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

std::vector<double> ReadDataFromClipboard()
{
    std::vector<double> data;

    for(int i=0; i<10; i++){
        if (OpenClipboard(nullptr))
        {
            HANDLE hMem = GetClipboardData(CF_UNICODETEXT);
            if (hMem != nullptr)
            {
                wchar_t* pText = (wchar_t*)GlobalLock(hMem);
                if (pText != nullptr)
                {
                    std::wstring text(pText);
                    GlobalUnlock(hMem); 

                    std::wstringstream wss(text);
                    std::wstring line;
                    while (std::getline(wss, line, L'\n'))
                    {
                        if (!line.empty())
                        {
                            try {
                                data.push_back(std::stod(line));
                            }
                            catch (...) {}
                        }
                    }
                }
            }
            CloseClipboard();
            return data;
        } else {
            Sleep(10);
        }
    }

    return data;
}

void DrawData(HDC hdc, RECT& rect, const std::vector<double>& data)
{
    if(data.empty()) return;

    int margin = 50;
    int width = (rect.right - rect.left) - 2 * margin;
    int height = (rect.bottom - rect.top) - 2 * margin;

    double minY = 0.0;
    double maxY = 0.0;
    for (double val : data) {
        if (val < minY) minY = val;
        if (val > maxY) maxY = val;
    }
    if (minY == maxY) maxY = 1.0;

    HPEN hPenAxis = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPenAxis);

    MoveToEx(hdc, margin, margin, nullptr);
    LineTo(hdc, margin, rect.bottom - margin);

    MoveToEx(hdc, margin, rect.bottom - margin, nullptr);
    LineTo(hdc, rect.right - margin, rect.bottom - margin);

    SelectObject(hdc, hOldPen);
    DeleteObject(hPenAxis);

    int zeroY = (rect.bottom - margin) - (int)((0.0 - minY) / (maxY - minY) * height);
    HPEN hPenZero = CreatePen(PS_DASH, 1, RGB(220, 70, 70));
    hOldPen = (HPEN)SelectObject(hdc, hPenZero);
    MoveToEx(hdc, margin, zeroY, nullptr);
    LineTo(hdc, rect.right - margin, zeroY);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPenZero);

    size_t n = data.size();
    
    HPEN hPenGraph = CreatePen(PS_SOLID, 2, RGB(0, 120, 215));
    SelectObject(hdc, hPenGraph);

    for (size_t i = 0; i < n; ++i)
    {
        double xNorm = n > 1 ? (double)i / (n - 1) : 0.5;
        double yNorm = (data[i] - minY) / (maxY - minY);

        int screenX = margin + (int)(xNorm * width);
        int screenY = (rect.bottom - margin) - (int)(yNorm * height);

        Ellipse(hdc, screenX - 3, screenY - 3, screenX + 3, screenY + 3);

        if (i == 0) {
            MoveToEx(hdc, screenX, screenY, nullptr);
        } else {
            LineTo(hdc, screenX, screenY);
        }
    }

    SelectObject(hdc, hOldPen);
    DeleteObject(hPenGraph);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_CREATE:
            break;
        case WM_COPYDATA:
        {
            COPYDATASTRUCT* pcds = (COPYDATASTRUCT*)lParam;
                if (pcds->dwData == 2)
                {
                    data = ReadDataFromClipboard();
                    InvalidateRect(hWnd, nullptr, TRUE);
                }
                return TRUE;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            RECT rect;
            GetClientRect(hWnd, &rect);

            DrawData(hdc, rect, data);

            EndPaint(hWnd, &ps);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
