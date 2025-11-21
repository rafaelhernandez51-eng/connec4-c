#include <stdio.h>
#include "board.h"
#include "game.h"

static void flushInput(void) {
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {}
}

static void undoMove(int col) {
    if (col < 1 || col > COLS) return;
    int c = col - 1;
    // Remove the topmost piece in this column
    for (int r = 0; r < ROWS; ++r) {
        if (board[r][c] != ' ') {
            board[r][c] = ' ';
            return;
        }
    }
}

int playAgain(void) {
    char response;
    while (1) {
        printf("\nDo you want to play again? (y/n): ");
        if (scanf(" %c", &response) != 1) {
            flushInput();
            continue;
        }
        flushInput();
        if (response == 'y' || response == 'Y') {
            return 1;
        } else if (response == 'n' || response == 'N') {
            printf("Thanks for playing!\n");
            return 0;
        } else {
            printf("Invalid input. Please enter 'y' or 'n'.\n");
        }
    }
}

int main(void) {
    do {
        printf("Welcome to Connect Four!\n");

        int choice = 0;
        while (1) {
            printf("\nChoose an option:\n");
            printf("1) Play alone (two players on the same machine)\n");
            printf("2) Play against the computer\n");
            printf("Enter 1 or 2: ");

            if (scanf("%d", &choice) != 1) {
                flushInput();
                printf("Invalid input. Please enter 1 or 2.\n");
                continue;
            }
            if (choice == 1 || choice == 2) break;
            printf("Please enter 1 or 2.\n");
        }

        if (choice == 1) {
            initBoard();
            printBoard();

            char currentPlayer = 'X';
            int col = 0;
            int gameOver = 0;

            while (!gameOver && !isFull(0)) {
                printf("\nPlayer %c's turn. Enter column (1-%d): ", currentPlayer, COLS);
                if (scanf("%d", &col) != 1) {
                    flushInput();
                    printf("Invalid input. Enter a number between 1 and %d.\n", COLS);
                    continue;
                }
                if (col < 1 || col > COLS) {
                    printf("Out of range. Enter 1-%d.\n", COLS);
                    continue;
                }
                if (isFull(col)) {
                    printf("Column %d is full. Try another.\n", col);
                    continue;
                }
                if (!dropPiece(col, currentPlayer)) {
                    printf("Could not place piece. Try again.\n");
                    continue;
                }

                printBoard();

                if (checkWin(currentPlayer)) {
                    printf("\nPlayer %c wins!\n", currentPlayer);
                    gameOver = 1;
                } else {
                    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                }
            }

            if (!gameOver && isFull(0)) {
                printf("\nBoard is full. It's a tie!\n");
            }

        }else {
            initBoard();
            printBoard();

            char humanPlayer = 'X';
            char aiPlayer = 'O';
            char currentPlayer = humanPlayer;  // Track whose turn it is
            int col = 0;
            int gameOver = 0;

            printf("\nYou are player %c. Computer is player %c.\n", humanPlayer, aiPlayer);

            while (!gameOver && !isFull(0)) {
                if (currentPlayer == humanPlayer) {
                    // Human's turn
                    printf("\nYour turn. Enter column (1-%d): ", COLS);
                    if (scanf("%d", &col) != 1) {
                        flushInput();
                        printf("Invalid input.\n");
                        continue;
                    }
                    if (col < 1 || col > COLS) {
                        printf("Out of range.\n");
                        continue;
                    }
                    if (isFull(col)) {
                        printf("Column %d is full.\n", col);
                        continue;
                    }
                    if (!dropPiece(col, humanPlayer)) {
                        printf("Could not place piece.\n");
                        continue;
                    }

                    printBoard();

                    if (checkWin(humanPlayer)) {
                        printf("\nYou win!\n");
                        gameOver = 1;
                    } else {
                        currentPlayer = aiPlayer;
                    }
                } else {
                    // AI's turn
                    printf("\nComputer's turn...\n");
                    
                    int bestCol = 0;
                    
                    // Try to win
                    for (int c = 1; c <= COLS && !bestCol; c++) {
                        if (!isFull(c)) {
                            dropPiece(c, aiPlayer);
                            if (checkWin(aiPlayer)) {
                                bestCol = c;
                            }
                            undoMove(c);
                        }
                    }
                    
                    // Try to block human
                    if (!bestCol) {
                        for (int c = 1; c <= COLS && !bestCol; c++) {
                            if (!isFull(c)) {
                                dropPiece(c, humanPlayer);
                                if (checkWin(humanPlayer)) {
                                    bestCol = c;
                                }
                                undoMove(c);
                            }
                        }
                    }
                    
                    // Pick center or first available
                    if (!bestCol) {
                        int center = (COLS + 1) / 2;
                        if (!isFull(center)) {
                            bestCol = center;
                        } else {
                            for (int c = 1; c <= COLS; c++) {
                                if (!isFull(c)) {
                                    bestCol = c;
                                    break;
                                }
                            }
                        }
                    }

                    dropPiece(bestCol, aiPlayer);
                    printf("Computer plays column %d.\n", bestCol);
                    printBoard();

                    if (checkWin(aiPlayer)) {
                        printf("\nComputer wins!\n");
                        gameOver = 1;
                    } else {
                        currentPlayer = humanPlayer;
                    }
                }
            }

            if (!gameOver && isFull(0)) {
                printf("\nBoard is full. It's a tie!\n");
            }
        }

    } while (playAgain());

    return 0;
}