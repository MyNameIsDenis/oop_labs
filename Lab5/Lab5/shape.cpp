#include "shape.h"
#include <map>
#include <string>

static std::map<std::string, ShapeFactory::Creator>& Registry()
{
    static std::map<std::string, ShapeFactory::Creator> registry;
    return registry;
}

void ShapeFactory::Register(const char* key, Creator creator)
{
    Registry()[key] = creator;
}

Shape* ShapeFactory::Create(const char* key)
{
    auto it = Registry().find(key);
    return it == Registry().end() ? nullptr : it->second();
}

static ShapeRegistrar<PointShape> regPoint("Point");
static ShapeRegistrar<LineShape> regLine("Line");
static ShapeRegistrar<RectShape> regRect("Rect");
static ShapeRegistrar<EllipseShape> regEllipse("Ellipse");

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1; ys1 = y1; xs2 = x2; ys2 = y2;
}

// "Гумовий" слід усіх фігур: пунктирна чорна лінія без заповнення
HPEN Shape::CreateShapePen(COLORREF color) const
{
    return track ? CreatePen(PS_DASH, 1, RGB(0, 0, 0)) : CreatePen(PS_SOLID, 1, color);
}

HGDIOBJ Shape::ShapeBrush(HBRUSH fill) const
{
    return (track || !fill) ? GetStockObject(NULL_BRUSH) : fill;
}

void Shape::GetCoords(long& x1, long& y1, long& x2, long& y2) const
{
    x1 = xs1; y1 = ys1; x2 = xs2; y2 = ys2;
}

void Shape::ShowTrack(HDC hdc)
{
    track = true;
    Show(hdc);
    track = false;
}

void PointShape::Show(HDC hdc)
{
    if (track) return;      // у крапки немає сліду
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(BLACK_BRUSH));
    HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(BLACK_PEN));
    Ellipse(hdc, xs1 - 2, ys1 - 2, xs1 + 3, ys1 + 3);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
}

void LineShape::Show(HDC hdc)
{
    HPEN pen = CreateShapePen(lineColor);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void RectShape::SetFromDrag(long x0, long y0, long x, long y)
{
    Set(2 * x0 - x, 2 * y0 - y, x, y);
}

void RectShape::Show(HDC hdc)
{
    HPEN pen = CreateShapePen(rectColor);
    HBRUSH fill = rectFilled ? CreateSolidBrush(rectFill) : nullptr;
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, ShapeBrush(fill));
    Rectangle(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(pen);
    if (fill) DeleteObject(fill);
}

void EllipseShape::Show(HDC hdc)
{
    HPEN pen = CreateShapePen(ellipseColor);
    HBRUSH fill = ellipseFilled ? CreateSolidBrush(ellipseFill) : nullptr;
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, ShapeBrush(fill));
    Ellipse(hdc, xs1, ys1, xs2, ys2);
    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(pen);
    if (fill) DeleteObject(fill);
}
