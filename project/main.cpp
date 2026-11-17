#include "windows.h"
#include "cmath"
#include "vector"

struct Vertex {
    double x, y, z;
};

struct Edge {
    int p1, p2;
};
const std::vector<Vertex> cubeVertices = {
    {-100, -100, -100}, { 100, -100, -100},
    { 100,  100, -100}, {-100,  100, -100},
    {-100, -100,  100}, { 100, -100,  100},
    { 100,  100,  100}, {-100,  100,  100}
};

const std::vector<Edge> cubeEdges = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0},
    {4, 5}, {5, 6}, {6, 7}, {7, 4},
    {0, 4}, {1, 5}, {2, 6}, {3, 7}
};

double angleX = 0.0;
double angleY = 0.0;
double distanceZ = 500.0;

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_KEYDOWN:
            switch (wParam) {
                case VK_LEFT: angleY -= 0.05; break;
                case VK_RIGHT: angleY += 0.05; break;
                case VK_UP: angleX -= 0.05; break;
                case VK_DOWN: angleX += 0.05; break;
                
                case VK_ADD:   
                    case VK_OEM_PLUS: distanceZ -= 20.0; break; 
                case VK_SUBTRACT: 
                    case VK_OEM_MINUS: distanceZ += 20.0; break;
            }
            InvalidateRect(hWnd, NULL, TRUE);
        break;
        case WM_PAINT: 
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);

            RECT rc;
            GetClientRect(hWnd, &rc);
            int cx = rc.right / 2;
            int cy = rc.bottom / 2;

            double cosX = cos(angleX), sinX = sin(angleX);
            double cosY = cos(angleY), sinY = sin(angleY);

            std::vector <POINT> projectedPoints(cubeVertices.size());

            for(size_t i = 0; i < cubeVertices.size(); i++) {
                double x = cubeVertices[i].x;
                double y = cubeVertices[i].y;
                double z = cubeVertices[i].z;

                double x1 = x * cosY + z * sinY;
                double y1 = y;
                double z1 = -x * sinY + z * cosY;

                double x2 = x1;
                double y2 = y1 * cosX - z1 * sinX;
                double z2 = y1 * sinX + z1 * cosX;

                double currentZ = z2 + distanceZ;
                if (currentZ < 1.0) currentZ = 1.0;

                double fov = 400.0;
                projectedPoints[i].x = cx + (int)(x2 * fov / currentZ);
                projectedPoints[i].y = cy + (int)(y2 * fov / currentZ);
            }

            HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 102, 204));
            HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);

            for (const auto& edge : cubeEdges) {
                POINT p1 = projectedPoints[edge.p1];
                POINT p2 = projectedPoints[edge.p2];

                MoveToEx(hdc, p1.x, p1.y, NULL);
                LineTo(hdc, p2.x, p2.y);
            }

            SelectObject(hdc, hOldPen);
            DeleteObject(hPen);
            
            EndPaint(hWnd, &ps);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    WNDCLASSEXW wcex = { sizeof(wcex) };
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = L"3DRendererClass";
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(
        L"3DRendererClass", 
        L"3D Рендер", 
        WS_OVERLAPPEDWINDOW,
        100, 100, 800, 600, 
        NULL, NULL, hInstance, NULL
    );

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}