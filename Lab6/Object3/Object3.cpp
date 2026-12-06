// Object3.cpp : читає вектор з Clipboard, сортує його та показує результат
#include <windows.h>
#include <vector>
#include <algorithm>
#include <cwchar>
#include "protocol.h"
#include "vector_view.h"

static std::vector<double> data;

// Читання тексту з Clipboard і розбір чисел
static bool ReadClipboard(HWND hWnd)
{
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT) || !OpenClipboard(hWnd)) return false;
    data.clear();
    HANDLE hMem = GetClipboardData(CF_UNICODETEXT);
    if (hMem)
    {
        const wchar_t* text = (const wchar_t*)GlobalLock(hMem);
        const wchar_t* p = text;
        wchar_t* end = nullptr;
        for (;;)
        {
            double v = wcstod(p, &end);
            if (end == p) break;
            data.push_back(v);
            p = end;
        }
        GlobalUnlock(hMem);
    }
    CloseClipboard();
    return !data.empty();
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == MsgReadClipboard())
    {
        if (ReadClipboard(hWnd))
        {
            std::sort(data.begin(), data.end());
            InvalidateRect(hWnd, NULL, TRUE);
            PostMessage((HWND)wParam, MsgDone(), (WPARAM)data.size(), 0);
        }
        return 0;
    }
    switch (message)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        wchar_t header[96];
        swprintf(header, 96, L"Відсортований за зростанням вектор, n = %d", (int)data.size());
        PaintVector(hWnd, hdc, data, data.empty() ? L"Очікування даних з Clipboard..." : header);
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
    if (HWND hExisting = FindWindow(OBJECT3_CLASS, NULL))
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
    wcex.lpszClassName = OBJECT3_CLASS;
    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(OBJECT3_CLASS, L"Object3 - сортування вектора", WS_OVERLAPPEDWINDOW,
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
