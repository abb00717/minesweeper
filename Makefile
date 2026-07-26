CC = gcc
CFLAGS = -Wall -Wextra
TARGET = minesweeper
SRCS = main.c board.c io.c

$(TARGET): $(SRCS) board.h io.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

.PHONY: clean
