#include <iostream>
#include <queue>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

const int ROW_COUNT = 9;
const int COLUMN_COUNT = 9;
const int MINE_COUNT = 6;

enum CellState { CLOSED, OPENED, FLAGGED };

enum GameStatus { PLAYING, WON, LOST };

struct Cell {
  CellState state = CLOSED;
  bool hasMine = false;
  int neighborMines = 0;
};

Cell board[ROW_COUNT][COLUMN_COUNT];
int openedCellsCount = 0;
bool minesPlaced = false;
GameStatus gameStatus = PLAYING;

bool isInsideBoard(int row, int column) {
  return row >= 0 && row < ROW_COUNT && column >= 0 && column < COLUMN_COUNT;
}

void placeRandomMines(int firstRow, int firstColumn) {
  vector<pair<int, int>> availableCells;
  for (int row = 0; row < ROW_COUNT; row++) {
    for (int column = 0; column < COLUMN_COUNT; column++) {
      if (row != firstRow || column != firstColumn) {
        availableCells.push_back({ row, column });
      }
    }
  }

  mt19937 randomGenerator(random_device{}());
  shuffle(availableCells.begin(), availableCells.end(), randomGenerator);

  for (int i = 0; i < MINE_COUNT; i++) {
    board[availableCells[i].first][availableCells[i].second].hasMine = true;
  }
  minesPlaced = true;
}

void calculateNeighborMines() {
  for (int row = 0; row < ROW_COUNT; row++) {
    for (int column = 0; column < COLUMN_COUNT; column++) {
      if (board[row][column].hasMine) continue;

      int count = 0;
      for (int rowShift = -1; rowShift <= 1; rowShift++) {
        for (int columnShift = -1; columnShift <= 1; columnShift++) {
          int neighborRow = row + rowShift;
          int neighborColumn = column + columnShift;
          if (isInsideBoard(neighborRow, neighborColumn) &&
            board[neighborRow][neighborColumn].hasMine) {
            count++;
          }
        }
      }
      board[row][column].neighborMines = count;
    }
  }
}

void printBoard(bool showMines) {
  cout << "\n   ";
  for (int column = 1; column <= COLUMN_COUNT; column++) cout << column << ' ';
  cout << '\n';

  for (int row = 0; row < ROW_COUNT; row++) {
    cout << row + 1 << "  ";
    for (int column = 0; column < COLUMN_COUNT; column++) {
      const Cell& cell = board[row][column];
      char symbol = '#';
      if (showMines) {
        if (cell.hasMine) symbol = '*';
        else symbol = (cell.neighborMines == 0) ? '.' : '0' + cell.neighborMines;
      }
      else if (cell.state == FLAGGED) {
        symbol = 'F';
      }
      else if (cell.state == OPENED) {
        symbol = (cell.neighborMines == 0) ? '.' : '0' + cell.neighborMines;
      }
      cout << symbol << ' ';
    }
    cout << '\n';
  }
}

void openCellsFrom(int startRow, int startColumn) {
  queue<pair<int, int>> cellsToProcess;

  board[startRow][startColumn].state = OPENED;
  openedCellsCount++;
  cellsToProcess.push({ startRow, startColumn });

  while (!cellsToProcess.empty()) {
    pair<int, int> current = cellsToProcess.front();
    cellsToProcess.pop();

    if (board[current.first][current.second].neighborMines != 0) continue;

    for (int rowShift = -1; rowShift <= 1; rowShift++) {
      for (int columnShift = -1; columnShift <= 1; columnShift++) {
        int neighborRow = current.first + rowShift;
        int neighborColumn = current.second + columnShift;

        if (!isInsideBoard(neighborRow, neighborColumn)) continue;

        Cell& neighbor = board[neighborRow][neighborColumn];
        if (neighbor.state != CLOSED) continue;

        neighbor.state = OPENED;
        openedCellsCount++;
        cellsToProcess.push({ neighborRow, neighborColumn });
      }
    }
  }
}

void handleCommand(char command, int row, int column) {
  if (!isInsideBoard(row, column)) {
    cout << "No such cell.\n";
    return;
  }

  Cell& chosenCell = board[row][column];

  if (chosenCell.state == OPENED) {
    cout << "Cell is already open.\n";
    return;
  }

  if (command == 'f') {
    chosenCell.state = (chosenCell.state == FLAGGED) ? CLOSED : FLAGGED;
  }
  else if (command == 'o') {
    if (chosenCell.state == FLAGGED) {
      cout << "Remove the flag first.\n";
      return;
    }

    if (!minesPlaced) {
      placeRandomMines(row, column);
      calculateNeighborMines();
    }

    if (chosenCell.hasMine) {
      gameStatus = LOST;
      return;
    }

    openCellsFrom(row, column);

    if (openedCellsCount == ROW_COUNT * COLUMN_COUNT - MINE_COUNT) {
      gameStatus = WON;
    }
  }
  else {
    cout << "Unknown command. Use o or f.\n";
  }
}

int main() {
  cout << "o row column - open, f row column - flag\n";

  while (gameStatus == PLAYING) {
    printBoard(false);

    char command;
    int row, column;
    cout << "> ";
    if (!(cin >> command >> row >> column)) return 0;

    handleCommand(command, row - 1, column - 1);
  }

  printBoard(true);
  if (gameStatus == WON) {
    cout << "You won!\n";
  }
  else {
    cout << "You hit a mine. Game over.\n";
  }
  return 0;
}
