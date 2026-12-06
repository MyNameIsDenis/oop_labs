#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1; ys1 = y1; xs2 = x2; ys2 = y2;
}

void PointShape::Show(HDC hdc)
{
    // Крапка: невелике чорне коло, щоб її було видно на екрані
    HBRUSH hBrush = (HBRUSH)SelectObject(hdc, GetStockObject(BLACK_BRUSH));
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    Ellipse(hdc, xs1 - 2, ys1 - 2, xs1 + 3, ys1 + 3);
    SelectObject(hdc, hBrush);
    SelectObject(hdc, hPen);
}

void LineShape::Show(HDC hdc)
{
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);
    SelectObject(hdc, hPen);
}

// Ж mod 5 = 0: чорний контур прямокутника з білим заповненням
void RectShape::Show(HDC hdc)
{
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hBrush = (HBRUSH)SelectObject(hdc, GetStockObject(WHITE_BRUSH));
    Rectangle(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
}

// Ж mod 5 = 0: чорний контур еліпса без заповнення
void EllipseShape::Show(HDC hdc)
{
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Ellipse(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
}
