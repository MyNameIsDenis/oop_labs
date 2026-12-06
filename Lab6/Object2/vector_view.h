#pragma once
#include <windows.h>
#include <vector>

// Вивід вектора чисел у кілька стовпчиків і рядків у клієнтській області вікна
void PaintVector(HWND hWnd, HDC hdc, const std::vector<double>& data, const wchar_t* header);
