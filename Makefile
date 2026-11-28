CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -D_DEFAULT_SOURCE
LDLIBS  = -lncurses
SRCS    = main.c maze.c actors.c ui.c
OBJS    = $(SRCS:.c=.o)

pacman: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.c config.h maze.h actors.h ui.h
	$(CC) $(CFLAGS) -c $< -o $@

run: pacman
	./pacman

clean:
	rm -f pacman $(OBJS)

.PHONY: run clean
