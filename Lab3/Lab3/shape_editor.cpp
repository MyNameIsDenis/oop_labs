#include "shape_editor.h"

// Ж mod 4 = 3: "гумовий" слід пунктирною лінією чорного кольору
static const COLORREF RUBBER_COLOR = RGB(0, 0, 0);

void ShapeEditor::MakeCoords(int x, int y, long& x1, long& y1, long& x2, long& y2)
{
    x1 = x0; y1 = y0; x2 = x; y2 = y;
}

// Малювання в режимі R2_NOTXORPEN: повторний вивід того самого контуру стирає його
void ShapeEditor::DrawRubber(HWND hWnd, int x, int y)
{
    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    int oldBk = SetBkMode(hdc, TRANSPARENT);   // проміжки пунктиру не зафарбовуються
    HPEN hPen = CreatePen(PS_DASH, 1, RUBBER_COLOR);
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    long x1, y1, x2, y2;
    MakeCoords(x, y, x1, y1, x2, y2);
    ShowRubber(hdc, x1, y1, x2, y2);
    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hPen);
    SetBkMode(hdc, oldBk);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void ShapeEditor::OnLBdown(HWND hWnd, int x, int y)
{
    drawing = true;
    rubberShown = false;
    x0 = xPrev = x;
    y0 = yPrev = y;
    SetCapture(hWnd);
}

void ShapeEditor::OnMouseMove(HWND hWnd, int x, int y)
{
    if (!drawing) return;
    if (rubberShown) DrawRubber(hWnd, xPrev, yPrev);   // стерти попередній слід
    DrawRubber(hWnd, x, y);
    rubberShown = true;
    xPrev = x;
    yPrev = y;
}

void ShapeEditor::OnLBup(HWND hWnd, int x, int y)
{
    if (!drawing) return;
    drawing = false;
    ReleaseCapture();
    if (rubberShown) DrawRubber(hWnd, xPrev, yPrev);
    rubberShown = false;

    if (*storage.count >= storage.capacity)
    {
        MessageBox(hWnd, L"Масив об'єктів заповнено", L"Lab3", MB_OK | MB_ICONWARNING);
        return;
    }
    long x1, y1, x2, y2;
    MakeCoords(x, y, x1, y1, x2, y2);
    Shape* shape = CreateShape();
    shape->Set(x1, y1, x2, y2);
    storage.items[(*storage.count)++] = shape;
    InvalidateRect(hWnd, NULL, TRUE);
}

void ShapeEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < *storage.count; i++)
        storage.items[i]->Show(hdc);
    EndPaint(hWnd, &ps);
}

void LineEditor::ShowRubber(HDC hdc, long x1, long y1, long x2, long y2)
{
    MoveToEx(hdc, x1, y1, NULL);
    LineTo(hdc, x2, y2);
}

void RectEditor::MakeCoords(int x, int y, long& x1, long& y1, long& x2, long& y2)
{
    x1 = 2 * x0 - x; y1 = 2 * y0 - y;
    x2 = x; y2 = y;
}

void RectEditor::ShowRubber(HDC hdc, long x1, long y1, long x2, long y2)
{
    Rectangle(hdc, x1, y1, x2, y2);
}

void EllipseEditor::ShowRubber(HDC hdc, long x1, long y1, long x2, long y2)
{
    Ellipse(hdc, x1, y1, x2, y2);
}
