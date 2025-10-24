EXEC = sokoban

CC = gcc

CFLAGS = -Wall -Wextra -g -std=c99

SRCS = Main.c void.c

OBJS = $(SRCS:.c=.o)

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC) end.txt

re: clean all

.PHONY: all clean re