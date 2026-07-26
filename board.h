#ifndef BOARD_H
#define BOARD_H

#define MAX_SIZE 30

extern int field[MAX_SIZE][MAX_SIZE];
extern int mineAmount[MAX_SIZE][MAX_SIZE];
extern int detectedField[MAX_SIZE][MAX_SIZE];

void lessThanNine(int list);
void printField(int rows, int cols, int revealedMineField[MAX_SIZE][MAX_SIZE],
                int mineAmount[MAX_SIZE][MAX_SIZE]);
void printFinalField(int rows, int cols,
                     int revealedMineField[MAX_SIZE][MAX_SIZE],
                     int mineAmount[MAX_SIZE][MAX_SIZE]);
int checkRemainedBlocks(int rows, int cols, int field[MAX_SIZE][MAX_SIZE],
                        int revealedMineField[MAX_SIZE][MAX_SIZE],
                        int remainedBlocks);
void detectMines(int rows, int cols, int targetRow, int targetCol,
                 int field[MAX_SIZE][MAX_SIZE],
                 int mineAmount[MAX_SIZE][MAX_SIZE]);
void detectSurroundMines(int rows, int cols, int targetRow, int targetCol,
                         int field[MAX_SIZE][MAX_SIZE],
                         int revealedMineField[MAX_SIZE][MAX_SIZE],
                         int mineAmount[MAX_SIZE][MAX_SIZE],
                         int detectedField[MAX_SIZE][MAX_SIZE]);
void checkMineField(int rows, int cols, int field[MAX_SIZE][MAX_SIZE],
                    int mineAmount[MAX_SIZE][MAX_SIZE]);
void putMines(int rows, int cols, int field[MAX_SIZE][MAX_SIZE], int mines,
              int mineAmount[MAX_SIZE][MAX_SIZE]);

#endif
