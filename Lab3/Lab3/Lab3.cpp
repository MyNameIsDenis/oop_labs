// Lab3.cpp : головний файл графічного редактора з панеллю інструментів (лабораторна робота №3)
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include "resource.h"
#include "shape_objects_editor.h"
#include "toolbar.h"

#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab3MainWindow";
static const wchar_t szTitle[] = L"Лабораторна робота №3";

static ShapeObjectsEditor editor;
static Toolbar toolbar;

// Кнопки дублюють пункти меню "Об'єкти" і мають ті самі ідентифікатори команд
static const ToolButton toolButtons[] = {
    { IDM_POINT,   L"Крапка" },
    { IDM_LINE,    L"Лінія" },
    { IDM_RECT,    L"Прямокутник" },
    { IDM_ELLIPSE, L"Еліпс" },
};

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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB3);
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
        toolbar.OnCreate(hWnd, hInst, IDC_TOOLBAR, IDB_TOOLBAR, toolButtons, 4);
        break;
    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;
    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;
    case WM_LBUTTONDOWN:
        editor.OnLBdown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_LBUTTONUP:
        editor.OnLBup(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_PAINT:
        editor.OnPaint(hWnd);
        break;
    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        switch (id)
        {
        case IDM_POINT:   editor.StartPointEditor(hWnd); toolbar.OnToolSelect(id); break;
        case IDM_LINE:    editor.StartLineEditor(hWnd); toolbar.OnToolSelect(id); break;
        case IDM_RECT:    editor.StartRectEditor(hWnd); toolbar.OnToolSelect(id); break;
        case IDM_ELLIPSE: editor.StartEllipseEditor(hWnd); toolbar.OnToolSelect(id); break;
        case IDM_ABOUT:
            MessageBox(hWnd, L"Графічний редактор, лабораторна робота №3\nДубчак Д. О., ІМ-51, Ж = 15",
                L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT: DestroyWindow(hWnd); break;
        default: return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }
    case WM_DESTROY:
        toolbar.OnDestroy();
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
