#include "module2.h"
#include "module2_res.h"

static INT_PTR CALLBACK Mod2Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM)
{
    switch (message)
    {
    case WM_INITDIALOG:
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_MOD2_BACK:
            EndDialog(hDlg, MOD2_BACK);
            return TRUE;
        case IDOK:
            EndDialog(hDlg, MOD2_OK);
            return TRUE;
        case IDCANCEL:
            EndDialog(hDlg, MOD2_CANCEL);
            return TRUE;
        }
        break;
    case WM_CLOSE:
        EndDialog(hDlg, MOD2_CANCEL);
        return TRUE;
    }
    return FALSE;
}

int Func_MOD2(HINSTANCE hInst, HWND hWndParent)
{
    return (int)DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD2), hWndParent, Mod2Proc);
}
