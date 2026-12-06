#include "my_table.h"
#include "my_table_res.h"
#include <commctrl.h>

void MyTable::Create(HINSTANCE hInst, HWND hOwner)
{
    if (hDlg) return;
    hDlg = CreateDialogParam(hInst, MAKEINTRESOURCE(IDD_MY_TABLE), hOwner, DlgProc, (LPARAM)this);
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_INITDIALOG)
    {
        SetWindowLongPtr(hDlg, GWLP_USERDATA, lParam);
        MyTable* self = (MyTable*)lParam;
        self->hDlg = hDlg;
    }
    MyTable* self = (MyTable*)GetWindowLongPtr(hDlg, GWLP_USERDATA);
    return self ? self->OnMessage(message, wParam, lParam) : FALSE;
}

INT_PTR MyTable::OnMessage(UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        hList = GetDlgItem(hDlg, IDC_MY_TABLE_LIST);
        ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        const wchar_t* titles[] = { L"№", L"Об'єкт", L"x1", L"y1", L"x2", L"y2" };
        const int widths[] = { 36, 150, 56, 56, 56, 56 };
        for (int i = 0; i < 6; i++)
        {
            LVCOLUMN col = { LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM };
            col.pszText = (LPWSTR)titles[i];
            col.cx = widths[i];
            col.iSubItem = i;
            ListView_InsertColumn(hList, i, &col);
        }
        return TRUE;
    }
    case WM_SIZE:
        OnSize(LOWORD(lParam), HIWORD(lParam));
        return TRUE;
    case WM_NOTIFY:
    {
        LPNMHDR hdr = (LPNMHDR)lParam;
        if (hdr->idFrom == IDC_MY_TABLE_LIST && hdr->code == LVN_ITEMCHANGED && !filling)
        {
            LPNMLISTVIEW lv = (LPNMLISTVIEW)lParam;
            if ((lv->uChanged & LVIF_STATE) && ((lv->uNewState ^ lv->uOldState) & LVIS_SELECTED))
                if (onSelect) onSelect(Selected());
        }
        else if (hdr->idFrom == IDC_MY_TABLE_LIST && hdr->code == LVN_KEYDOWN &&
                 ((LPNMLVKEYDOWN)lParam)->wVKey == VK_DELETE)
        {
            if (onDelete && Selected() >= 0) onDelete(Selected());
        }
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_MY_TABLE_DELETE)
        {
            if (onDelete && Selected() >= 0) onDelete(Selected());
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            Show(false);
            return TRUE;
        }
        break;
    case WM_CLOSE:
        Show(false);
        return TRUE;
    }
    return FALSE;
}

void MyTable::OnSize(int width, int height)
{
    HWND hButton = GetDlgItem(hDlg, IDC_MY_TABLE_DELETE);
    RECT rb;
    GetWindowRect(hButton, &rb);
    int bw = rb.right - rb.left, bh = rb.bottom - rb.top;
    MoveWindow(hList, 8, 8, width - 16, height - bh - 24, TRUE);
    MoveWindow(hButton, width - bw - 8, height - bh - 8, bw, bh, TRUE);
}

int MyTable::Selected() const
{
    return hList ? ListView_GetNextItem(hList, -1, LVNI_SELECTED) : -1;
}

void MyTable::Show(bool visible)
{
    if (!hDlg) return;
    ShowWindow(hDlg, visible ? SW_SHOW : SW_HIDE);
    if (!visible && onSelect) onSelect(-1);
}

bool MyTable::IsVisible() const
{
    return hDlg && IsWindowVisible(hDlg);
}

void MyTable::Destroy()
{
    if (hDlg) DestroyWindow(hDlg);
    hDlg = hList = nullptr;
}

bool MyTable::IsDialogMessage(MSG* msg)
{
    return hDlg && ::IsDialogMessage(hDlg, msg);
}

void MyTable::Clear()
{
    if (!hList) return;
    filling = true;
    ListView_DeleteAllItems(hList);
    filling = false;
}

void MyTable::AddRow(const std::wstring& name, long x1, long y1, long x2, long y2)
{
    if (!hList) return;
    filling = true;
    int row = ListView_GetItemCount(hList);
    std::wstring cells[6] = { std::to_wstring(row + 1), name, std::to_wstring(x1),
                              std::to_wstring(y1), std::to_wstring(x2), std::to_wstring(y2) };
    LVITEM item = { LVIF_TEXT };
    item.iItem = row;
    item.pszText = (LPWSTR)cells[0].c_str();
    ListView_InsertItem(hList, &item);
    for (int i = 1; i < 6; i++)
        ListView_SetItemText(hList, row, i, (LPWSTR)cells[i].c_str());
    filling = false;
}
