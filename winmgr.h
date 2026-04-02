#pragma once
#ifndef WINMGR_H
#define WINMGR_H			// WINdow ManaGeR

#include <stdbool.h>
#include <Windows.h>
#include <commctrl.h>
#include "dyna.h"
#include "rng.h"
#pragma comment(lib, "comctl32.lib")

HWND* winmgr_get_windows(void);
wchar_t* winmgr_gen_class_namew(void);

HWND winmgr_create_listview(
	HWND parent,
	int x, int y, int w, int h,
	HMENU menu,
	HINSTANCE parentInstance
);

bool winmgr_insert_listview_column(
	HWND listView,
	int w,
	const wchar_t* title,
	int columnIndex
);

int winmgr_insert_listview_item(
	HWND listView,
	size_t rowIndex, size_t columnIndex,
	const wchar_t* text
);

#endif