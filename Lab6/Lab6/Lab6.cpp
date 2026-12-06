// Lab6.cpp : програма-менеджер, яка керує програмами Object2 та Object3
#include <windows.h>
#include <string>
#include <vector>
#include <cwchar>
#include "resource.h"
#include "protocol.h"
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

static HINSTANCE hInst;
static const wchar_t szWindowClass[] = L"Lab6MainWindow";
static const wchar_t szTitle[] = L"Lab6 - менеджер";

static VectorParams params = { 20, -50.0, 50.0 };
static std::vector<std::wstring> logLines;     // журнал обміну повідомленнями

static void Log(HWND hWnd, const std::wstring& line)
{
    logLines.push_back(line);
    if (logLines.size() > 14) logLines.erase(logLines.begin());
    InvalidateRect(hWnd, NULL, TRUE);
    UpdateWindow(hWnd);
}

// ---------- вікно діалогу параметрів ----------
static bool ReadDouble(HWND hDlg, int id, double& value)
{
    wchar_t buf[64];
    GetDlgItemText(hDlg, id, buf, 64);
    wchar_t* end = nullptr;
    value = wcstod(buf, &end);
    return end != buf && *end == 0;
}

static INT_PTR CALLBACK ParamsDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        wchar_t buf[64];
        SetDlgItemInt(hDlg, IDC_EDIT_N, params.n, TRUE);
        swprintf(buf, 64, L"%g", params.min); SetDlgItemText(hDlg, IDC_EDIT_MIN, buf);
        swprintf(buf, 64, L"%g", params.max); SetDlgItemText(hDlg, IDC_EDIT_MAX, buf);
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            BOOL ok;
            int n = (int)GetDlgItemInt(hDlg, IDC_EDIT_N, &ok, TRUE);
            double mn, mx;
            if (!ok || n < 1 || n > 60 || !ReadDouble(hDlg, IDC_EDIT_MIN, mn) ||
                !ReadDouble(hDlg, IDC_EDIT_MAX, mx) || mn >= mx)
            {
                MessageBox(hDlg, L"Потрібно: 1 <= n <= 60 і Min < Max", L"Помилка вводу", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            params = { n, mn, mx };
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// ---------- пошук і запуск програм-компонентів ----------
static std::wstring ExeDir()
{
    wchar_t path[MAX_PATH];
    GetModuleFileName(NULL, path, MAX_PATH);
    std::wstring s(path);
    return s.substr(0, s.find_last_of(L"\\/") + 1);
}

// Знаходить вікно програми; якщо програму ще не запущено, запускає її
static HWND FindOrRun(HWND hWnd, const wchar_t* className, const wchar_t* exeName)
{
    HWND hTarget = FindWindow(className, NULL);
    if (hTarget)
    {
        Log(hWnd, std::wstring(exeName) + L": вже запущено, знайдено вікно");
        return hTarget;
    }
    std::wstring cmd = ExeDir() + exeName;
    STARTUPINFO si = { sizeof(si) };
    PROCESS_INFORMATION pi = {};
    if (!CreateProcess(cmd.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
    {
        Log(hWnd, std::wstring(exeName) + L": не вдалося запустити");
        return NULL;
    }
    WaitForInputIdle(pi.hProcess, 5000);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    for (int i = 0; i < 50 && !hTarget; i++)
    {
        hTarget = FindWindow(className, NULL);
        if (!hTarget) Sleep(100);
    }
    Log(hWnd, std::wstring(exeName) + (hTarget ? L": запущено" : L": вікно не знайдено"));
    return hTarget;
}

// Видима рамка вікна (у Windows 10/11 GetWindowRect враховує ще й невидимі межі)
static RECT VisibleRect(HWND h)
{
    RECT r;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r))))
        GetWindowRect(h, &r);
    return r;
}

// Переміщення вікна так, щоб його видима рамка займала задану область
static void PlaceVisible(HWND h, int x, int y, int w, int hgt)
{
    ShowWindow(h, SW_SHOWNOACTIVATE);
    RECT full, vis = VisibleRect(h);
    GetWindowRect(h, &full);
    int dl = vis.left - full.left, dt = vis.top - full.top;
    int dr = full.right - vis.right, db = full.bottom - vis.bottom;
    SetWindowPos(h, HWND_TOP, x - dl, y - dt, w + dl + dr, hgt + dt + db, SWP_NOACTIVATE);
}

// Розташування вікон так, щоб усі результати було видно:
// Object2 і Object3 одне над одним праворуч від менеджера
static void ArrangeWindows(HWND hWnd, HWND hObj2, HWND hObj3)
{
    RECT wa;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &wa, 0);
    RECT r = VisibleRect(hWnd);
    int w = 560, h = (r.bottom - r.top) / 2;
    int x = r.right;
    if (x + w > wa.right) x = wa.right - w;
    PlaceVisible(hObj2, x, r.top, w, h);
    PlaceVisible(hObj3, x, r.top + h, w, r.bottom - r.top - h);
}

// Крок 1: запуск компонентів і передавання параметрів у Object2
static void RunWork(HWND hWnd)
{
    if (DialogBox(hInst, MAKEINTRESOURCE(IDD_PARAMS), hWnd, ParamsDlgProc) != IDOK) return;
    logLines.clear();
    wchar_t buf[128];
    swprintf(buf, 128, L"Параметри: n = %d, Min = %g, Max = %g", params.n, params.min, params.max);
    Log(hWnd, buf);

    HWND hObj2 = FindOrRun(hWnd, OBJECT2_CLASS, OBJECT2_EXE);
    HWND hObj3 = FindOrRun(hWnd, OBJECT3_CLASS, OBJECT3_EXE);
    if (!hObj2 || !hObj3) return;
    ArrangeWindows(hWnd, hObj2, hObj3);

    COPYDATASTRUCT cds;
    cds.dwData = COPYDATA_PARAMS;
    cds.cbData = sizeof(VectorParams);
    cds.lpData = &params;
    Log(hWnd, L"-> Object2: WM_COPYDATA з параметрами");
    SendMessage(hObj2, WM_COPYDATA, (WPARAM)hWnd, (LPARAM)&cds);
}

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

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
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB6);
    wcex.lpszClassName = szWindowClass;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        40, 40, 460, 640, nullptr, nullptr, hInstance, nullptr);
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
    // Крок 2: Object2 повідомив, що дані в Clipboard, тож командуємо Object3
    if (message == MsgDataReady())
    {
        wchar_t buf[96];
        swprintf(buf, 96, L"<- Object2: дані (%d чисел) записано в Clipboard", (int)wParam);
        Log(hWnd, buf);
        HWND hObj3 = FindWindow(OBJECT3_CLASS, NULL);
        if (hObj3)
        {
            Log(hWnd, L"-> Object3: прочитати Clipboard");
            PostMessage(hObj3, MsgReadClipboard(), (WPARAM)hWnd, 0);
        }
        return 0;
    }
    // Крок 3: Object3 завершив обробку
    if (message == MsgDone())
    {
        Log(hWnd, L"<- Object3: масив відсортовано і показано");
        return 0;
    }

    switch (message)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDM_RUN: RunWork(hWnd); break;
        case IDM_ABOUT:
            MessageBox(hWnd, L"Лабораторна робота №6, варіант 2\nДубчак Д. О., ІМ-51",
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
        HFONT font = CreateFont(17, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
            CLEARTYPE_QUALITY, 0, L"Segoe UI");
        HGDIOBJ old = SelectObject(hdc, font);
        SetBkMode(hdc, TRANSPARENT);
        const wchar_t* hint = L"Меню \"Робота\" -> \"Виконати...\"";
        TextOut(hdc, 12, 10, hint, (int)wcslen(hint));
        int y = 40;
        for (const auto& line : logLines)
        {
            TextOut(hdc, 12, y, line.c_str(), (int)line.size());
            y += 22;
        }
        SelectObject(hdc, old);
        DeleteObject(font);
        EndPaint(hWnd, &ps);
        break;
    }
    case WM_DESTROY:
    {
        // Разом з менеджером завершуються й програми-компоненти
        HWND h2 = FindWindow(OBJECT2_CLASS, NULL);
        HWND h3 = FindWindow(OBJECT3_CLASS, NULL);
        if (h2) PostMessage(h2, WM_CLOSE, 0, 0);
        if (h3) PostMessage(h3, WM_CLOSE, 0, 0);
        PostQuitMessage(0);
        break;
    }
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
