CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
SRC = src/main.c src/utils.c src/group.c src/expense.c src/member.c src/fileio.c
OUT = expense_sharing_system

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) -lm

clean:
	rm -f $(OUT) *.txt

.PHONY: all clean
