#pragma once

#include "framework.h"
#include "resource.h"
#include "painter.h"
#include "shapes.h"
#include <commctrl.h>

#include <functional>
#include <string>
#include <vector>

struct ShapeRow
{
    std::wstring name;
    int x1, y1, x2, y2;
};

struct TableCallbacks
{
    std::function<std::vector<ShapeRow>()> getRows;
    std::function<void(size_t)> onSelect;
    std::function<void(size_t)> onDelete;
};

extern HWND tableBoxFunc(HWND hWnd);

void updateTableWindow();
void initTableColumns(HWND hTb);