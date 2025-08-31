/*// get screen size
int screen_width = GetSystemMetrics(SM_CXSCREEN);
int screen_height = GetSystemMetrics(SM_CYSCREEN);
// move window to center of screen and resize
HWND hwnd = GetConsoleWindow();
RECT rect = { (screen_width - terminalWinWidth)/2, (screen_width - terminalWinHeight)/2, (screen_width + terminalWinWidth) / 2, (screen_width + terminalWinHeight) / 2 };
MoveWindow(hwnd, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);*/