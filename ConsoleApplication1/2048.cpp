#include <conio.h>
#include <windows.h>
#include "funcurses.h"
#include "game_matrix_win.h"
#include "game_matrix.h"

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77

using namespace std;

bool quitKeyPressed(char lastKeyPressed);

int main() {
  begin_funcurses();
  Term_win main_win;
  bool quitKeySelected = false;
  char lastKeyPressed;
  int m = 4;
  Game_matrix gameMatrix(m);
  Game_matrix_win game_win(m, DOUBLE_BORDER);
  main_win.draw_border(DOUBLE_BORDER);
  main_win.print_at((main_win.cols() - (int)strlen(" 2048 ")) / 2, 0, " 2048 ");
  main_win.print_at(1, main_win.rows() - 2, "(Q)Exit");
  game_win.draw_matrix(gameMatrix.vect());
  game_win.print_at(0, -1, "Score: {}", gameMatrix.score());
  while (1) {
    switch (gameMatrix.game_over()) {
      case GAME_NOT_OVER:
        lastKeyPressed = _getch();

        switch (lastKeyPressed) {
          case KEY_UP:
            gameMatrix.shift_up();
            break;
          case KEY_DOWN:
            gameMatrix.shift_dn();
            break;
          case KEY_LEFT:
            gameMatrix.shift_l();
            break;
          case KEY_RIGHT:
            gameMatrix.shift_r();
            break;
        }

        //check if quit key was pressed
        if (quitKeyPressed(lastKeyPressed))
        {
          quitKeySelected = true;
        }

        game_win.draw_matrix(gameMatrix.vect());
        game_win.print_at(0, -1, "Score: {}", gameMatrix.score());
        break;
      case GAME_LOST:
        game_win.print_gameOver();
        lastKeyPressed = _getch();
        //check if quit key not pressed
        if (quitKeyPressed(lastKeyPressed))
        {
          quitKeySelected = true;
        }
        break;
      case GAME_WON:
        game_win.print_gameWon();
        lastKeyPressed = _getch();
        //check if quit key not pressed
        if (quitKeyPressed(lastKeyPressed))
        {
          quitKeySelected = true;
        }
    }

    //check if quit key was pressed
    if (quitKeySelected)
    {
      end_funcurses();
      return 0;
    }
  }
}

bool quitKeyPressed(char lastKeyPressed)
{
  if (lastKeyPressed == 'Q' || lastKeyPressed == 'q')
  {
    return true;
  }
  else
  {
    return false;
  }
}