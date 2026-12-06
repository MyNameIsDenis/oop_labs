#pragma once
#include "shape_editor.h"

// Редактор множини графічних об'єктів: зберігає форми та перемикає тип вводу
class ShapeObjectsEditor
{
    static const int N = 15 + 100;     // Ж = 15, Ж mod 3 = 0: динамічний масив
    Shape** pcshape;
    int count = 0;
    ShapeEditor* pse = nullptr;

    void Start(HWND hWnd, ShapeEditor* editor, const wchar_t* name);
    ShapeStorage Storage() { return ShapeStorage{ pcshape, &count, N }; }
public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();
    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);
    void OnLBdown(HWND hWnd, int x, int y);
    void OnLBup(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnPaint(HWND hWnd);
};
