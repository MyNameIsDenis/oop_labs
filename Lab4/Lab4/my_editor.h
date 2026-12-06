#pragma once
#include "shape.h"

// Редактор графічних об'єктів. Новий тип форми додається без змін цього класу:
// достатньо передати в Start() зразок (прототип) потрібної форми.
class MyEditor
{
    static const int N = 15 + 100;
    Shape** pcshape;
    int count = 0;
    Shape* prototype = nullptr;     // зразок поточного типу
    Shape* track = nullptr;         // форма, що зараз вводиться
    bool trackShown = false;
    long x0 = 0, y0 = 0, xPrev = 0, yPrev = 0;

    void DrawTrack(HWND hWnd, long x, long y);
public:
    MyEditor();
    ~MyEditor();
    void Start(Shape* sample);
    void OnLBdown(HWND hWnd, int x, int y);
    void OnLBup(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnPaint(HWND hWnd);
};
