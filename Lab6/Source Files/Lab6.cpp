#include "framework.h"
#include "resource.h"
#include <string>

HINSTANCE hInst;
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

WCHAR szTitle[MAX_LOADSTRING];

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    hInst = hInstance;

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);

    WNDCLASSEXW wcex = { sizeof(wcex) };
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"Lab6";
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"Lab6", 
        L"Lab6", 
        WS_OVERLAPPEDWINDOW,
        100, 100, 800, 600, 
        NULL, NULL, hInstance, NULL
    );

    if(!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

void LaunchProcesses(const wchar_t processName[]) {
    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    CreateProcess(processName, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void SendDataToObject(HWND hWndTarget, const std::wstring& data, int id) {
    COPYDATASTRUCT cds;
    
    if (!IsWindow(hWndTarget)) 
    {
        return;
    }
    
    cds.dwData = id;
    cds.cbData = (data.size() + 1) * sizeof(wchar_t);
    cds.lpData = (void*)data.c_str();

    SendMessage(hWndTarget, WM_COPYDATA, (WPARAM)NULL, (LPARAM)&cds);
}

INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    double n = 10, min = -5.0, max = 5.0;

    switch (message) {  
        case WM_INITDIALOG:
            SetDlgItemText(hDlg, IDC_EDIT_N, _T("10"));
            SetDlgItemText(hDlg, IDC_EDIT_MIN, _T("-10"));
            SetDlgItemText(hDlg, IDC_EDIT_MAX, _T("10"));
            return TRUE;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_OK) {
                HANDLE hClipboardReadyEvent = CreateEventW(NULL, TRUE, FALSE, L"Local\\Object2ClipboardReadyEvent");
                ResetEvent(hClipboardReadyEvent);

                TCHAR buf[32];
                
                GetDlgItemText(hDlg, IDC_EDIT_N, buf, 32); 
                n = _tstof(buf);
                
                GetDlgItemText(hDlg, IDC_EDIT_MIN, buf, 32); 
                min = _tstof(buf);
                
                GetDlgItemText(hDlg, IDC_EDIT_MAX, buf, 32); 
                max = _tstof(buf);

                EndDialog(hDlg, ID_BTN_OK);
                
                HWND hWndObject2 = FindWindow(NULL, L"Object2");
                HWND hWndObject3 = FindWindow(NULL, L"Object3");

                if (hWndObject2 != NULL) {
                    SendDataToObject(hWndObject2, 
                        std::to_wstring(n) + L"\n" + std::to_wstring(min) + L"\n" + std::to_wstring(max), 
                        1);
                }
                else 
                {
                    HANDLE hReadyEvent = CreateEventW(NULL, TRUE, FALSE, L"Local\\Object2ReadyEvent");
                    ResetEvent(hReadyEvent);
                    LaunchProcesses(L"Object2.exe");
                    DWORD waitResult = WaitForSingleObject(hReadyEvent, 1000);
                    CloseHandle(hReadyEvent);

                    if (waitResult == WAIT_OBJECT_0) {
                        hWndObject2 = FindWindow(NULL, L"Object2");
                        SendDataToObject(hWndObject2, 
                            std::to_wstring(n) + L"\n" + std::to_wstring(min) + L"\n" + std::to_wstring(max), 
                            1);
                    }
                }

                DWORD waitResult = WaitForSingleObject(hClipboardReadyEvent, 1000);
                CloseHandle(hClipboardReadyEvent);
                if(waitResult != WAIT_OBJECT_0) return FALSE;
                
                if(hWndObject3 == NULL) {
                    LaunchProcesses(L"Object3.exe");
                }
                else 
                {
                    SendDataToObject(hWndObject3, L"", 2);
                }
                return TRUE;
            }
            if (LOWORD(wParam) == ID_BTN_CANCEL) {
                EndDialog(hDlg, ID_BTN_CANCEL);
                return TRUE;
            }
            break;
        case WM_CLOSE:
            EndDialog(hDlg, 0);
            return TRUE;
        }
    return FALSE;
}

HWND hButton = NULL;
int btnWidth = 120;
int btnHeight = 35;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    RECT rect;
    GetClientRect(hWnd, &rect);
    
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    switch (message)
    {
        case WM_CREATE:
            hButton = CreateWindowEx(
                0, L"BUTTON", L"Start",
                WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                width/2 - btnWidth/2, height/2 - btnHeight/2, btnWidth, btnHeight,
                hWnd, (HMENU)IDM_START,
                (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE), NULL
            );
            break;
        case WM_SIZE: 
        {
            if (hButton != NULL) {
                int btnX = (width - btnWidth) / 2;
                int btnY = (height - btnHeight) / 2;

                MoveWindow(hButton, btnX, btnY, btnWidth, btnHeight, TRUE);
            }
            break;
        }
        case WM_COMMAND:
            {
                int wmId = LOWORD(wParam);
                switch (wmId)
                {
                    case IDM_START:
                        DialogBox(hInst, MAKEINTRESOURCE(IDD_PARAMS_DIALOG), hWnd, DlgProc);
                        break;
                    default:
                        return DefWindowProc(hWnd, message, wParam, lParam);
                }
            }
            break;
        case WM_DESTROY:
        {   
            HWND hWndObject2 = FindWindow(NULL, L"Object2");
            if(hWndObject2 != NULL) {
                SendMessage(hWndObject2, WM_CLOSE, 0, 0);
            }
            
            HWND hWndObject3 = FindWindow(NULL, L"Object3");
            if(hWndObject3 != NULL) {
                SendMessage(hWndObject3, WM_CLOSE, 0, 0);
            }
            
            PostQuitMessage(0);
        }
        break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
