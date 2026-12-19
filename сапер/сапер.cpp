#include <iostream>
#include <queue>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

const int ROWS = 9;
const int COLUMNS = 9;
const int MINES = 6;

enum CellState { CLOSED, OPENED, FLAGGED };

struct Cell {
  CellState state = CLOSED;
  bool hasMine = false;
  int neighborMines = 0;
};

Cell board[ROWS][COLUMNS];
int openedCount = 0;
bool minesPlaced = false;
bool gameOver = false;
bool playerWon = false;

bool isInside(int row, int column) {
  return row >= 0 && row < ROWS && column >= 0 && column < COLUMNS;
}

// Randomly place mines, except on the first chosen cell
void placeMines(int firstRow, int firstColumn) {
  vector<pair<int, int>> freeCells;
  for (int row = 0; row < ROWS; row++)
    for (int column = 0; column < COLUMNS; column++)
      if (row != firstRow || column != firstColumn)
        freeCells.push_back({ row, column });

  mt19937 generator(random_device{}());
  shuffle(freeCells.begin(), freeCells.end(), generator);

  for (int i = 0; i < MINES; i++)
    board[freeCells[i].first][freeCells[i].second].hasMine = true;

  // Count mines around every safe cell
  for (int row = 0; row < ROWS; row++) {
    for (int column = 0; column < COLUMNS; column++) {
      for (int dRow = -1; dRow <= 1; dRow++)
        for (int dColumn = -1; dColumn <= 1; dColumn++) {
          int nRow = row + dRow, nColumn = column + dColumn;
          if (isInside(nRow, nColumn) && board[nRow][nColumn].hasMine)
            board[row][column].neighborMines++;
        }
    }
  }
  minesPlaced = true;
}

char cellSymbol(const Cell& cell, bool revealAll) {
  if (revealAll && cell.hasMine) return '*';
  if (!revealAll && cell.state == FLAGGED) return 'F';
  if (!revealAll && cell.state == CLOSED) return '#';
  return cell.neighborMines == 0 ? '.' : '0' + cell.neighborMines;
}

void printBoard(bool revealAll) {
  cout << "\n   ";
  for (int column = 1; column <= COLUMNS; column++) cout << column << ' ';
  cout << '\n';
  for (int row = 0; row < ROWS; row++) {
    cout << row + 1 << "  ";
    for (int column = 0; column < COLUMNS; column++)
      cout << cellSymbol(board[row][column], revealAll) << ' ';
    cout << '\n';
  }
}

// Open a cell; if it has no mines around, open the whole empty area
void openCell(int row, int column) {
  queue<pair<int, int>> toCheck;
  board[row][column].state = OPENED;
  openedCount++;
  toCheck.push({ row, column });

  while (!toCheck.empty()) {
    auto [currentRow, currentColumn] = toCheck.front();
    toCheck.pop();
    if (board[currentRow][currentColumn].neighborMines != 0) continue;

    for (int dRow = -1; dRow <= 1; dRow++)
      for (int dColumn = -1; dColumn <= 1; dColumn++) {
        int nRow = currentRow + dRow, nColumn = currentColumn + dColumn;
        if (isInside(nRow, nColumn) && board[nRow][nColumn].state == CLOSED) {
          board[nRow][nColumn].state = OPENED;
          openedCount++;
          toCheck.push({ nRow, nColumn });
        }
      }
  }
}

void handleCommand(char command, int row, int column) {
  if (!isInside(row, column) || (command != 'o' && command != 'f')) {
    cout << "Wrong command.\n";
    return;
  }
  Cell& cell = board[row][column];
  if (cell.state == OPENED) {
    cout << "Cell is already open.\n";
    return;
  }

  if (command == 'f') {
    cell.state = (cell.state == FLAGGED) ? CLOSED : FLAGGED;
    return;
  }

  if (cell.state == FLAGGED) {
    cout << "Remove the flag first.\n";
    return;
  }
  if (!minesPlaced) placeMines(row, column);

  if (cell.hasMine) {
    gameOver = true;
    return;
  }
  openCell(row, column);
  if (openedCount == ROWS * COLUMNS - MINES) {
    gameOver = true;
    playerWon = true;
  }
}

int main() {
  cout << "o row column - open, f row column - flag\n";

  while (!gameOver) {
    printBoard(false);
    char command;
    int row, column;
    cout << "> ";
    if (!(cin >> command >> row >> column)) return 0;
    handleCommand(command, row - 1, column - 1);
  }

  printBoard(true);
  cout << (playerWon ? "You won!\n" : "You hit a mine. Game over.\n");
}
