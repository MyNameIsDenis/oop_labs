#pragma once
#include <windows.h>

// Модуль другого вікна діалогу варіанта В1 = 2 (кнопки [< Назад], [Так], [Відміна])
enum Mod2Result { MOD2_CANCEL = 0, MOD2_OK = 1, MOD2_BACK = 2 };

int Func_MOD2(HINSTANCE hInst, HWND hWndParent);
