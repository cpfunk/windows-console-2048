#include <iostream>
#include <vector>
#include <random>

#include "game_matrix.h"

#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

using namespace std;

Game_matrix::Game_matrix(int m) : m_size{ m }, m_zerocnt{ m * m }, m_score{ 0 } {
	matrix.resize(m, vector<int>(m));
	for (int i = 0; i < (m * m) / 8; i++) add_rand_elem();
}

int Game_matrix::zero_cnt() const { return m_zerocnt; }

int Game_matrix::score() const { return m_score; }
auto Game_matrix::begin() const { return matrix.begin(); }

auto Game_matrix::end() const { return matrix.end(); }

const vector<vector<int>>& Game_matrix::vect() { return matrix; }

int Game_matrix::game_over() {
	bool notAtBottomEdge, notAtRightEdge;
	int valBelow, valRight;

	if (m_2048_reached == true)
  {
    return GAME_WON;
  }
  else if (m_zerocnt != 0)
  {
    return GAME_NOT_OVER;
  }
  else
  {
	  for (int row = 0; row < m_size; row++) {
		  for (int col = 0; col < m_size; col++) {

			  notAtBottomEdge = (row != m_size - 1);
			  notAtRightEdge = (col != m_size - 1);

			  valBelow = notAtBottomEdge ? matrix[row + 1][col] :  0;
			  valRight = notAtRightEdge ? matrix[row][col + 1] : 0;

        //check if current element is equal in value to the element below it
			  if (matrix[row][col] == valBelow) return GAME_NOT_OVER;
        //check if current element is equal in value to the element to the right of it
        if (matrix[row][col] == valRight) return GAME_NOT_OVER;
		  }
	  }
  }

	return GAME_LOST;
}



bool Game_matrix::add_rand_elem() {
	if (m_zerocnt == 0) return 0;
	random_device rand_dev;
	mt19937 rand_num_gen(rand_dev());
	uniform_int_distribution<mt19937::result_type> dist(0, m_zerocnt - 1);
	int end = dist(rand_num_gen);
	int start = 0;

	for (auto& row : matrix) {
		for (auto& i : row) {
			if (i != 0) continue;

			if (start == end) {
				i = two_or_four();
				m_zerocnt--;
				return 1;
			}
			else
				start++;
		}
	}
}

void Game_matrix::shift_up() {
	bool did_move = 0;
	did_move |= shift(UP);
	did_move |= sum(UP);
	if (did_move) add_rand_elem();
}

void Game_matrix::shift_dn() {
	bool did_move = 0;
	did_move |= shift(DOWN);
	did_move |= sum(DOWN);
	if (did_move) add_rand_elem();
}

void Game_matrix::shift_l() {
	bool did_move = 0;
	did_move |= shift(LEFT);
	did_move |= sum(LEFT);
	if (did_move) add_rand_elem();
}

void Game_matrix::shift_r() {
	bool did_move = 0;
	did_move |= shift(RIGHT);
	did_move |= sum(RIGHT);
	if (did_move) add_rand_elem();
}

bool Game_matrix::shift(int direct) {
	bool did_move = 0;
	for (int i = 0; i < m_size; i++) {
		switch (direct) {
		case UP:
			did_move |= shift_col(i, UP);
			break;
		case DOWN:
			did_move |= shift_col(i, DOWN);
			break;
		case LEFT:
			did_move |= shift_row(i, LEFT);
			break;
		case RIGHT:
			did_move |= shift_row(i, RIGHT);
			break;
		}
	}
	return did_move;
}

bool Game_matrix::shift_col(int col, int direct) {
	bool did_move = false;
	int row;
	switch (direct) {
	case UP:
		row = 0;
		while (row != m_size) {
			did_move |= shift_elem(row, col, UP);
			row++;
		}
		break;
	case DOWN:
		row = m_size - 1;
		while (row != -1) {
			did_move |= shift_elem(row, col, DOWN);
			row--;
		}
		break;
	}
	return did_move;
}

bool Game_matrix::shift_row(int row, int direct) {
	bool did_move = false;
	int col;
	switch (direct) {
	case LEFT:
		col = 0;
		while (col != m_size) {
			did_move |= shift_elem(row, col, LEFT);
			col++;
		}
		break;
	case RIGHT:
		col = m_size - 1;
		while (col != -1) {
			did_move |= shift_elem(row, col, RIGHT);
			col--;
		}
		break;
	}
	return did_move;
}

bool	Game_matrix::shift_elem(int row, int col, int direct) {
	if (can_shift(row, col)) return 0;
	bool did_move = false;
	switch (direct) {
	case UP:
		while (can_shift(row - 1, col)) {
			matrix[row - 1][col] = matrix[row][col];
			matrix[row][col] = 0;
			did_move = true;
			row--;
		}
		break;
	case DOWN:
		while (can_shift(row + 1, col)) {
			matrix[row + 1][col] = matrix[row][col];
			matrix[row][col] = 0;
			did_move = true;
			row++;
		}
		break;
	case LEFT:
		while (can_shift(row, col - 1)) {
			matrix[row][col - 1] = matrix[row][col];
			matrix[row][col] = 0;
			did_move = true;
			col--;
		}
		break;
	case RIGHT:
		while (can_shift(row, col + 1)) {
			matrix[row][col + 1] = matrix[row][col];
			matrix[row][col] = 0;
			did_move = true;
			col++;
		}
		break;
	}
	return did_move;
}

bool Game_matrix::sum(int direct) {
	switch (direct) {
	case UP:
		for (int row = 0; row < m_size; row++) {
			for (int col = 0; col < m_size; col++) {
				sum_elems(row, col, row - 1, col);
			}
		}
		break;
	case DOWN:
		for (int row = m_size - 1; row >= 0; row--) {
			for (int col = 0; col < m_size; col++) {
				sum_elems(row, col, row + 1, col);
			}
		}
		break;
	case LEFT:
		for (int row = 0; row < m_size; row++) {
			for (int col = 0; col < m_size; col++) {
				sum_elems(row, col, row, col - 1);
			}
		}
		break;
	case RIGHT:
		for (int row = 0; row < m_size; row++) {
			for (int col = m_size - 1; col >= 0; col--) {
				sum_elems(row, col, row, col + 1);
			}
		}
		break;
	}
	return shift(direct);
}

void Game_matrix::sum_elems(int row1, int col1, int row2, int col2) {
	if (can_sum(row1, col1, row2, col2)) {
		matrix[row2][col2] *= 2;
		matrix[row1][col1] = 0;
		m_score += matrix[row2][col2];
		m_zerocnt++;

    //check if element is equal to 2048
    if (matrix[row2][col2] == 2048)
    {
      m_2048_reached = true;
    }
	}
}

bool Game_matrix::can_shift(int row, int col) const {
	if (out_of_bounds(row, col)) return 0;
	return matrix[row][col] == 0;
}

bool Game_matrix::can_sum(int row1, int col1, int row2, int col2) {
	return !out_of_bounds(row2, col2) && matrix[row1][col1] != 0 && matrix[row1][col1] == matrix[row2][col2];
}

bool Game_matrix::out_of_bounds(int row, int col) const {
	return row >= m_size || col >= m_size || row < 0 || col < 0;
}

int Game_matrix::two_or_four() {
	srand(time(NULL));
	int num = rand() % 10;
	if (num >= 0 && num < 9) return 2;
	return 4;
}