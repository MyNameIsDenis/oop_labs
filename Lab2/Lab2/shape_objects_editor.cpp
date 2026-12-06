#include "shape_objects_editor.h"

ShapeObjectsEditor::ShapeObjectsEditor()
{
    for (int i = 0; i < N; i++) pcshape[i] = nullptr;
}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    for (int i = 0; i < count; i++) delete pcshape[i];
    delete pse;
}

void ShapeObjectsEditor::Start(ShapeEditor* editor, int menuId)
{
    delete pse;
    pse = editor;
    currentId = menuId;
}

void ShapeObjectsEditor::StartPointEditor(int menuId)   { Start(new PointEditor(Storage()), menuId); }
void ShapeObjectsEditor::StartLineEditor(int menuId)    { Start(new LineEditor(Storage()), menuId); }
void ShapeObjectsEditor::StartRectEditor(int menuId)    { Start(new RectEditor(Storage()), menuId); }
void ShapeObjectsEditor::StartEllipseEditor(int menuId) { Start(new EllipseEditor(Storage()), menuId); }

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
    // Тип ще не вибрано, отже й форм немає
    PAINTSTRUCT ps;
    BeginPaint(hWnd, &ps);
    EndPaint(hWnd, &ps);
}

// Ж mod 2 = 0: позначка поточного типу об'єкта в меню
void ShapeObjectsEditor::OnInitMenuPopup(HWND, WPARAM wParam)
{
    if (currentId == 0) return;
    HMENU hMenu = (HMENU)wParam;
    int n = GetMenuItemCount(hMenu);
    bool isObjectsMenu = false;
    for (int i = 0; i < n; i++)
        if (GetMenuItemID(hMenu, i) == (UINT)currentId) isObjectsMenu = true;
    if (!isObjectsMenu) return;
    for (int i = 0; i < n; i++)
    {
        UINT id = GetMenuItemID(hMenu, i);
        CheckMenuItem(hMenu, id, MF_BYCOMMAND | (id == (UINT)currentId ? MF_CHECKED : MF_UNCHECKED));
    }
}
