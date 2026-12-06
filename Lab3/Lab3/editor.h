#pragma once
#include <windows.h>

// Абстрактний клас редактора: інтерфейс обробки повідомлень миші та малювання
class Editor
{
public:
    virtual ~Editor() {}
    virtual void OnLBdown(HWND hWnd, int x, int y) = 0;
    virtual void OnLBup(HWND hWnd, int x, int y) = 0;
    virtual void OnMouseMove(HWND hWnd, int x, int y) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};
