#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "board.h"
#include "io.h"

int field[MAX_SIZE][MAX_SIZE] = {0} /* raw mine layout, 9 = mine */,
    mineAmount[MAX_SIZE][MAX_SIZE] =
        {0} /* neighboring mine count; 9 means this cell is itself a mine */,
    detectedField[MAX_SIZE][MAX_SIZE] =
        {0} /* visited marker used while flood-filling zero-neighbor cells */;

int main() {
    int rows = MAX_SIZE, cols = MAX_SIZE, mines = MAX_SIZE;
    int row = 0, col = 0;
    int gaming = 1,
        remainedBlocks = rows * cols - mines /* cells left to open before winning */,
        ifFirstTime = 1 /* becomes 0 after the first loop iteration, skips one redundant prompt */;
    int playerEnterRow = -1, playerEnterCol = -1, targetRow, targetCol,
        revealedMineField[MAX_SIZE][MAX_SIZE] =
            {0} /* -1 = unopened, -2 = flagged, otherwise opened and holds
                   the mineAmount value */
    ;
    char mode[] = "click";
    srand(time(0));

    menu(&rows, &cols, &mines);

    for (row = 0; row < rows; row++) {
        for (col = 0; col < cols; col++) {
            revealedMineField[row][col] = -1;
        }
    }

    while (1) {
        printField(rows, cols, revealedMineField, mineAmount);
        input(&playerEnterRow, &playerEnterCol, mode, rows, cols,
              revealedMineField, mineAmount);

        if (strcmp(mode, "click") == 0) {
            do {  // retry until the first-clicked cell has no mine
                for (row = 0; row < rows; row++) {
                    for (col = 0; col < cols; col++) {
                        field[row][col] = 0;
                        mineAmount[row][col] = 0;
                    }
                }
                putMines(rows, cols, field, mines, mineAmount);
                checkMineField(rows, cols, field, mineAmount);

            } while (mineAmount[playerEnterRow - 1][playerEnterCol - 1] != 0);
            break;
        } else if (strcmp(mode, "flag") == 0) {
            if (revealedMineField[playerEnterRow - 1][playerEnterCol - 1] ==
                -1) {
                revealedMineField[playerEnterRow - 1][playerEnterCol - 1] = -2;
            } else if (revealedMineField[playerEnterRow - 1]
                                        [playerEnterCol - 1] == -2) {
                revealedMineField[playerEnterRow - 1][playerEnterCol - 1] = -1;
            }
            system("clear");
        }
    }

    targetRow = playerEnterRow - 1;
    targetCol = playerEnterCol - 1;
    detectSurroundMines(rows, cols, targetRow, targetCol, field,
                        revealedMineField, mineAmount, detectedField);

    while (gaming == 1) {
        remainedBlocks = rows * cols - mines;
        remainedBlocks = checkRemainedBlocks(rows, cols, field,
                                             revealedMineField, remainedBlocks);

        if (remainedBlocks == 0) {  // win: no safe cells left to open
            gaming = 0;
            system("clear");
            printFinalField(rows, cols, revealedMineField, mineAmount);
            printf("恭喜~~你贏啦~~");
            break;
        } else {
            system("clear");
            if (ifFirstTime != 1) {
                printField(rows, cols, revealedMineField, mineAmount);
                input(&playerEnterRow, &playerEnterCol, mode, rows, cols,
                      revealedMineField, mineAmount);
            }
            ifFirstTime--;

            targetRow = playerEnterRow - 1;
            targetCol = playerEnterCol - 1;
            if (strcmp(mode, "click") == 0) {
                if (revealedMineField[targetRow][targetCol] != -2) {
                    if (field[targetRow][targetCol] != 9) {
                        revealedMineField[targetRow][targetCol] =
                            mineAmount[targetRow][targetCol];

                        if (mineAmount[targetRow][targetCol] == 0) {
                            for (row = 0; row < rows; row++) {
                                for (col = 0; col < cols; col++) {
                                    detectedField[row][col] = 0;
                                }
                            }
                            detectSurroundMines(
                                rows, cols, targetRow, targetCol, field,
                                revealedMineField, mineAmount, detectedField);
                        }

                    } else {
                        gaming = 0;
                        system("clear");
                        printFinalField(rows, cols, revealedMineField,
                                        mineAmount);
                        printf("哇輸了，不好意思耶");
                        break;
                    }
                }
            } else if (strcmp(mode, "flag") == 0) {
                if (revealedMineField[targetRow][targetCol] == -1) {
                    revealedMineField[targetRow][targetCol] = -2;
                } else if (revealedMineField[targetRow][targetCol] == -2) {
                    revealedMineField[targetRow][targetCol] = -1;
                }
            }
        }
    }
    pauseConsole();
}
