#include "module1.h"
#include "module1_res.h"

// Callback-функція діалогу видима лише всередині модуля
static INT_PTR CALLBACK Mod1Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM)
{
    switch (message)
    {
    case WM_INITDIALOG:
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_MOD1_NEXT:
            EndDialog(hDlg, MOD1_NEXT);
            return TRUE;
        case IDCANCEL:
            EndDialog(hDlg, MOD1_CANCEL);
            return TRUE;
        }
        break;
    case WM_CLOSE:
        EndDialog(hDlg, MOD1_CANCEL);
        return TRUE;
    }
    return FALSE;
}

int Func_MOD1(HINSTANCE hInst, HWND hWndParent)
{
    return (int)DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD1), hWndParent, Mod1Proc);
}
