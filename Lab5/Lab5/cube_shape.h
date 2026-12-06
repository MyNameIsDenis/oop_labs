#pragma once
#include "shape.h"

// Каркас куба: множинне успадкування від LineShape та RectShape
class CubeShape : public LineShape, public RectShape
{
public:
    CubeShape();
    void SetFromDrag(long x0, long y0, long x, long y) override { Set(x0, y0, x, y); }
    void Show(HDC hdc) override;
    Shape* Clone() const override { return new CubeShape; }
    const char* Key() const override { return "Cube"; }
    const wchar_t* Name() const override { return L"Куб"; }
};
