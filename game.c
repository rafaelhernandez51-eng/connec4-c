#include "board.h"
#include "game.h"

int checkWin(char s) {
    // Horizontal
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 4; ++c)
            if (board[r][c] == s && board[r][c+1] == s &&
                board[r][c+2] == s && board[r][c+3] == s)
                return 1;

    // Vertical
    for (int r = 0; r <= ROWS - 4; ++r)
        for (int c = 0; c < COLS; ++c)
            if (board[r][c] == s && board[r+1][c] == s &&
                board[r+2][c] == s && board[r+3][c] == s)
                return 1;

    // Diagonal down-right
    for (int r = 0; r <= ROWS - 4; ++r)
        for (int c = 0; c <= COLS - 4; ++c)
            if (board[r][c] == s && board[r+1][c+1] == s &&
                board[r+2][c+2] == s && board[r+3][c+3] == s)
                return 1;

    // Diagonal up-right
    for (int r = 3; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 4; ++c)
            if (board[r][c] == s && board[r-1][c+1] == s &&
                board[r-2][c+2] == s && board[r-3][c+3] == s)
                return 1;

    return 0;
}