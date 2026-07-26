#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "io.h"

void pauseConsole(void) {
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
    if (scanf("%d", rows) == EOF) {
        exit(0);
    }
    while (*rows > MAX_SIZE || *rows < 1) {
        printf("只能輸入1~30之間的數字\n請輸入橫列數量(上限為30)");
        if (scanf("%d", rows) == EOF) {
            exit(0);
        }
    }

    printf("請輸入直列數量(上限為30)");
    if (scanf("%d", cols) == EOF) {
        exit(0);
    }
    while (*cols > MAX_SIZE || *cols < 1) {
        printf("只能輸入1~30之間的數字\n請輸入直列數量(上限為30)");
        if (scanf("%d", cols) == EOF) {
            exit(0);
        }
    }

    printf("請輸入炸彈數量(不能超過方格數量)");
    if (scanf("%d", mines) == EOF) {
        exit(0);
    }
    while (*mines < 1 || *mines >= (*cols) * (*rows)) {
        printf(
            "只能輸入大於1以及不超過方格數量的數字\n請輸入炸彈數量("
            "不能超過方格數量)");
        if (scanf("%d", mines) == EOF) {
            exit(0);
        }
    }
    system("clear");
}

void input(int *playerEnterRow, int *playerEnterCol, char *mode, int rows,
           int cols, int revealedMineField[MAX_SIZE][MAX_SIZE],
           int mineAmount[MAX_SIZE][MAX_SIZE]) {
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
            if (scanf("%d", playerEnterCol) == EOF) {
                exit(0);
            }
            while (*playerEnterCol > cols || *playerEnterCol < 1) {
                if (scanf("%d", playerEnterCol) == EOF) {
                    exit(0);
                }
            }
            *playerEnterRow = atoi(preInput);
            return;
        }

        system("clear");
        printField(rows, cols, revealedMineField, mineAmount);
    }
}
