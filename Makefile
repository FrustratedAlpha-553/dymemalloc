
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic -O0 -ggdb

SRC = heap.c tests/hash.c

heap : $(SRC) heap.h
	$(CC) $(CFLAGS) $(SRC) -o heap  && ./heap
