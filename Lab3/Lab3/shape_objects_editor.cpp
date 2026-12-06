#include "shape_objects_editor.h"
#include <string>

ShapeObjectsEditor::ShapeObjectsEditor()
{
    pcshape = new Shape*[N];
    for (int i = 0; i < N; i++) pcshape[i] = nullptr;
}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    for (int i = 0; i < count; i++) delete pcshape[i];
    delete[] pcshape;
    delete pse;
}

// Ж mod 2 = 1: позначка поточного типу об'єкта в заголовку вікна
void ShapeObjectsEditor::Start(HWND hWnd, ShapeEditor* editor, const wchar_t* name)
{
    delete pse;
    pse = editor;
    std::wstring title = std::wstring(L"Лабораторна робота №3 - ") + name;
    SetWindowText(hWnd, title.c_str());
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd)   { Start(hWnd, new PointEditor(Storage()), L"Крапка"); }
void ShapeObjectsEditor::StartLineEditor(HWND hWnd)    { Start(hWnd, new LineEditor(Storage()), L"Лінія"); }
void ShapeObjectsEditor::StartRectEditor(HWND hWnd)    { Start(hWnd, new RectEditor(Storage()), L"Прямокутник"); }
void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd) { Start(hWnd, new EllipseEditor(Storage()), L"Еліпс"); }

void ShapeObjectsEditor::OnLBdown(HWND hWnd, int x, int y)    { if (pse) pse->OnLBdown(hWnd, x, y); }
void ShapeObjectsEditor::OnLBup(HWND hWnd, int x, int y)      { if (pse) pse->OnLBup(hWnd, x, y); }
void ShapeObjectsEditor::OnMouseMove(HWND hWnd, int x, int y) { if (pse) pse->OnMouseMove(hWnd, x, y); }

void ShapeObjectsEditor::OnPaint(HWND hWnd)
{
    if (pse)
    {
        pse->OnPaint(hWnd);
        return;
    }
    PAINTSTRUCT ps;
    BeginPaint(hWnd, &ps);
    EndPaint(hWnd, &ps);
}
