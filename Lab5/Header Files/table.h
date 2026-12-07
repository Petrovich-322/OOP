#pragma once

#include "framework.h"
#include "resource.h"

#include <functional>
#include <string>
#include <vector>
#include <commctrl.h>

struct ShapeRow
{
    const wchar_t* name;
    int x1, y1, x2, y2;
};

struct TableCallbacks
{
    std::function<std::vector<ShapeRow>()> getRows;
    std::function<void(int)> onSelect;
    std::function<void(int)> onDelete;
};

extern HWND tableBoxFunc(HWND hWnd, TableCallbacks callbacks);

void updateTableWindow();
void initTableColumns(HWND hTb);