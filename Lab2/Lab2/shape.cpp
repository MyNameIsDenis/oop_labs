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

// Ж mod 5 = 4: чорний контур прямокутника без заповнення
void RectShape::Show(HDC hdc)
{
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
}

// Ж mod 5 = 4: чорний контур з кольоровим заповненням,
// Ж mod 6 = 2: світло-зелений колір
void EllipseShape::Show(HDC hdc)
{
    HBRUSH hFill = CreateSolidBrush(RGB(144, 238, 144));
    HPEN hPen = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hBrush = (HBRUSH)SelectObject(hdc, hFill);
    Ellipse(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
    DeleteObject(hFill);
}
