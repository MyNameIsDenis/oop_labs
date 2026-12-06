// Lab1.cpp : головний файл програми лабораторної роботи №1
#include <windows.h>
#include <string>
#include "resource.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab1MainWindow";
static const wchar_t szTitle[] = L"Лабораторна робота №1";

// Те, що відображається у головному вікні
static std::wstring work1Text = L"Робота1: ще не виконувалась";
static std::wstring work2Text = L"Робота2: ще не виконувалась";

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Робота1 (В1 = 2): перехід між двома діалогами.
// Модулі не знають один про одного, послідовність кроків задає головний файл.
static void Work1(HWND hWnd)
{
    int step = 1;
    for (;;)
    {
        if (step == 1)
        {
            if (Func_MOD1(hInst, hWnd) == MOD1_NEXT) step = 2;
            else { work1Text = L"Робота1: скасовано у першому вікні"; break; }
        }
        else
        {
            int res = Func_MOD2(hInst, hWnd);
            if (res == MOD2_BACK) step = 1;
            else if (res == MOD2_OK) { work1Text = L"Робота1: діалог завершено кнопкою [Так]"; break; }
            else { work1Text = L"Робота1: скасовано у другому вікні"; break; }
        }
    }
    InvalidateRect(hWnd, nullptr, TRUE);
}

// Робота2 (В2 = 3): вибір групи у списку
static void Work2(HWND hWnd)
{
    wchar_t group[64] = { 0 };
    if (Func_MOD3(hInst, hWnd, group, 64))
        work2Text = std::wstring(L"Робота2: вибрано групу ") + group;
    else
        work2Text = L"Робота2: вибір скасовано";
    InvalidateRect(hWnd, nullptr, TRUE);
}

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    hInst = hInstance;

    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB1);
    wcex.lpszClassName = szWindowClass;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 560, 300, nullptr, nullptr, hInstance, nullptr);
    if (!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    // Цикл очікування повідомлень головного вікна
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_WORK1: Work1(hWnd); break;
        case IDM_WORK2: Work2(hWnd); break;
        case IDM_ABOUT:
            MessageBox(hWnd, L"Лабораторна робота №1\nДубчак Д. О., ІМ-51, варіант 14",
                L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT: DestroyWindow(hWnd); break;
        default: return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        HFONT hFont = CreateFont(22, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
            0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        HFONT hOld = (HFONT)SelectObject(hdc, hFont);
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, 20, 20, work1Text.c_str(), (int)work1Text.size());
        TextOut(hdc, 20, 56, work2Text.c_str(), (int)work2Text.size());
        SelectObject(hdc, hOld);
        DeleteObject(hFont);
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
