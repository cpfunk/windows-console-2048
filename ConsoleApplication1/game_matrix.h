//Written by Christopher Funk 1/01/2025

#ifndef GAME_MATRIX_H
#define GAME_MATRIX_H

#include <iostream>
#include <vector>
#include <random>

#define GAME_NOT_OVER 0
#define GAME_LOST 1
#define GAME_WON 2

class Game_matrix {
private:
	std::vector<std::vector<int>> matrix;
	int m_score;
	int m_zerocnt;
	int m_size;
  bool m_2048_reached = false;

public:
	Game_matrix(int m);

	int zero_cnt() const;

	int score() const;

	auto begin() const;

	auto end() const;

	const std::vector<std::vector<int>>& vect();

  int game_over();

	bool add_rand_elem();

	void shift_up();

	void shift_dn();

	void shift_l();

	void shift_r();

private:
	bool shift(int direct);

	bool shift_col(int col, int direct);

	bool shift_row(int row, int direct);

	bool	shift_elem(int row, int col, int direct);

	bool sum(int direct);

	void sum_elems(int row1, int col1, int row2, int col2);

	bool can_shift(int row, int col) const;

	bool can_sum(int row1, int col1, int row2, int col2);

	bool out_of_bounds(int row, int col) const;

	int two_or_four();
};

#endif