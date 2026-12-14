CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

astar: main.c astar.c astar.h
	$(CC) $(CFLAGS) main.c astar.c -o astar

clean:
	rm -f astar astar.exe

.PHONY: clean
