#ifndef IO_H
#define IO_H

#include "board.h"

void pauseConsole(void);
void menu(int *rows, int *cols, int *mines);
void input(int *playerEnterRow, int *playerEnterCol, char *mode, int rows,
           int cols, int revealedMineField[MAX_SIZE][MAX_SIZE],
           int mineAmount[MAX_SIZE][MAX_SIZE]);

#endif
