#include <stdio.h>
#include <stdlib.h>

#include "board.h"

void lessThanNine(int list) {
    if (list < 9) {
        printf("|%d |", list + 1);
    } else {
        printf("|%d|", list + 1);
    }
}

void printField(int rows, int cols, int revealedMineField[MAX_SIZE][MAX_SIZE],
                int mineAmount[MAX_SIZE][MAX_SIZE]) {
    printf("    ");
    for (int col = 0; col < cols; col++) {
        lessThanNine(col);
    }
    printf("\n");
    for (int row = 0; row < rows; row++) {
        lessThanNine(row);

        for (int col = 0; col < cols; col++) {
            if (revealedMineField[row][col] == -1) {
                printf("|  |");
            } else if (revealedMineField[row][col] == -2) {
                printf("|X |");
            } else {
                printf("|%d |", mineAmount[row][col]);
            }
        }

        lessThanNine(row);
        printf("\n");
    }

    printf("    ");
    for (int col = 0; col < cols; col++) {
        lessThanNine(col);
    }
    printf("\n");
}

void printFinalField(int rows, int cols,
                     int revealedMineField[MAX_SIZE][MAX_SIZE],
                     int mineAmount[MAX_SIZE][MAX_SIZE]) {
    printf("    ");
    for (int col = 0; col < cols; col++) {
        lessThanNine(col);
    }
    printf("\n");
    for (int row = 0; row < rows; row++) {
        lessThanNine(row);

        for (int col = 0; col < cols; col++) {
            if (mineAmount[row][col] == 9) {
                printf("|# |");
            } else if (revealedMineField[row][col] == -1 ||
                       revealedMineField[row][col] == -2) {
                printf("|  |");
            } else {
                printf("|%d |", mineAmount[row][col]);
            }
        }

        lessThanNine(row);
        printf("\n");
    }

    printf("    ");
    for (int col = 0; col < cols; col++) {
        lessThanNine(col);
    }
    printf("\n");
}

int checkRemainedBlocks(int rows, int cols, int field[MAX_SIZE][MAX_SIZE],
                        int revealedMineField[MAX_SIZE][MAX_SIZE],
                        int remainedBlocks) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (field[row][col] != 9 && (revealedMineField[row][col] < 9 &&
                                         revealedMineField[row][col] >= 0)) {
                remainedBlocks--;
            }
        }
    }

    return remainedBlocks;
}

void detectMines(int rows, int cols, int targetRow, int targetCol,
                 int field[MAX_SIZE][MAX_SIZE],
                 int mineAmount[MAX_SIZE][MAX_SIZE]) {
    int detectMineRow, detectMineCol, haveMine = 0;

    for (detectMineRow = targetRow - 1; detectMineRow <= targetRow + 1;
         detectMineRow++) {
        for (detectMineCol = targetCol - 1; detectMineCol <= targetCol + 1;
             detectMineCol++) {
            if (detectMineRow >= 0 && detectMineRow < rows &&
                detectMineCol >= 0 && detectMineCol < cols &&
                field[detectMineRow][detectMineCol] == 9) {
                haveMine++;
            }
        }
    }
    mineAmount[targetRow][targetCol] = haveMine;
}

void detectSurroundMines(int rows, int cols, int targetRow, int targetCol,
                         int field[MAX_SIZE][MAX_SIZE],
                         int revealedMineField[MAX_SIZE][MAX_SIZE],
                         int mineAmount[MAX_SIZE][MAX_SIZE],
                         int detectedField[MAX_SIZE][MAX_SIZE]) {
    int detectMineRow, detectMineCol;

    for (detectMineRow = targetRow; detectMineRow <= targetRow + 1;
         detectMineRow++) {  // scan neighboring cells
        for (detectMineCol = targetCol; detectMineCol <= targetCol + 1;
             detectMineCol++) {
            if (detectMineRow >= 0 && detectMineRow < rows &&
                detectMineCol >= 0 && detectMineCol < cols) {  // bounds check

                if (detectedField[detectMineRow][detectMineCol] == 0 &&
                    mineAmount[detectMineRow][detectMineCol] ==
                        0) {  // unvisited and no neighboring mines: keep
                              // flood-filling
                    detectedField[detectMineRow][detectMineCol] = 1;
                    if (revealedMineField[detectMineRow][detectMineCol] != -2) {
                        revealedMineField[detectMineRow][detectMineCol] = 0;
                    }

                    for (int forRow = detectMineRow - 1;
                         forRow <= detectMineRow;
                         forRow++) {  // scan neighboring cells
                        for (int forCol = detectMineCol - 1;
                             forCol <= detectMineCol; forCol++) {
                            if (revealedMineField[forRow][forCol] != -2) {
                                detectSurroundMines(rows, cols, forRow, forCol,
                                                    field, revealedMineField,
                                                    mineAmount, detectedField);
                            }
                        }
                    }
                } else if (detectedField[detectMineRow][detectMineCol] == 0) {
                    detectedField[detectMineRow][detectMineCol] = 1;
                    if (mineAmount[detectMineRow][detectMineCol] != 9) {
                        revealedMineField[detectMineRow][detectMineCol] =
                            mineAmount[detectMineRow][detectMineCol];
                    }
                }
            }
        }
    }
}

void checkMineField(int rows, int cols, int field[MAX_SIZE][MAX_SIZE],
                    int mineAmount[MAX_SIZE][MAX_SIZE]) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (field[row][col] != 9) {
                detectMines(rows, cols, row, col, field, mineAmount);
            }
        }
    }
}

void putMines(int rows, int cols, int field[MAX_SIZE][MAX_SIZE], int mines,
              int mineAmount[MAX_SIZE][MAX_SIZE]) {
    int row, col, mineAmountF = 0;

    do {
        row = rand() % rows;
        col = rand() % cols;
        if (field[row][col] != 9) {
            field[row][col] = 9;
            mineAmount[row][col] = 9;
            mineAmountF++;
        }
    } while (mineAmountF < mines);
}
