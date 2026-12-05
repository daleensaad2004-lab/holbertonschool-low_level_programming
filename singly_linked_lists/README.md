# C - Singly linked lists

This project introduces singly linked lists in C.

## Files
- lists.h: header file with the list_t structure and function prototypes
- 0-print_list.c: function that prints all the elements of a list_t list

## Function
- size_t print_list(const list_t *h): prints each node as [len] str, prints [0] (nil) when str is NULL, and returns the number of nodes.

## Compilation
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-print_list.c -o a
