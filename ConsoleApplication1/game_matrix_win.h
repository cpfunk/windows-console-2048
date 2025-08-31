//Written by Christopher Funk 1/01/2025

#ifndef GAME_MATRIX_WIN_H
#define GAME_MATRIX_WIN_H

#include <iostream>
#include <windows.h>
#include <format>
#include <string>
#include <vector>
#include "funcurses.h"

class Game_matrix_win : public Term_win {
private:
	int m_matrix_sz;
public:
	Game_matrix_win(int m, int border_style);

	void draw_matrix(const std::vector<std::vector<int>>& matrix);

	void pick_color(int val);

	void print_gameOver();

  void print_gameWon();

private:
	void draw_grid(int size, int border_type);
};

#endif //!GAME_MATRIX_WIN_H