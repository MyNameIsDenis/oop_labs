#pragma once
#include "editor.h"
#include "shape.h"

// Сховище введених форм, яке редактори отримують від ShapeObjectsEditor
struct ShapeStorage
{
    Shape** items;
    int* count;
    int capacity;
};

// Спільна логіка вводу форми мишею з "гумовим" слідом
class ShapeEditor : public Editor
{
protected:
    ShapeStorage storage;
    bool drawing = false;
    bool rubberShown = false;
    int x0 = 0, y0 = 0, xPrev = 0, yPrev = 0;

    void DrawRubber(HWND hWnd, int x, int y);
    // Межі нової форми за точкою натискання та поточною точкою
    virtual void MakeCoords(int x, int y, long& x1, long& y1, long& x2, long& y2);
    // Контур "гумового" сліду (без нього, як у крапки, нічого не малюємо)
    virtual void ShowRubber(HDC, long, long, long, long) {}
    virtual Shape* CreateShape() = 0;
public:
    explicit ShapeEditor(ShapeStorage s) : storage(s) {}
    void OnLBdown(HWND hWnd, int x, int y) override;
    void OnLBup(HWND hWnd, int x, int y) override;
    void OnMouseMove(HWND hWnd, int x, int y) override;
    void OnPaint(HWND hWnd) override;
};

class PointEditor : public ShapeEditor
{
protected:
    Shape* CreateShape() override { return new PointShape; }
public:
    using ShapeEditor::ShapeEditor;
};

class LineEditor : public ShapeEditor
{
protected:
    void ShowRubber(HDC hdc, long x1, long y1, long x2, long y2) override;
    Shape* CreateShape() override { return new LineShape; }
public:
    using ShapeEditor::ShapeEditor;
};

// Ж mod 2 = 1: увід прямокутника від центру до одного з кутів
class RectEditor : public ShapeEditor
{
protected:
    void MakeCoords(int x, int y, long& x1, long& y1, long& x2, long& y2) override;
    void ShowRubber(HDC hdc, long x1, long y1, long x2, long y2) override;
    Shape* CreateShape() override { return new RectShape; }
public:
    using ShapeEditor::ShapeEditor;
};

// Ж mod 2 = 1: увід еліпса по двох протилежних кутах охоплюючого прямокутника
class EllipseEditor : public ShapeEditor
{
protected:
    void ShowRubber(HDC hdc, long x1, long y1, long x2, long y2) override;
    Shape* CreateShape() override { return new EllipseShape; }
public:
    using ShapeEditor::ShapeEditor;
};
