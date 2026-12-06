#pragma once
#include "shape_editor.h"

// Редактор множини графічних об'єктів: зберігає форми та перемикає тип вводу
class ShapeObjectsEditor
{
    static const int N = 14 + 100;     // Ж = 14, Ж mod 3 = 2: статичний масив
    Shape* pcshape[N];
    int count = 0;
    ShapeEditor* pse = nullptr;
    int currentId = 0;                 // ідентифікатор пункту меню поточного типу

    void Start(ShapeEditor* editor, int menuId);
    ShapeStorage Storage() { return ShapeStorage{ pcshape, &count, N }; }
public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();
    void StartPointEditor(int menuId);
    void StartLineEditor(int menuId);
    void StartRectEditor(int menuId);
    void StartEllipseEditor(int menuId);
    void OnLBdown(HWND hWnd, int x, int y);
    void OnLBup(HWND hWnd, int x, int y);
    void OnMouseMove(HWND hWnd, int x, int y);
    void OnPaint(HWND hWnd);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
};
