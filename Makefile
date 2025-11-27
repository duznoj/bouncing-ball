CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic


all: main.c
	$(CC) -o ball main.c $(CFLAGS)

clean:
	rm ball
