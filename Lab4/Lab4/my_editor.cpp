#include "my_editor.h"

MyEditor::MyEditor()
{
    pcshape = new Shape*[N];
}

MyEditor::~MyEditor()
{
    for (int i = 0; i < count; i++) delete pcshape[i];
    delete[] pcshape;
    delete prototype;
    delete track;
}

void MyEditor::Start(Shape* sample)
{
    delete prototype;
    prototype = sample;
}

// Слід малюється в режимі R2_NOTXORPEN, повторний вивід стирає його
void MyEditor::DrawTrack(HWND hWnd, long x, long y)
{
    HDC hdc = GetDC(hWnd);
    int oldRop = SetROP2(hdc, R2_NOTXORPEN);
    int oldBk = SetBkMode(hdc, TRANSPARENT);
    track->SetFromDrag(x0, y0, x, y);
    track->ShowTrack(hdc);
    SetBkMode(hdc, oldBk);
    SetROP2(hdc, oldRop);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBdown(HWND hWnd, int x, int y)
{
    if (!prototype) return;
    delete track;
    track = prototype->Clone();
    trackShown = false;
    x0 = xPrev = x;
    y0 = yPrev = y;
    SetCapture(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd, int x, int y)
{
    if (!track) return;
    if (trackShown) DrawTrack(hWnd, xPrev, yPrev);
    DrawTrack(hWnd, x, y);
    trackShown = true;
    xPrev = x;
    yPrev = y;
}

void MyEditor::OnLBup(HWND hWnd, int x, int y)
{
    if (!track) return;
    ReleaseCapture();
    if (trackShown) DrawTrack(hWnd, xPrev, yPrev);
    trackShown = false;
    if (count < N)
    {
        track->SetFromDrag(x0, y0, x, y);
        pcshape[count++] = track;
    }
    else
    {
        delete track;
        MessageBox(hWnd, L"Масив об'єктів заповнено", L"Lab4", MB_OK | MB_ICONWARNING);
    }
    track = nullptr;
    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < count; i++)
        pcshape[i]->Show(hdc);
    EndPaint(hWnd, &ps);
}
