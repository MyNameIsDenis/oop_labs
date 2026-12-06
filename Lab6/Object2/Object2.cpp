// Object2.cpp : створює вектор n дробових чисел, показує його та записує в Clipboard
#include <windows.h>
#include <vector>
#include <string>
#include <random>
#include <cmath>
#include <cwchar>
#include "protocol.h"
#include "vector_view.h"

static std::vector<double> data;

// Генерація вектора за параметрами, отриманими від Lab6
static void Generate(const VectorParams& p)
{
    static std::mt19937 rng((unsigned)GetTickCount64());
    std::uniform_real_distribution<double> dist(p.min, p.max);
    data.clear();
    for (int i = 0; i < p.n; i++)
    {
        // округлення до трьох знаків: у Clipboard і на екрані однакові значення
        data.push_back(std::round(dist(rng) * 1000.0) / 1000.0);
    }
}

// Запис у Clipboard у текстовому форматі: одне число в рядку
static bool WriteClipboard(HWND hWnd)
{
    std::wstring text;
    wchar_t buf[64];
    for (double v : data)
    {
        swprintf(buf, 64, L"%.3f\r\n", v);
        text += buf;
    }
    if (!OpenClipboard(hWnd)) return false;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem)
    {
        memcpy(GlobalLock(hMem), text.c_str(), bytes);
        GlobalUnlock(hMem);
        SetClipboardData(CF_UNICODETEXT, hMem);     // пам'ять переходить у власність системи
    }
    CloseClipboard();
    return hMem != NULL;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COPYDATA:
    {
        COPYDATASTRUCT* cds = (COPYDATASTRUCT*)lParam;
        if (cds->dwData != COPYDATA_PARAMS || cds->cbData != sizeof(VectorParams)) return FALSE;
        VectorParams p = *(VectorParams*)cds->lpData;
        Generate(p);
        InvalidateRect(hWnd, NULL, TRUE);
        if (WriteClipboard(hWnd))
            PostMessage((HWND)wParam, MsgDataReady(), (WPARAM)data.size(), 0);   // відповідь менеджеру
        return TRUE;
    }
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        wchar_t header[96];
        swprintf(header, 96, L"Згенерований вектор, n = %d", (int)data.size());
        PaintVector(hWnd, hdc, data, data.empty() ? L"Очікування параметрів від Lab6..." : header);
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

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    if (HWND hExisting = FindWindow(OBJECT2_CLASS, NULL))      // лише одна копія
    {
        SetForegroundWindow(hExisting);
        return 0;
    }
    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = OBJECT2_CLASS;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(OBJECT2_CLASS, L"Object2 - генерація вектора", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 560, 300, nullptr, nullptr, hInstance, nullptr);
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
