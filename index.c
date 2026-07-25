#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void pauseConsole() {
    printf("按下 Enter 鍵結束...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

void menu(int *rows, int *cols, int *mines) {
    printf(
        "歡迎來到踩地雷~"
        "\n基本規則如同國際通用的踩地雷規則，接下來請先自訂場地大小以及地雷數量"
        "，推薦為9x9和10顆炸彈。\n");

    printf("請輸入橫列數量(上限為30)");
    scanf("%d", &*rows);
    while (*rows > 30 || *rows < 1) {
        printf("只能輸入1~30之間的數字\n請輸入橫列數量(上限為30)");
        scanf("%d", &*rows);
    }

    printf("請輸入直列數量(上限為30)");
    scanf("%d", &*cols);
    while (*cols > 30 || *cols < 1) {
        printf("只能輸入1~30之間的數字\n請輸入直列數量(上限為30)");
        scanf("%d", &*cols);
    }

    printf("請輸入炸彈數量(不能超過方格數量)");
    scanf("%d", &*mines);
    while (*mines < 1 || *mines >= (*cols) * (*rows)) {
        printf(
            "只能輸入大於1以及不超過方格數量的數字\n請輸入炸彈數量("
            "不能超過方格數量)");
        scanf("%d", &*mines);
    }
    system("clear");
}

void lessThanNine(int list) {
    if (list < 9) {
        printf("|%d |", list + 1);
    } else {
        printf("|%d|", list + 1);
    }
}

void printField(int rows, int cols, int revealedMineField[30][30],
                int mineAmount[30][30]) {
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

void input(int *playerEnterRow, int *playerEnterCol, char *mode, int rows,
           int cols, int revealedMineField[30][30], int mineAmount[30][30]) {
    char preInput[20];

    while (1) {
        printf(
            "請輸入你想開啟的方格(範例:1 8 "
            "就是第1列第8行)，若要換模式則輸入直接輸入該模式名稱即可\n提示: "
            "標記模式: flag、點擊模式: click\n");
        printf("當前模式為: %s\n",
               strcmp(mode, "click") == 0 ? "點擊模式" : "標記模式");

        if (scanf("%s", preInput) == EOF) {
            exit(0);
        }

        if (strcmp(preInput, "click") == 0) {
            strcpy(mode, "click");
        } else if (strcmp(preInput, "flag") == 0) {
            strcpy(mode, "flag");
        } else if (atoi(preInput) > 0 && atoi(preInput) <= rows) {
            scanf("%d", playerEnterCol);
            while (*playerEnterCol > cols || *playerEnterCol < 1) {
                scanf("%d", playerEnterCol);
            }
            *playerEnterRow = atoi(preInput);
            return;
        }

        system("clear");
        printField(rows, cols, revealedMineField, mineAmount);
    }
}

void printFinalField(int rows, int cols, int revealedMineField[30][30],
                     int mineAmount[30][30]) {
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

int checkRemainedBlocks(int rows, int cols, int field[30][30],
                        int revealedMineField[30][30], int remainedBlocks) {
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
                 int field[30][30], int mineAmount[30][30]) {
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
                         int field[30][30], int revealedMineField[30][30],
                         int mineAmount[30][30], int detectedField[30][30]) {
    int detectMineRow, detectMineCol;

    for (detectMineRow = targetRow; detectMineRow <= targetRow + 1;
         detectMineRow++) {  // scan neighboring cells
        for (detectMineCol = targetCol; detectMineCol <= targetCol + 1;
             detectMineCol++) {
            if (detectMineRow >= 0 && detectMineRow < rows &&
                detectMineCol >= 0 &&
                detectMineCol < cols) {  // bounds check

                if (detectedField[detectMineRow][detectMineCol] == 0 &&
                    mineAmount[detectMineRow][detectMineCol] ==
                        0) {  // unvisited and no neighboring mines: keep flood-filling
                    detectedField[detectMineRow][detectMineCol] = 1;
                    if (revealedMineField[detectMineRow][detectMineCol] != -2) {
                        revealedMineField[detectMineRow][detectMineCol] = 0;
                    }

                    for (int forRow = detectMineRow - 1;
                         forRow <= detectMineRow; forRow++) {  // scan neighboring cells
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

void checkMineField(int rows, int cols, int field[30][30],
                    int mineAmount[30][30]) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if (field[row][col] != 9) {
                detectMines(rows, cols, row, col, field, mineAmount);
            }
        }
    }
}

void putMines(int rows, int cols, int field[30][30], int mines,
              int mineAmount[30][30]) {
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

int field[30][30] = {0} /* raw mine layout, 9 = mine */,
    mineAmount[30][30] =
        {0} /* neighboring mine count; 9 means this cell is itself a mine */,
    detectedField[30][30] =
        {0} /* visited marker used while flood-filling zero-neighbor cells */;

int main() {
    int rows = 30, cols = 30, mines = 30;
    int row = 0, col = 0;
    int gaming = 1,
        remainedBlocks = rows * cols - mines /* cells left to open before winning */,
        ifFirstTime = 1 /* becomes 0 after the first loop iteration, skips one redundant prompt */;
    int playerEnterRow = -1, playerEnterCol = -1, targetRow, targetCol,
        revealedMineField[30][30] =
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
