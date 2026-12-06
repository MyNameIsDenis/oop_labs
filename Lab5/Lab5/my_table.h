#pragma once
#include <windows.h>
#include <string>
#include <functional>

// Немодальне вікно таблиці об'єктів.
// Модуль не залежить від інших файлів програми: дані додаються рядками,
// а про дії користувача таблиця повідомляє клієнта через callback-функції.
class MyTable
{
    HWND hDlg = nullptr;
    HWND hList = nullptr;
    bool filling = false;

    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
    INT_PTR OnMessage(UINT message, WPARAM wParam, LPARAM lParam);
    void OnSize(int width, int height);
    int Selected() const;
public:
    std::function<void(int)> onSelect;      // виділено рядок (або -1)
    std::function<void(int)> onDelete;      // запит на вилучення рядка

    void Create(HINSTANCE hInst, HWND hOwner);
    void Show(bool visible);
    bool IsVisible() const;
    void Destroy();
    bool IsDialogMessage(MSG* msg);

    void Clear();
    void AddRow(const std::wstring& name, long x1, long y1, long x2, long y2);
};
