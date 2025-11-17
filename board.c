#include <stdio.h>
#include "board.h"

char board[ROWS][COLS];

void initBoard(void) {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            board[r][c] = ' ';
}

void printBoard(void) {
    printf("\n   ");
    for (int c = 0; c < COLS; ++c) printf(" %d  ", c + 1);
    printf("\n  +");
    for (int c = 0; c < COLS; ++c) printf("---+");
    printf("\n");

    for (int r = 0; r < ROWS; ++r) {
        printf(" %d|", r + 1);
        for (int c = 0; c < COLS; ++c) {
            printf(" %c |", board[r][c]);
        }
        printf("\n  +");
        for (int c = 0; c < COLS; ++c) printf("---+");
        printf("\n");
    }
    printf("\n");
}

int dropPiece(int col, char symbol) {
    if (col < 1 || col > COLS) return 0;
    int c = col - 1;
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][c] == ' ') {
            board[r][c] = symbol;
            return 1;
        }
    }
    return 0;
}

int isFull(int col) {
    if (col == 0) {
        for (int c = 0; c < COLS; ++c)
            if (board[0][c] == ' ') return 0;
        return 1;
    }
    if (col < 1 || col > COLS) return 1;
    return board[0][col - 1] != ' ';
}