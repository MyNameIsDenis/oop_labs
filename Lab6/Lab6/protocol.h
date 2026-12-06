#pragma once
#include <windows.h>

// Протокол взаємодії програм Lab6, Object2 та Object3.
// Файл однаковий у всіх трьох проєктах, бо програми компілюються окремо.

#define OBJECT2_CLASS   L"Lab6_Object2_Window"
#define OBJECT3_CLASS   L"Lab6_Object3_Window"
#define OBJECT2_EXE     L"Object2.exe"
#define OBJECT3_EXE     L"Object3.exe"

// WM_COPYDATA: Lab6 -> Object2, параметри генерації вектора
#define COPYDATA_PARAMS 1
struct VectorParams
{
    int n;
    double min;
    double max;
};

// Зареєстровані повідомлення (однакові коди в усіх процесах)
// Object2 -> Lab6: дані записано в Clipboard (wParam = кількість чисел)
inline UINT MsgDataReady()    { static UINT m = RegisterWindowMessage(L"Lab6_DataReady"); return m; }
// Lab6 -> Object3: прочитати Clipboard і обробити дані
inline UINT MsgReadClipboard() { static UINT m = RegisterWindowMessage(L"Lab6_ReadClipboard"); return m; }
// Object3 -> Lab6: дані відсортовано і показано
inline UINT MsgDone()         { static UINT m = RegisterWindowMessage(L"Lab6_Done"); return m; }
