#include <iostream>
#include <windows.h>
#include <format>
#include <string>
#include <vector>

#include "game_matrix_win.h"

// dimension of whitespace inside grid squares
#define SQUARE_WIDTH 5
#define SQUARE_HEIGHT 2
// size of entire grid
#define GRID_H(m) (h * m + 1)
#define GRID_W(m) (w * m + 1)
// used dimensions
const int h = SQUARE_HEIGHT + 1;
const int w = SQUARE_WIDTH + 1;

using namespace std;

Game_matrix_win::Game_matrix_win(int m, int border_style) : m_matrix_sz{ m } {
	Dimension termSize = getTerminalDimensions();
	m_win_sz = { GRID_W(m), GRID_H(m) };
	m_win_margin.left = (termSize.cols - GRID_W(m)) / 2;
	m_win_margin.top = (termSize.rows - GRID_H(m)) / 2;
	draw_grid(m, border_style);
}

void Game_matrix_win::draw_matrix(const vector<vector<int>>& matrix) {
	COORD numPosition;
	COORD spacePosition;
	string elem_val;
	int color;

	for (int row = 0; row < matrix.size(); row++) {
		for (int col = 0; col < matrix.size(); col++) {
			elem_val = to_string(matrix[row][col]);
			//erase previous value
			spacePosition.X = w * col + 1;
			spacePosition.Y = h * row + 2;
			print_at(spacePosition.X, spacePosition.Y, "     ");
			if (matrix[row][col] != 0) {
				numPosition.X = w * col + 3 - (short)elem_val.length() / 2;
				numPosition.Y = h * row + 2;
				pick_color(matrix[row][col]);
				puts_at(numPosition.X, numPosition.Y, elem_val);
				reset_color();
			}
		}
	}
}

void Game_matrix_win::pick_color(int val) {
	if (val == 32) {
		set_color(BLUE);
	}
	else if (val == 64) {
		set_color(CYAN);
	}
	else if (val == 128) {
		set_color(GREEN);
	}
	else if (val == 256) {
		set_color(YELLOW);
	}
	else if (val == 512) {
		set_color(MAGENTA);
	}
	else if (val > 512) {
		set_color(RED);
	}
}


void Game_matrix_win::print_gameOver() {
	string game_over = " Game Over ";
	print_at((GRID_W(m_matrix_sz) - game_over.length()) / 2, GRID_H(m_matrix_sz) / 2, game_over);
}

void Game_matrix_win::print_gameWon() {
  string game_won = " Game Won ";
  print_at((GRID_W(m_matrix_sz) - game_won.length()) / 2, GRID_H(m_matrix_sz) / 2, game_won);
}

void Game_matrix_win::draw_grid(int size, int border_type) {
  border_chars borderChars = set_borderType(border_type);

	int gridHeight = GRID_H(size);
	int gridWidth = GRID_W(size);

	for (int row = 0; row < gridHeight; row++) {
		for (int col = 0; col < gridWidth; col++) {

			// draw horizontal gridlines
			if (!(row % h))
				putc_at(col, row, borderChars.h_border);

			// draw vertical gridlines
			if (!(col % w))
				putc_at(col, row, borderChars.v_border);

			// draw gridline intersections
			if (!(row % h) && !(col % w))
				putc_at(col, row, borderChars.cross);

			// draw border gridline intersections
			if (col == 0 && !(row % h))
				putc_at(col, row, borderChars.l_tee);
			else if (row == 0 && !(col % w))
				putc_at(col, row, borderChars.t_tee);
			else if (row == gridHeight - 1 && !(col % w))
				putc_at(col, row, borderChars.b_tee);
			else if (col == gridWidth - 1 && !(row % h))
				putc_at(col, row, borderChars.r_tee);

			// draw corners
			if (row == 0 && col == 0)
				putc_at(col, row, borderChars.tl_corner);
			else if (row == 0 && col == gridWidth - 1)
				putc_at(col, row, borderChars.tr_corner);
			else if (row == gridHeight - 1 && col == 0)
				putc_at(col, row, borderChars.bl_corner);
			else if (row == gridHeight - 1 && col == gridWidth - 1)
				putc_at(col, row, borderChars.br_corner);
		}
	}
}