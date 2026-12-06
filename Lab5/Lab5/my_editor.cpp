#include "my_editor.h"
#include <fstream>
#include <string>

MyEditor* MyEditor::p_instance = nullptr;

MyEditor& MyEditor::getInstance()
{
    if (!p_instance) p_instance = new MyEditor;
    return *p_instance;
}

void MyEditor::destroyInstance()
{
    delete p_instance;
    p_instance = nullptr;
}

MyEditor::MyEditor()
{
    pcshape = new Shape*[N];
}

MyEditor::~MyEditor()
{
    Clear();
    delete[] pcshape;
    delete prototype;
    delete track;
}

void MyEditor::Clear()
{
    for (int i = 0; i < count; i++) delete pcshape[i];
    count = 0;
    selected = -1;
}

void MyEditor::Start(Shape* sample)
{
    delete prototype;
    prototype = sample;
}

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
        track = nullptr;
        Changed();
    }
    else
    {
        delete track;
        track = nullptr;
        MessageBox(hWnd, L"Масив об'єктів заповнено", L"Lab5", MB_OK | MB_ICONWARNING);
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (int i = 0; i < count; i++)
        pcshape[i]->Show(hdc);

    // Виділений об'єкт обводиться червоною пунктирною рамкою
    if (selected >= 0 && selected < count)
    {
        long x1, y1, x2, y2;
        pcshape[selected]->GetCoords(x1, y1, x2, y2);
        HPEN pen = CreatePen(PS_DOT, 1, RGB(220, 0, 0));
        HGDIOBJ oldPen = SelectObject(hdc, pen);
        HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, min(x1, x2) - 8, min(y1, y2) - 8, max(x1, x2) + 9, max(y1, y2) + 9);
        SelectObject(hdc, oldPen);
        SelectObject(hdc, oldBrush);
        DeleteObject(pen);
    }
    EndPaint(hWnd, &ps);
}

void MyEditor::Remove(int i)
{
    if (i < 0 || i >= count) return;
    delete pcshape[i];
    for (int k = i; k < count - 1; k++) pcshape[k] = pcshape[k + 1];
    count--;
    selected = -1;
    Changed();
}

// Формат файлу: один об'єкт у рядку, "<тип> x1 y1 x2 y2"
bool MyEditor::Save(const wchar_t* path) const
{
    std::ofstream out(path);
    if (!out) return false;
    for (int i = 0; i < count; i++)
    {
        long x1, y1, x2, y2;
        pcshape[i]->GetCoords(x1, y1, x2, y2);
        out << pcshape[i]->Key() << ' ' << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
    }
    return true;
}

bool MyEditor::Load(const wchar_t* path)
{
    std::ifstream in(path);
    if (!in) return false;
    Clear();
    std::string key;
    long x1, y1, x2, y2;
    while (count < N && in >> key >> x1 >> y1 >> x2 >> y2)
    {
        Shape* shape = ShapeFactory::Create(key.c_str());
        if (!shape) continue;           // невідомий тип пропускаємо
        shape->Set(x1, y1, x2, y2);
        pcshape[count++] = shape;
    }
    Changed();
    return true;
}
