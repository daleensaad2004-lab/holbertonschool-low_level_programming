.RECIPEPREFIX = >
CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic -g

all: alias_heap recursion

alias_heap: alias_heap.c
> $(CC) $(CFLAGS) -o $@ $<

recursion: recursion.c
> $(CC) $(CFLAGS) -o $@ $<

clean:
> rm -f alias_heap recursion
