#include "cube_shape.h"

static ShapeRegistrar<CubeShape> regCubeShape("Cube");

CubeShape::CubeShape()
{
    lineColor = RGB(128, 0, 128);
    rectColor = RGB(128, 0, 128);
    rectFilled = false;
}

void CubeShape::Show(HDC hdc)
{
    long x1 = min(xs1, xs2), y1 = min(ys1, ys2), x2 = max(xs1, xs2), y2 = max(ys1, ys2);
    long d = min(x2 - x1, y2 - y1) / 3;         // зсув задньої грані

    Set(x1, y1 + d, x2 - d, y2);                // передня грань
    RectShape::Show(hdc);
    Set(x1 + d, y1, x2, y2 - d);                // задня грань
    RectShape::Show(hdc);

    const long edges[4][4] = {                  // ребра між гранями
        { x1, y1 + d, x1 + d, y1 },
        { x2 - d, y1 + d, x2, y1 },
        { x1, y2, x1 + d, y2 - d },
        { x2 - d, y2, x2, y2 - d },
    };
    for (const auto& e : edges)
    {
        Set(e[0], e[1], e[2], e[3]);
        LineShape::Show(hdc);
    }
    Set(x1, y1, x2, y2);
}
