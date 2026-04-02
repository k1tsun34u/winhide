#include <Windows.h>
#include <commctrl.h>
#include <stdio.h>
#include "winmgr.h"
#include "privl.h"

#define WIN_WIDTH						800
#define WIN_HEIGHT						600

#define BTN_SET_KEYS_X					0
#define BTN_SET_KEYS_Y					0
#define BTN_SET_KEYS_WIDTH				80
#define BTN_SET_KEYS_HEIGHT				30

#define TXT_KEYS_X						(BTN_SET_KEYS_WIDTH + 2)
#define TXT_KEYS_Y						0
#define TXT_KEYS_WIDTH					100
#define TXT_KEYS_HEIGHT					BTN_SET_KEYS_HEIGHT

#define LISTVIEW_X						0
#define LISTVIEW_Y						BTN_SET_KEYS_HEIGHT
#define LISTVIEW_WIDTH					(WIN_WIDTH - LISTVIEW_X)
#define LISTVIEW_HEIGHT					(WIN_HEIGHT - LISTVIEW_Y - 30)

#define BTN_REFRESH_X					(WIN_WIDTH - 100)
#define BTN_REFRESH_Y					0
#define BTN_REFRESH_WIDTH				(WIN_WIDTH - BTN_REFRESH_X - 15)
#define BTN_REFRESH_HEIGHT				BTN_SET_KEYS_HEIGHT

#define LISTVIEW_COLUMN_TITLE_WIDTH		250
#define LISTVIEW_COLUMN_NAME_WIDTH		450
#define LISTVIEW_COLUMN_ID_WIDTH		100

#define ID_BTN_SET_KEYS					101
#define ID_LISTVIEW						102
#define ID_BTN_REFRESH					103

typedef struct _winassoc_t {
	HWND		handle;
	DWORD		id;
	UINT		showCmd;
	LONG_PTR	styles;
} winassoc_t;

winassoc_t* g_winassocs;
HWND g_hWnd;
HWND g_hWndBtnSetKeys;
HWND g_hWndTxtKeys;
HWND g_hWndListView;
HWND g_hWndBtnRefresh;

DWORD WINAPI VisibilityChanger(LPVOID);

LRESULT CALLBACK WndProc(
	HWND hWnd,
	UINT uMsg,
	WPARAM wParam,
	LPARAM lParam
);

void raise_privileges(void);
void fill_listview(void);
void toggle_visibility(void);

int WINAPI wWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR lpCmdLine,
	_In_ int nShowCmd
) {
	raise_privileges();

	const wchar_t* classNamew = winmgr_gen_class_namew();
	if (!classNamew) {
		MessageBoxW(
			NULL,
			L"Failed to generate window class name!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	WNDCLASSEXW wcex;
	wcex.cbSize = sizeof(wcex);
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIconW(NULL, IDI_APPLICATION);
	wcex.hCursor = LoadCursorW(NULL, IDC_ARROW);
	wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wcex.lpszMenuName = NULL;
	wcex.lpszClassName = classNamew;
	wcex.hIconSm = LoadIconW(NULL, IDI_APPLICATION);
	if (!RegisterClassExW(&wcex)) {
		MessageBoxW(
			NULL,
			L"Failed to register window class!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	g_hWnd = CreateWindowExW(
		0,
		classNamew, L"winhide",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		WIN_WIDTH, WIN_HEIGHT,
		NULL, NULL, hInstance, NULL
	);

	if (!g_hWnd) {
		MessageBoxW(
			NULL,
			L"Failed to create window!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	ShowWindow(g_hWnd, nShowCmd);
	UpdateWindow(g_hWnd);

	g_hWndBtnSetKeys = CreateWindowExW(
		0,
		L"BUTTON", L"Set keys...",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
		BTN_SET_KEYS_X, BTN_SET_KEYS_Y, BTN_SET_KEYS_WIDTH, BTN_SET_KEYS_HEIGHT,
		g_hWnd, (HMENU)ID_BTN_SET_KEYS, hInstance, NULL
	);
	if (!g_hWndBtnSetKeys) {
		MessageBoxW(
			NULL,
			L"Failed to create button!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	g_hWndTxtKeys = CreateWindowExW(
		0,
		L"STATIC", L"Win + Alt",
		WS_CHILD | WS_VISIBLE | SS_LEFT | SS_CENTERIMAGE,
		TXT_KEYS_X, TXT_KEYS_Y, TXT_KEYS_WIDTH, TXT_KEYS_HEIGHT,
		g_hWnd, NULL, hInstance, NULL
	);
	if (!g_hWndTxtKeys) {
		MessageBoxW(
			NULL,
			L"Failed to create text!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	g_hWndBtnRefresh = CreateWindowExW(
		0,
		L"BUTTON", L"Refresh",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
		BTN_REFRESH_X, BTN_REFRESH_Y, BTN_REFRESH_WIDTH, BTN_REFRESH_HEIGHT,
		g_hWnd, (HMENU)ID_BTN_REFRESH, hInstance, NULL
	);
	if (!g_hWndBtnRefresh) {
		MessageBoxW(
			NULL,
			L"Failed to create button!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	INITCOMMONCONTROLSEX icex;
	icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
	icex.dwICC = ICC_LISTVIEW_CLASSES;
	InitCommonControlsEx(&icex);

	g_hWndListView = winmgr_create_listview(g_hWnd, LISTVIEW_X, LISTVIEW_Y, LISTVIEW_WIDTH, LISTVIEW_HEIGHT, (HMENU)ID_LISTVIEW, hInstance);
	if (!g_hWndListView) {
		MessageBoxW(
			NULL,
			L"Failed to create list view!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	if (
		!winmgr_insert_listview_column(g_hWndListView, LISTVIEW_COLUMN_TITLE_WIDTH, L"Title", 0) ||
		!winmgr_insert_listview_column(g_hWndListView, LISTVIEW_COLUMN_NAME_WIDTH, L"Name", 1) ||
		!winmgr_insert_listview_column(g_hWndListView, LISTVIEW_COLUMN_ID_WIDTH, L"ID", 2)
	) {
		MessageBoxW(
			NULL,
			L"Failed to add columns to list view!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	fill_listview();
	DWORD threadId;
	HANDLE _ = CreateThread(NULL, 0, VisibilityChanger, NULL, 0, &threadId);
	if (!_) {
		MessageBoxW(
			NULL,
			L"Failed to create thread!",
			L"Error",
			MB_ICONERROR | MB_OK
		);

		return -1;
	}

	MSG msg;
	while (GetMessageW(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return (int)msg.wParam;
}

DWORD WINAPI VisibilityChanger(LPVOID _) {
	for (;;) {
		if (
			(
				(GetAsyncKeyState(VK_LWIN) & 0x8000) ||
				(GetAsyncKeyState(VK_RWIN) & 0x8000)
			) &&
			(GetAsyncKeyState(VK_MENU) & 0x8000)
		) {
			toggle_visibility();
			Sleep(200);
		}

		Sleep(40);
	}

	return 0;
}

LRESULT CALLBACK WndProc(
	HWND hWnd,
	UINT uMsg,
	WPARAM wParam,
	LPARAM lParam
) {
	switch (uMsg) {
		case WM_DESTROY: {
			PostQuitMessage(0);
			return 0;
		}
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC hDc = BeginPaint(hWnd, &ps);
			FillRect(hDc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

			EndPaint(hWnd, &ps);
			return 0;
		}
		case WM_COMMAND: {
			if (HIWORD(wParam) == BN_CLICKED) {
				if (LOWORD(wParam) == ID_BTN_SET_KEYS) MessageBoxW(0, L"Not implemented yet, sorry :(", L"Error", 0);
				else if (LOWORD(wParam) == ID_BTN_REFRESH) fill_listview();
			}
			return 0;
		}
		default: return DefWindowProcW(hWnd, uMsg, wParam, lParam);
	}
}

void raise_privileges(void) {
	HANDLE hTok;
	if (
		!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hTok) ||
		!privl_set(hTok, L"SeDebugPrivilege", TRUE)
	) {
		// MessageBoxW(NULL, L"You can run this app with admin rights", L"Info", MB_ICONINFORMATION | MB_OK);
	}
}

void refresh_winassoc(void) {
	if (g_winassocs) {
		dyna_free(g_winassocs);
		g_winassocs = NULL;
	}

	HWND* windows = winmgr_get_windows();
	if (!windows) return;

	const size_t len = dyna_size(windows);
	if (len == DYNA_INVALID_SIZE) {
		dyna_free(windows);
		return;
	}

	g_winassocs = dyna_alloc(sizeof(winassoc_t), len);
	if (!g_winassocs) {
		dyna_free(windows);
		return;
	}

	DWORD id;
	WINDOWPLACEMENT wp;
	for (size_t i = 0; i < len; i++) {
		GetWindowThreadProcessId(windows[i], &id);

		wp.length = sizeof(wp);
		if (!GetWindowPlacement(windows[i], &wp)) wp.showCmd = SW_HIDE;

		winassoc_t unit = { windows[i], id, wp.showCmd, GetWindowLongPtrW(windows[i], GWL_EXSTYLE) };
		winassoc_t* tmp = dyna_push_back(g_winassocs, &unit);
		if (!tmp) continue;

		g_winassocs = tmp;
	}

	dyna_free(windows);
}

void fill_listview(void) {
	ListView_DeleteAllItems(g_hWndListView);

	refresh_winassoc();
	if (!g_winassocs) return;

	const size_t len = dyna_size(g_winassocs);
	if (len == DYNA_INVALID_SIZE) return;

	wchar_t* namew = dyna_alloc(sizeof(wchar_t), MAX_PATH + 1);
	if (!namew) return;

	RECT rc;
	wchar_t pidw[8] = { L'\0' };
	ZeroMemory(namew, MAX_PATH + 1);
	for (size_t i = 0; i < len; i++) {
		if (
			!IsWindowVisible(g_winassocs[i].handle) ||
			GetParent(g_winassocs[i].handle) != NULL ||
			GetWindow(g_winassocs[i].handle, GW_OWNER) != NULL ||
			GetWindowLongW(g_winassocs[i].handle, GWL_EXSTYLE) & WS_EX_TOOLWINDOW ||
			!(GetWindowLongW(g_winassocs[i].handle, GWL_STYLE) & WS_OVERLAPPEDWINDOW)
		) continue;

		const size_t title_len = (size_t)GetWindowTextLengthW(g_winassocs[i].handle);
		wchar_t* titlew = dyna_alloc(sizeof(wchar_t), title_len + 1);
		if (!titlew) continue;
		ZeroMemory(titlew, title_len + 1);

		if (!GetWindowTextW(g_winassocs[i].handle, titlew, (int)(title_len + 1))) {
			dyna_free(titlew);
			continue;
		}

		DWORD dwProcNameSize = MAX_PATH;
		HANDLE hProc = OpenProcess(
			PROCESS_QUERY_LIMITED_INFORMATION,
			FALSE,
			g_winassocs[i].id
		);
		if (
			!hProc ||
			!QueryFullProcessImageNameW(hProc, 0, namew, &dwProcNameSize)
		) {
			dyna_free(titlew);
			continue;
		}

		CloseHandle(hProc);

		swprintf_s(pidw, sizeof(pidw) / sizeof(pidw[0]), L"%u", g_winassocs[i].id);

		int itemIndex = winmgr_insert_listview_item(g_hWndListView, i, 0, titlew);
		ListView_SetItemText(g_hWndListView, itemIndex, 1, namew);
		ListView_SetItemText(g_hWndListView, itemIndex, 2, pidw);

		dyna_free(titlew);
	}

	dyna_free(namew);
}

void toggle_visibility(void) {
	static bool visible = true;

	const size_t winCnt = dyna_size(g_winassocs);
	if (winCnt == DYNA_INVALID_SIZE) return;

	visible = !visible;

	size_t rowCount = (size_t)ListView_GetItemCount(g_hWndListView);
	wchar_t pidw[8] = { L'\0' };
	for (size_t i = 0; i < rowCount; i++) {
		ZeroMemory(pidw, sizeof(pidw));
		if (ListView_GetCheckState(g_hWndListView, i)) {
			ListView_GetItemText(g_hWndListView, i, 2, pidw, 8);

			DWORD pid = wcstoul(pidw, NULL, 10);
			for (size_t j = 0; j < winCnt; j++) {
				if (g_winassocs[j].id == pid) {
					HWND ancestor = GetAncestor(g_winassocs[j].handle, GA_ROOT);
					if (!visible) {
						SetWindowLongPtr(g_winassocs[j].handle, GWL_EXSTYLE, g_winassocs[j].styles | WS_EX_LAYERED);
						SetLayeredWindowAttributes(g_winassocs[j].handle, 0, 0, LWA_ALPHA);
						SetWindowPos(ancestor, NULL, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
					}
					else {
						SetLayeredWindowAttributes(g_winassocs[j].handle, 0, 255, LWA_ALPHA);
						SetWindowLongPtr(g_winassocs[j].handle, GWL_EXSTYLE, g_winassocs[j].styles);
						SetWindowPos(ancestor, NULL, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
					}
				}
			}
		}
	}
}