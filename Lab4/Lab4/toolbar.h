#pragma once
#include <windows.h>
#include <commctrl.h>

// Опис однієї кнопки панелі інструментів
struct ToolButton
{
    int commandId;          // той самий ідентифікатор, що й у пункту меню
    const wchar_t* tip;     // текст підказки
};

// Панель інструментів з кнопками вибору типу об'єкта та підказками
class Toolbar
{
    HWND hwndToolBar = nullptr;
    HIMAGELIST hImages = nullptr;
    const ToolButton* buttons = nullptr;
    int count = 0;
public:
    void OnCreate(HWND hWnd, HINSTANCE hInst, int toolbarId, int bitmapId,
                  const ToolButton* list, int n);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnToolSelect(int commandId);     // натиснутий стан кнопки поточного типу
    void OnDestroy();
};
