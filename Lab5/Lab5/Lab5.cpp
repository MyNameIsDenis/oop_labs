// Lab5.cpp : графічний редактор з вікном таблиці та записом у файл (лабораторна робота №5)
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <string>
#include "resource.h"
#include "my_editor.h"
#include "line_oo_shape.h"
#include "cube_shape.h"
#include "toolbar.h"
#include "my_table.h"

#pragma comment(lib, "comdlg32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

static HINSTANCE hInst;
static HWND hMainWnd;
static const wchar_t szWindowClass[] = L"Lab5MainWindow";
static const wchar_t szTitle[] = L"Лабораторна робота №5";

static Toolbar toolbar;
static MyTable table;

static const ToolButton toolButtons[] = {
    { IDM_POINT,   L"Крапка" },
    { IDM_LINE,    L"Лінія" },
    { IDM_RECT,    L"Прямокутник" },
    { IDM_ELLIPSE, L"Еліпс" },
    { IDM_LINEOO,  L"Лінія з кружечками" },
    { IDM_CUBE,    L"Куб" },
};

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

// Перезаповнення таблиці поточним вмістом редактора
static void RefreshTable()
{
    MyEditor& ed = MyEditor::getInstance();
    table.Clear();
    for (int i = 0; i < ed.Count(); i++)
    {
        long x1, y1, x2, y2;
        ed.Get(i)->GetCoords(x1, y1, x2, y2);
        table.AddRow(ed.Get(i)->Name(), x1, y1, x2, y2);
    }
}

// Зв'язок між редактором і таблицею налаштовує головний файл
static void ConnectTable(HWND hWnd)
{
    table.Create(hInst, hWnd);
    MyEditor::getInstance().onChanged = [hWnd]() {
        RefreshTable();
        InvalidateRect(hWnd, NULL, TRUE);
    };
    table.onSelect = [hWnd](int row) {
        MyEditor::getInstance().Select(row);
        InvalidateRect(hWnd, NULL, TRUE);
    };
    table.onDelete = [](int row) {
        MyEditor::getInstance().Remove(row);
    };
}

static bool AskFileName(HWND hWnd, bool save, wchar_t* path, int len)
{
    OPENFILENAME ofn = { sizeof(ofn) };
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"Текстові файли (*.txt)\0*.txt\0Усі файли\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = len;
    ofn.lpstrDefExt = L"txt";
    if (save)
    {
        ofn.Flags = OFN_OVERWRITEPROMPT;
        return GetSaveFileName(&ofn) != FALSE;
    }
    ofn.Flags = OFN_FILEMUSTEXIST;
    return GetOpenFileName(&ofn) != FALSE;
}

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    hInst = hInstance;
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(nullptr, IDC_CROSS);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB5);
    wcex.lpszClassName = szWindowClass;
    RegisterClassExW(&wcex);

    hMainWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 800, 600, nullptr, nullptr, hInstance, nullptr);
    if (!hMainWnd) return FALSE;
    ShowWindow(hMainWnd, nCmdShow);
    UpdateWindow(hMainWnd);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (table.IsDialogMessage(&msg)) continue;   // клавіатура немодального діалогу
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    MyEditor::destroyInstance();
    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    MyEditor& ed = MyEditor::getInstance();
    switch (message)
    {
    case WM_CREATE:
        toolbar.OnCreate(hWnd, hInst, IDC_TOOLBAR, IDB_TOOLBAR, toolButtons, 6);
        ConnectTable(hWnd);
        break;
    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;
    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;
    case WM_INITMENUPOPUP:
        CheckMenuItem((HMENU)wParam, IDM_TABLE, MF_BYCOMMAND | (table.IsVisible() ? MF_CHECKED : MF_UNCHECKED));
        break;
    case WM_LBUTTONDOWN:
        ed.OnLBdown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_LBUTTONUP:
        ed.OnLBup(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_MOUSEMOVE:
        ed.OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        break;
    case WM_PAINT:
        ed.OnPaint(hWnd);
        break;
    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        if (Shape* sample = CreateSample(id))
        {
            std::wstring title = std::wstring(szTitle) + L" - " + sample->Name();
            SetWindowText(hWnd, title.c_str());
            ed.Start(sample);
            toolbar.OnToolSelect(id);
            break;
        }
        switch (id)
        {
        case IDM_TABLE:
            table.Show(!table.IsVisible());
            break;
        case IDM_SAVE:
        {
            wchar_t path[MAX_PATH] = L"shapes.txt";
            if (AskFileName(hWnd, true, path, MAX_PATH) && !ed.Save(path))
                MessageBox(hWnd, L"Не вдалося записати файл", szTitle, MB_OK | MB_ICONERROR);
            break;
        }
        case IDM_OPEN:
        {
            wchar_t path[MAX_PATH] = L"";
            if (AskFileName(hWnd, false, path, MAX_PATH) && !ed.Load(path))
                MessageBox(hWnd, L"Не вдалося прочитати файл", szTitle, MB_OK | MB_ICONERROR);
            break;
        }
        case IDM_ABOUT:
            MessageBox(hWnd, L"Графічний редактор, лабораторна робота №5\nДубчак Д. О., ІМ-51, варіант 14",
                L"Про програму", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT: DestroyWindow(hWnd); break;
        default: return DefWindowProc(hWnd, message, wParam, lParam);
        }
        break;
    }
    case WM_DESTROY:
        table.Destroy();            // вікно таблиці закривається разом з програмою
        toolbar.OnDestroy();
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
