#include "module3.h"
#include "module3_res.h"

// Назви груп факультету, які автоматично заносяться у список
static const wchar_t* groups[] = {
    L"ІА-51", L"ІА-52", L"ІК-51", L"ІК-52", L"ІМ-51", L"ІМ-52",
    L"ІО-51", L"ІО-52", L"ІП-51", L"ІП-52", L"ІС-51", L"ІТ-51"
};

static wchar_t* resultBuffer = nullptr;
static int resultLen = 0;

static INT_PTR CALLBACK Mod3Proc(HWND hDlg, UINT message, WPARAM wParam, LPARAM)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hList = GetDlgItem(hDlg, IDC_MOD3_LIST);
        for (const wchar_t* g : groups)
            SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)g);
        return TRUE;
    }
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_MOD3_LIST:
            if (HIWORD(wParam) != LBN_DBLCLK) break;
            // подвійний клік працює як [Так]
        case IDOK:
        {
            HWND hList = GetDlgItem(hDlg, IDC_MOD3_LIST);
            int index = (int)SendMessage(hList, LB_GETCURSEL, 0, 0);
            if (index == LB_ERR)
            {
                MessageBox(hDlg, L"Спочатку виберіть рядок списку", L"Робота2", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            int len = (int)SendMessage(hList, LB_GETTEXTLEN, index, 0);
            if (len < resultLen)
                SendMessage(hList, LB_GETTEXT, index, (LPARAM)resultBuffer);
            EndDialog(hDlg, TRUE);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(hDlg, FALSE);
            return TRUE;
        }
        break;
    case WM_CLOSE:
        EndDialog(hDlg, FALSE);
        return TRUE;
    }
    return FALSE;
}

BOOL Func_MOD3(HINSTANCE hInst, HWND hWndParent, wchar_t* buffer, int bufferLen)
{
    resultBuffer = buffer;
    resultLen = bufferLen;
    return (BOOL)DialogBox(hInst, MAKEINTRESOURCE(IDD_MOD3), hWndParent, Mod3Proc);
}
