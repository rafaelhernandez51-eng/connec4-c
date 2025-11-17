#include <stdio.h>
#include "board.h"
#include "game.h"

static void flushInput(void) {
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {}
}

int main(void) {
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

        while (!isFull(0)) {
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
                printf("Player %c wins!\n", currentPlayer);
                break;
            }

            if (isFull(0)) {
                printf("Board is full. It's a tie!\n");
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    } else {
        printf("Play vs computer is not implemented yet.\n");
        // TODO: Implement AI mode
    }

    return 0;
}