// Lab4.cpp : головний файл графічного редактора (лабораторна робота №4)
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <string>
#include "resource.h"
#include "my_editor.h"
#include "line_oo_shape.h"
#include "cube_shape.h"
#include "toolbar.h"

#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab4MainWindow";
static const wchar_t szTitle[] = L"Лабораторна робота №4";

// Ж = 14 (парний): динамічний об'єкт класу MyEditor
static MyEditor* ped = nullptr;
static Toolbar toolbar;

static const ToolButton toolButtons[] = {
    { IDM_POINT,   L"Крапка" },
    { IDM_LINE,    L"Лінія" },
    { IDM_RECT,    L"Прямокутник" },
    { IDM_ELLIPSE, L"Еліпс" },
    { IDM_LINEOO,  L"Лінія з кружечками" },
    { IDM_CUBE,    L"Куб" },
};

// Зразок форми для пункту меню (кнопки)
static Shape* CreateSample(int id)
{
    switch (id)
    {
    case IDM_POINT:   return new PointShape;
    case IDM_LINE:    return new LineShape;
    case IDM_RECT:    return new RectShape;
    case IDM_ELLIPSE: return new EllipseShape;
    case IDM_LINEOO:  return new LineOOShape;
    case IDM_CUBE:    return new CubeShape;
    }
    return nullptr;
}

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    hInst = hInstance;
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(nullptr, IDC_CROSS);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB4);
    wcex.lpszClassName = szWindowClass;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 800, 600, nullptr, nullptr, hInstance, nullptr);
    if (!hWnd) return FALSE;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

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
    case WM_CREATE:
        ped = new MyEditor;
        toolbar.OnCreate(hWnd, hInst, IDC_TOOLBAR, IDB_TOOLBAR, toolButtons, 6);
        break;
    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;
    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;
    case WM_LBUTTONDOWN:
        ped->OnLBdown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_LBUTTONUP:
        ped->OnLBup(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_MOUSEMOVE:
        ped->OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_PAINT:
        ped->OnPaint(hWnd);
        break;
    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        if (Shape* sample = CreateSample(id))
        {
            std::wstring title = std::wstring(szTitle) + L" - " + sample->Name();
            SetWindowText(hWnd, title.c_str());
            ped->Start(sample);
            toolbar.OnToolSelect(id);
            break;
        }
        switch (id)
        {
        case IDM_ABOUT:
            MessageBox(hWnd, L"Графічний редактор, лабораторна робота №4\nДубчак Д. О., ІМ-51, варіант 14",
                L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT: DestroyWindow(hWnd); break;
        default: return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }
    case WM_DESTROY:
        delete ped;
        ped = nullptr;
        toolbar.OnDestroy();
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
