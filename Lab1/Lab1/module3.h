#pragma once
#include <windows.h>

// Модуль вікна діалогу варіанта В2 = 3 (список груп факультету)
// Повертає TRUE, якщо користувач вибрав рядок і натиснув [Так];
// текст вибраного рядка записується в buffer.
BOOL Func_MOD3(HINSTANCE hInst, HWND hWndParent, wchar_t* buffer, int bufferLen);
