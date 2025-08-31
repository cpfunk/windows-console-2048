//Written by Christopher Funk 1/01/2025

#include <iostream>
#include <windows.h>
#include <format>
#include <string>
#include <vector>

#include "funcurses.h"

using namespace std;

/*** Global vairables ***/
CONSOLE_SCREEN_BUFFER_INFO csbi;
CONSOLE_CURSOR_INFO cursor_info;
const HANDLE output_handle = GetStdHandle(STD_OUTPUT_HANDLE);

//utility function for easily selecting double line or single line border charictars 
border_chars set_borderType(int border_type)
{
  border_chars singleBorderChar = { 0 };
  border_chars doubleBorderChar = { 0 };

  singleBorderChar.tl_corner = TL_BORDER;
  singleBorderChar.tr_corner = TR_BORDER;
  singleBorderChar.br_corner = BR_BORDER;
  singleBorderChar.bl_corner = BL_BORDER;
  singleBorderChar.h_border = H_BORDER;
  singleBorderChar.v_border = V_BORDER;
  singleBorderChar.cross = CROSS;
  singleBorderChar.l_tee = L_TEE;
  singleBorderChar.r_tee = R_TEE;
  singleBorderChar.t_tee = T_TEE;
  singleBorderChar.b_tee = B_TEE;

  doubleBorderChar.tl_corner = TL_DBORDER;
  doubleBorderChar.tr_corner = TR_DBORDER;
  doubleBorderChar.br_corner = BR_DBORDER;
  doubleBorderChar.bl_corner = BL_DBORDER;
  doubleBorderChar.h_border = H_DBORDER;
  doubleBorderChar.v_border = V_DBORDER;
  doubleBorderChar.cross = DCROSS;
  doubleBorderChar.l_tee = L_DTEE;
  doubleBorderChar.r_tee = R_DTEE;
  doubleBorderChar.t_tee = T_DTEE;
  doubleBorderChar.b_tee = B_DTEE;

  switch (border_type) {
  case 1:
    return doubleBorderChar;
  default:
    return singleBorderChar;
  }
}

/*** Global function definitions  ***/
void begin_funcurses(bool show_cursor) // hide cursor by default
{
  clear_terminal();
	GetConsoleCursorInfo(output_handle, &cursor_info);
	cursor_info.bVisible = show_cursor;
	SetConsoleCursorInfo(output_handle, &cursor_info);

	// get screen buffer info
	GetConsoleScreenBufferInfo(output_handle, &csbi);
	// get current window height
	short win_height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	short scrn_buffer_width = csbi.dwSize.X;
	COORD new_size = { scrn_buffer_width, win_height };

	// set the new screen buffer dimensions
	int Status = SetConsoleScreenBufferSize(output_handle, new_size);
	if (Status == 0) {
		cout << "SetConsoleScreenBufferSize() failure: " << GetLastError() << endl;
		exit(Status);
	}
}

void end_funcurses() {
	clear_terminal();
}

Dimension getTerminalDimensions() {
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	Dimension terminalSize;
	terminalSize.rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	terminalSize.cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	return terminalSize;
}

inline bool setCursorPosition(short x, short y) {
	return SetConsoleCursorPosition(output_handle, { x, y });
}

/*** Term_win function definitions ***/
/* Constructors */
Term_win::Term_win() : m_win_sz{ getTerminalDimensions() }, m_win_margin{ 0, 0 } {}
Term_win::Term_win(Dimension size) : m_win_sz{ size }, m_win_margin{ 0, 0 } {}
Term_win::Term_win(int num_rows, int num_cols) : m_win_sz{ num_rows, num_cols }, m_win_margin{ 0, 0 } {}
Term_win::Term_win(int left, int top, int num_rows, int num_cols) : m_win_sz{ num_rows, num_cols }, m_win_margin{ left, top } {}
/* Window Dimensions */
int Term_win::rows() { return m_win_sz.rows; }
int Term_win::cols() { return m_win_sz.cols; }
/* Member Functions */
void Term_win::set_color(int color) {

  // Set the text color
	switch (color) {
	case RED:
    SetConsoleTextAttribute(output_handle, FOREGROUND_RED);
		break;
	case GREEN:
    SetConsoleTextAttribute(output_handle, FOREGROUND_GREEN);
		break;
	case YELLOW:
    SetConsoleTextAttribute(output_handle, FOREGROUND_RED | FOREGROUND_GREEN);
		break;
	case BLUE:
    SetConsoleTextAttribute(output_handle, FOREGROUND_BLUE);
		break;
	case MAGENTA:
    SetConsoleTextAttribute(output_handle, FOREGROUND_BLUE | FOREGROUND_RED);
		break;
  case CYAN:
    SetConsoleTextAttribute(output_handle, FOREGROUND_GREEN | FOREGROUND_BLUE);
		break;
	default:
    SetConsoleTextAttribute(output_handle, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
		break;
	}
}

void Term_win::reset_color() {
  set_color(White);
}

bool Term_win::putc_at(short x, short y, char out) {
	bool did_set = m_setCursorPosition(x, y);
	cout << out;
	return did_set;
}

void Term_win::puts_at(int x, int y, const string& str) {
	m_setCursorPosition(x, y);
	for (auto& ch : str) {
		switch (ch) {
		case '\n':
			y++;
			m_setCursorPosition(x, y);
			break;
		default:
			cout << ch;
		}
	}
}

void Term_win::draw_border(int border_type) {
  border_chars borderChars = {0};

	// draw horizontal edges
	int l_edge = 0;
	int r_edge = cols() - 1;
	for (int y = 0; y < rows(); y++) {
		putc_at(l_edge, y, borderChars.v_border);
		putc_at(r_edge, y, borderChars.v_border);
	}
	int t_edge = 0;
	int b_edge = rows() - 1;
	// draw top vertical edge
	m_setCursorPosition(0, t_edge);
	for (int x = 0; x < cols(); x++) {
		cout << borderChars.h_border;
	}
	// draw bottom vertical edge
	m_setCursorPosition(0, b_edge);
	for (int x = 0; x < cols(); x++) {
		cout << borderChars.h_border;
	}
	// draw corners
	putc_at(l_edge, t_edge, borderChars.tl_corner);
	putc_at(r_edge, t_edge, borderChars.tr_corner);
	putc_at(r_edge, b_edge, borderChars.br_corner);
	putc_at(l_edge, b_edge, borderChars.bl_corner);
}

inline bool Term_win::m_setCursorPosition(short x, short y) {
	return setCursorPosition(x + m_win_margin.left, y + m_win_margin.top);
}

