#include "toolbar.h"

void Toolbar::OnCreate(HWND hWnd, HINSTANCE hInst, int toolbarId, int bitmapId,
                       const ToolButton* list, int n)
{
    buttons = list;
    count = n;
    TBBUTTON tbb[16] = {};
    for (int i = 0; i < n && i < 16; i++)
    {
        tbb[i].iBitmap = i;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON | TBSTYLE_CHECKGROUP;
        tbb[i].idCommand = list[i].commandId;
    }
    hwndToolBar = CreateWindowEx(0, TOOLBARCLASSNAME, nullptr,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS | TBSTYLE_FLAT,
        0, 0, 0, 0, hWnd, (HMENU)(INT_PTR)toolbarId, hInst, nullptr);
    SendMessage(hwndToolBar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);

    // Зображення кнопок: смуга 16x16 на кнопку, сірий фон (192,192,192) стає прозорим
    hImages = ImageList_Create(16, 16, ILC_COLOR24 | ILC_MASK, n, 0);
    HBITMAP hBmp = (HBITMAP)LoadImage(hInst, MAKEINTRESOURCE(bitmapId), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
    ImageList_AddMasked(hImages, hBmp, RGB(192, 192, 192));
    DeleteObject(hBmp);
    SendMessage(hwndToolBar, TB_SETIMAGELIST, 0, (LPARAM)hImages);
    SendMessage(hwndToolBar, TB_ADDBUTTONS, n, (LPARAM)tbb);
    SendMessage(hwndToolBar, TB_AUTOSIZE, 0, 0);
}

void Toolbar::OnSize(HWND)
{
    SendMessage(hwndToolBar, TB_AUTOSIZE, 0, 0);
}

// Підказки: панель запитує текст повідомленням WM_NOTIFY з кодом TTN_GETDISPINFO
void Toolbar::OnNotify(HWND, WPARAM, LPARAM lParam)
{
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (pnmh->code != TTN_GETDISPINFO) return;
    LPNMTTDISPINFO info = (LPNMTTDISPINFO)lParam;
    for (int i = 0; i < count; i++)
        if ((UINT_PTR)buttons[i].commandId == pnmh->idFrom)
            info->lpszText = (LPWSTR)buttons[i].tip;
}

void Toolbar::OnToolSelect(int commandId)
{
    SendMessage(hwndToolBar, TB_CHECKBUTTON, commandId, TRUE);
}

void Toolbar::OnDestroy()
{
    if (hImages) ImageList_Destroy(hImages);
    hImages = nullptr;
}
