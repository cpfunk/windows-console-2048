//Written by Christopher Funk 1/01/2025

#ifndef FUNCURSES_H
#define FUNCURSES_H

#include <iostream>
#include <windows.h>
#include <format>
#include <string>
#include <vector>

#define SINGLE_BORDER 0
#define DOUBLE_BORDER 1

struct border_chars {
  char tl_corner;
  char tr_corner;
  char bl_corner;
  char br_corner;
  char h_border;
  char v_border;
  char cross;
  char l_tee;
  char r_tee;
  char t_tee;
  char b_tee;
};

enum double_border_chars
{
  TL_DBORDER  = 201,
  TR_DBORDER  = 187,
  BL_DBORDER  = 200,
  BR_DBORDER  = 188,
  H_DBORDER   = 205,
  V_DBORDER   = 186,
  DCROSS      = 206,
  L_DTEE      = 204,
  R_DTEE      = 185,
  T_DTEE      = 203,
  B_DTEE      = 202
};

enum single_border_chars
{
  TL_BORDER   = 218,
  TR_BORDER   = 191,
  BL_BORDER   = 192,
  BR_BORDER   = 217,
  H_BORDER    = 196,
  V_BORDER    = 179,
  CROSS       = 197,
  L_TEE       = 195,
  R_TEE       = 180,
  T_TEE       = 194,
  B_TEE       = 193
};

enum font_colors
{
  White   = 37,
  RED     = 31,
  GREEN   = 32,
  YELLOW  = 33,
  BLUE    = 34,
  MAGENTA = 35,
  CYAN    = 36
};

border_chars set_borderType(int border_type);

void begin_funcurses(bool show_cursor = false);

void end_funcurses();

inline void clear_terminal() { system("CLS"); }


struct Dimension {
	int rows;
	int cols;
};

struct Margin {
	int top;
	int left;
};

Dimension getTerminalDimensions();

class Term_win {
protected:
	Dimension m_win_sz;
	Margin m_win_margin;
public:
	/* Constructors */
	Term_win();

	Term_win(Dimension size);

	Term_win(int num_rows, int num_cols);

	Term_win(int left, int top, int num_rows, int num_cols);
	/* Window Dimensions */
	int rows();

	int cols();
	/* Member Functions */
	void set_color(int color);

	void reset_color();

	bool putc_at(short x, short y, char out);

	template<typename... Args>
	void print_at(int x, int y, const std::string& fmt, Args&&... args) {
		std::string buffer = vformat(fmt, std::make_format_args(args...));
		puts_at(x, y, buffer);
	}


	void puts_at(int x, int y, const std::string& str);

	void draw_border(int border_type);

private:
	inline bool m_setCursorPosition(short x, short y);
};

#endif // !FUNCURSES_H