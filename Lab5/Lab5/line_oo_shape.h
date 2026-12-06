#pragma once
#include "shape.h"

// Лінія з кружечками на кінцях: множинне успадкування від LineShape та EllipseShape
class LineOOShape : public LineShape, public EllipseShape
{
    static const long R = 6;    // радіус кружечка
public:
    LineOOShape();
    void SetFromDrag(long x0, long y0, long x, long y) override { Set(x0, y0, x, y); }
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new LineOOShape; }
    const char* Key() const override { return "LineOO"; }
    const wchar_t* Name() const override { return L"Лінія з кружечками"; }
};
