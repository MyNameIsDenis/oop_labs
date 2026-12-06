#pragma once
#include <windows.h>

// Модуль першого вікна діалогу варіанта В1 = 2 (кнопки [Далі >] і [Відміна])
enum Mod1Result { MOD1_CANCEL = 0, MOD1_NEXT = 1 };

int Func_MOD1(HINSTANCE hInst, HWND hWndParent);
