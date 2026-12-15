#include <iostream>

using namespace std;

const int ROW_COUNT = 9;
const int COLUMN_COUNT = 9;

enum CellState { CLOSED, OPENED, FLAGGED };

struct Cell {
  CellState state = CLOSED;
  bool hasMine = false;
  int neighborMines = 0;
};

Cell board[ROW_COUNT][COLUMN_COUNT];

void printBoard(bool showMines) {
  cout << "\n   ";
  for (int column = 1; column <= COLUMN_COUNT; column++) cout << column << ' ';
  cout << '\n';

  for (int row = 0; row < ROW_COUNT; row++) {
    cout << row + 1 << "  ";
    for (int column = 0; column < COLUMN_COUNT; column++) {
      const Cell& cell = board[row][column];
      char symbol = '#';
      if (showMines && cell.hasMine) {
        symbol = '*';
      } else if (cell.state == FLAGGED) {
        symbol = 'F';
      } else if (cell.state == OPENED) {
        symbol = (cell.neighborMines == 0) ? '.' : '0' + cell.neighborMines;
      }
      cout << symbol << ' ';
    }
    cout << '\n';
  }
}

int main() {
  printBoard(false);
  return 0;
}