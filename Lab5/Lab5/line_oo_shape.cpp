#include "line_oo_shape.h"

static ShapeRegistrar<LineOOShape> regLineOOShape("LineOO");

LineOOShape::LineOOShape()
{
    lineColor = RGB(0, 0, 160);
    ellipseColor = RGB(0, 0, 160);
    ellipseFilled = true;
    ellipseFill = RGB(255, 220, 0);
}

void LineOOShape::Show(HDC hdc)
{
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    LineShape::Show(hdc);                       // лінія
    Set(x1 - R, y1 - R, x1 + R, y1 + R);
    EllipseShape::Show(hdc);                    // кружечок на початку
    Set(x2 - R, y2 - R, x2 + R, y2 + R);
    EllipseShape::Show(hdc);                    // кружечок у кінці
    Set(x1, y1, x2, y2);
}
