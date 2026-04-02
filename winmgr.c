#include "winmgr.h"

static BOOL CALLBACK EnumWndProc(HWND hWnd, LPARAM lParam) {
	HWND** handles = (HWND**)lParam;
	if (!handles) return FALSE;

	HWND* new_handles = dyna_push_back(*handles, &hWnd);
	if (!new_handles) return FALSE;

	*handles = new_handles;
	return TRUE;
}

/**
* The resulting array must be freed using dyna_free();
*/
HWND* winmgr_get_windows(void) {
	HWND* handles = (HWND*)dyna_alloc(sizeof(HWND), 0);
	if (!handles) return NULL;

	if (!EnumWindows(EnumWndProc, (LPARAM)&handles)) {
		dyna_free(handles);
		return NULL;
	}

	return handles;
}

/**
* The resulting array must be freed using dyna_free();
*/
wchar_t* winmgr_gen_class_namew(void) {
	const size_t len = (size_t)rng_randint64(16, 32);
	wchar_t* res = dyna_alloc(sizeof(wchar_t), len + 1);
	if (!res) return NULL;

	size_t i = 0;
	for (; i < len; i++) res[i] = (wchar_t)rng_randint64('A', 'Z');
	res[i] = L'\0';
	return res;
}

HWND winmgr_create_listview(
	HWND parent,
	int x, int y, int w, int h,
	HMENU menu,
	HINSTANCE parentInstance
) {
	HWND result = CreateWindowExW(
		0, WC_LISTVIEW, NULL,
		WS_CHILD | WS_VISIBLE | WS_BORDER | LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_REPORT,
		x, y, w, h,
		parent, menu, parentInstance, NULL
	);

	if (!result) return NULL;

	ListView_SetExtendedListViewStyle(
		result,
		LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT
	);
	return result;
}

bool winmgr_insert_listview_column(
	HWND listView,
	int w,
	const wchar_t* title,
	int columnIndex
) {
	LVCOLUMN lvc;
	lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
	lvc.cx = w;
	lvc.pszText = (LPWSTR)&title[0];
	return ListView_InsertColumn(listView, columnIndex, &lvc) != -1;
}

int winmgr_insert_listview_item(
	HWND listView,
	size_t rowIndex, size_t columnIndex,
	const wchar_t* text
) {
	LVITEM lvi;
	lvi.mask = LVIF_TEXT;
	lvi.iItem = (int)rowIndex;
	lvi.iSubItem = (int)columnIndex;
	lvi.pszText = (LPWSTR)&text[0];
	return ListView_InsertItem(listView, &lvi);
}