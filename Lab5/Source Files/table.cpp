#include "table.h"

static HWND hTableDlg = nullptr;
static int prevSelectedIndex = -1;
static TableCallbacks tableCallbacks;

static INT_PTR CALLBACK TableBox(HWND hTb, UINT message, WPARAM wParam, LPARAM lParam)
{   
	switch(message)
	{
		case WM_INITDIALOG:
            {
                initTableColumns(hTb);
                updateTableWindow();
                return TRUE;
            }
        case WM_NOTIFY:
            {
                LPNMHDR lpnmhdr = (LPNMHDR)lParam;

                if (lpnmhdr->idFrom == IDC_TABLE_LIST && lpnmhdr->code == NM_CLICK)
                {
                    LPNMITEMACTIVATE pnmItem = (LPNMITEMACTIVATE)lParam;
                    int rowIndex = pnmItem->iItem;
                    int colIndex = pnmItem->iSubItem;
                    
                    if(rowIndex == -1 || colIndex == -1)
                    {
                        if(tableCallbacks.onSelect)
                        {
                            tableCallbacks.onSelect(-1);
                        }
                    }

                    if(rowIndex != -1)
                    {
                        if(colIndex == 6)
                        {
                            if(tableCallbacks.onDelete)
                            {
                                tableCallbacks.onDelete(rowIndex);
                                updateTableWindow();
                            }
                        }

                        else if (colIndex != -1)
                        {
                            if(prevSelectedIndex != rowIndex)
                            {
                                prevSelectedIndex = rowIndex;
                                tableCallbacks.onSelect(rowIndex);
                            }
                        }
                    }
                    
                    HWND hMainWnd = GetParent(hTb);
                    InvalidateRect(hMainWnd, NULL, TRUE);
                    
                    return TRUE;
                }
            }
            break;
		case WM_CLOSE:
            DestroyWindow(hTb);
            hTableDlg = nullptr;
            prevSelectedIndex = -1;
			return TRUE;
	}

	return FALSE;
}

void updateTableWindow()
{
    if (hTableDlg == nullptr || !tableCallbacks.getRows) return;

    const std::vector<ShapeRow> rows = tableCallbacks.getRows();

    WCHAR textBuffer[64];
    wsprintfW(textBuffer, L"Shapes count: %d", rows.size());
    SetDlgItemTextW(hTableDlg, IDC_SHAPES_COUNT_TEXT, textBuffer);

    HWND hListView = GetDlgItem(hTableDlg, IDC_TABLE_LIST);
    if (hListView == nullptr)
        return;

    SendMessage(hListView, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(hListView);

    LVITEMW lvi = { 0 };
    WCHAR buf[32];

    for (size_t i = 0; i < rows.size(); ++i)
    {
        const ShapeRow& row = rows[i];

        wsprintfW(buf, L"%d", i + 1);
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        lvi.iSubItem = 0;
        lvi.pszText = buf;
        ListView_InsertItem(hListView, &lvi);

        wsprintfW(buf, L"%s", row.name);
        ListView_SetItemText(hListView, i, 1, buf);

        wsprintfW(buf, L"%d", row.x1);
        ListView_SetItemText(hListView, i, 2, buf);

        wsprintfW(buf, L"%d", row.y1);
        ListView_SetItemText(hListView, i, 3, buf);

        wsprintfW(buf, L"%d", row.x2);
        ListView_SetItemText(hListView, i, 4, buf);

        wsprintfW(buf, L"%d", row.y2);
        ListView_SetItemText(hListView, i, 5, buf);
        
        wsprintfW(buf, L"%s", L"[ X ]");
        ListView_SetItemText(hListView, i, 6, buf);
    }

    SendMessage(hListView, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(hListView, NULL, TRUE);
}

void initTableColumns(HWND hTb)
{
    HWND hListView = GetDlgItem(hTb, IDC_TABLE_LIST);
    if (!hListView) return;

    ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    LVCOLUMNW lvc = { 0 };
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    const wchar_t* headers[] = { L"№", L"Shape", L"X1", L"Y1", L"X2", L"Y2", L"Delete" };
    int widths[] = { 30, 75, 40, 40, 40, 40, 45};

    for (int i = 0; i < 7; i++)
    {
        lvc.iSubItem = i;
        lvc.pszText = (LPWSTR)headers[i];
        lvc.cx = widths[i];
        ListView_InsertColumn(hListView, i, &lvc);
    }
}

HWND tableBoxFunc (HWND hWnd, TableCallbacks callbacks)
{
    tableCallbacks = callbacks;

	if (hTableDlg != nullptr)
    {
        SetFocus(hTableDlg);
        updateTableWindow();
        return hTableDlg;
    }
	HINSTANCE hInstance = GetModuleHandle(nullptr);

	hTableDlg = CreateDialogW(hInstance, MAKEINTRESOURCEW(IDD_TABLEBOX), hWnd, TableBox);

	if (hTableDlg != nullptr)
    {
        ShowWindow(hTableDlg, SW_SHOW);
        UpdateWindow(hTableDlg);
    }

    return hTableDlg;
}