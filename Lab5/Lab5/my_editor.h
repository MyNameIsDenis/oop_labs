#pragma once
#include "shape.h"
#include <functional>

// Редактор графічних об'єктів у вигляді класичного Singleton (Ж = 14, парний).
// Про зміну множини об'єктів редактор повідомляє через callback onChanged,
// тому сам нічого не знає про вікно таблиці.
class MyEditor
{
    static MyEditor* p_instance;

    static const int N = 15 + 100;
    Shape** pcshape;
    int count = 0;
    int selected = -1;              // виділений у таблиці об'єкт
    Shape* prototype = nullptr;
    Shape* track = nullptr;
    bool trackShown = false;
    long x0 = 0, y0 = 0, xPrev = 0, yPrev = 0;

    MyEditor();
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    void DrawTrack(HWND hWnd, long x, long y);
    void Clear();
    void Changed() { if (onChanged) onChanged(); }
public:
    static MyEditor& getInstance();
    static void destroyInstance();

    std::function<void()> onChanged;

    void Start(Shape* sample);
    void OnLBdown(HWND hWnd, int x, int y);
    void OnLBup(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnPaint(HWND hWnd);

    int Count() const { return count; }
    const Shape* Get(int i) const { return pcshape[i]; }
    void Select(int i) { selected = i; }
    void Remove(int i);
    bool Save(const wchar_t* path) const;
    bool Load(const wchar_t* path);
};
