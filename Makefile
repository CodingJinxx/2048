# Project
NAME    := 2048
SRC     := main.c
CC      := gcc

# Flags
CFLAGS  := -std=c11 -Wall -Wextra -O2 $(shell pkg-config --cflags raylib)
LDFLAGS := $(shell pkg-config --libs raylib)

# Targets
all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(NAME)

run: $(NAME)
	./$(NAME)

.PHONY: all clean run
