#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);
bool CreateMainWindow(HINSTANCE hInstance, int);
LRESULT CALLBACK WinProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

HINSTANCE g_hInstance;
const WCHAR* CLASS_NAME = L"DirectXWindowClass";
const WCHAR* APP_TITLE = L"DirectX Application";
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	// Initialize the console for output

	MSG msg;

	if (!CreateMainWindow(hInstance, nCmdShow))
		return false;

	int done = 0;
	while (!done)
	{
		if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			if(msg.message == WM_QUIT) {
				done = 1;
			} else {
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		} else {
			// Here you would typically update your game logic and render
			// For now, we just sleep to avoid busy-waiting
		}
	}
	
	return msg.wParam;
}

bool CreateMainWindow(HINSTANCE hInstance, int nCmdShow)
{
	WNDCLASSEX wcx;

	wcx.cbSize = sizeof(WNDCLASSEX);
	wcx.style = CS_HREDRAW | CS_VREDRAW;
	wcx.lpfnWndProc = WinProc;
	wcx.cbClsExtra = 0;
	wcx.cbWndExtra = 0;
	wcx.hInstance = hInstance;
	wcx.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wcx.hCursor = LoadCursor(NULL, IDC_ARROW);

	wcx.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wcx.lpszMenuName = NULL;
	wcx.lpszClassName = CLASS_NAME;
	wcx.hIconSm = NULL;

	if (!RegisterClassEx(&wcx)) {
		MessageBox(NULL, L"Window Class Registration Failed!", L"Error", MB_ICONERROR);
		return false;
	}

	HWND hwnd = CreateWindowExW(
		0,
		CLASS_NAME,
		APP_TITLE,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_WIDTH, WINDOW_HEIGHT,
		NULL,
		NULL,
		hInstance,
		NULL
	);

	if (!hwnd) {
		MessageBox(NULL, L"Window Creation Failed!", L"Error", MB_ICONERROR);
		return false;
	}


	ShowWindow(hwnd, nCmdShow);

	UpdateWindow(hwnd);
	
	return true;
}

LRESULT WinProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	static TCHAR ch = ' ';

	switch (msg) {
		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		case WM_PAINT:
			{
				PAINTSTRUCT ps;
				HDC hdc = BeginPaint(hwnd, &ps);
				GetClientRect(hwnd, &ps.rcPaint);

				TextOut(hdc, ps.rcPaint.right / 2, ps.rcPaint.bottom / 2, &ch, 1);
				// Here you would typically render your DirectX content
				// For now, we just fill the window with a solid color
				//FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
				EndPaint(hwnd, &ps);
			}
			break;
		case WM_CHAR:
			// Handle character input
			switch(wParam) {
				case 'q':
				case 'Q':
				case VK_ESCAPE:
					PostQuitMessage(0);
					break;
				case 'W':
				case 'w':
					MessageBeep((UINT)-1); // Example action for 'W' key
					break;
				default:
					ch = (TCHAR)wParam;
					InvalidateRect(hwnd, NULL, TRUE);
					break;
			}
			break;
		default:
			return DefWindowProc(hwnd, msg, wParam, lParam);
	}
	return 0;
}