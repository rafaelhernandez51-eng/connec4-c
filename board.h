#ifndef BOARD_H
#define BOARD_H
#define ROWS 6
#define COLS 7

extern char board[ROWS][COLS];

void initBoard();
void printBoard();
int dropPiece(int col, char symbol);
int isFull(int col);

#endif