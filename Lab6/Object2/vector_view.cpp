#include "vector_view.h"
#include <cwchar>

void PaintVector(HWND hWnd, HDC hdc, const std::vector<double>& data, const wchar_t* header)
{
    RECT rc;
    GetClientRect(hWnd, &rc);
    HFONT font = CreateFont(16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
        CLEARTYPE_QUALITY, FIXED_PITCH, L"Consolas");
    HGDIOBJ old = SelectObject(hdc, font);
    SetBkMode(hdc, TRANSPARENT);
    TextOut(hdc, 10, 8, header, (int)wcslen(header));

    const int colWidth = 105, rowHeight = 20, top = 34;
    int columns = max(1, (int)(rc.right - 20) / colWidth);
    wchar_t buf[64];
    for (size_t i = 0; i < data.size(); i++)
    {
        int col = (int)(i % columns), row = (int)(i / columns);
        swprintf(buf, 64, L"%3d:%8.3f", (int)i + 1, data[i]);
        TextOut(hdc, 10 + col * colWidth, top + row * rowHeight, buf, (int)wcslen(buf));
    }
    SelectObject(hdc, old);
    DeleteObject(font);
}
