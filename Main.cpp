#include <stdlib.h>
#include <windows.h>
#include <tchar.h>
#include <string.h>

static TCHAR szWindowClass[] = _T("DesktopApp");
static TCHAR szTitle[] = _T("Windows Desktop Guided Tour Application");

HINSTANCE hInst;

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR LpCmdLine, int nCmdShow)
{
    WNDCLASSEX pencere;
    ZeroMemory(&pencere, sizeof(pencere));

    pencere.cbSize = sizeof(WNDCLASSEX);
    pencere.style = CS_HREDRAW | CS_VREDRAW;
    pencere.hInstance = hInstance;
    pencere.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    pencere.lpszClassName = szWindowClass;
    pencere.lpszMenuName = NULL;
    pencere.cbClsExtra = 0;
    pencere.cbWndExtra = 0;
    pencere.lpfnWndProc = WndProc;
    pencere.hCursor = LoadCursor(NULL, IDC_ARROW);
    pencere.hIcon = LoadIcon(NULL, IDI_APPLICATION);      // düzeltme
    pencere.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassEx(&pencere))
    {
        MessageBox(NULL, _T("definition was not found."), _T("Metehan"), NULL);
        return 1;
    }

    hInst = hInstance;

    HWND hWnd = CreateWindowEx(
        0,
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        500, 100,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (!hWnd)
    {
        MessageBox(NULL, _T("Definition was not found."), _T("Metehan"), NULL);
        return 1;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    PAINTSTRUCT ps;
    HDC hdc;
    TCHAR greeting[] = _T("Metehan Adamdýr");

    switch (message)
    {
    case WM_PAINT:
        hdc = BeginPaint(hWnd, &ps);
        TextOut(hdc, 5, 5, greeting, (int)_tcslen(greeting));
        Rectangle(hdc, 50, 50, 100, 100);
        EndPaint(hWnd, &ps);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wparam, lparam);
    }
    return 0;
}
