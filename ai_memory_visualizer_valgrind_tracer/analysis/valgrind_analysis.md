# Valgrind Analysis

Program: programs/buggy.c
Command: valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./programs/buggy
Raw output: analysis/valgrind_output.txt

## Issue 1: Invalid write of size 4 (heap buffer overflow)
- Code: arr[3] = 7;
- Object: arr, a heap block of 12 bytes (3 ints, valid indexes 0 to 2).
- Valgrind says: "Address is 0 bytes after a block of size 12 alloc'd".
- Cause: index 3 is one int past the end of the block. The write lands outside the object, in memory that does not belong to arr.

## Issue 2: Invalid read of size 4 (use-after-free)
- Code: printf("%d\n", *freed);
- Object: freed, a heap block of 4 bytes.
- Valgrind says: "Address is 0 bytes inside a block of size 4 free'd".
- Cause: free(freed) ended the lifetime of the block, but the pointer variable still holds the old address (dangling pointer). Reading through it uses memory whose lifetime has ended.

## Issue 3: Conditional jump depends on uninitialised value(s)
- Code: if (x > 0)
- Object: x, a local variable on the stack (not heap).
- Cause: x is declared but never assigned. Its value is whatever was left on the stack, so the branch depends on garbage. With --track-origins=yes, Valgrind points to the stack allocation of x.

## Issue 4: Memory leak, definitely lost: 20 bytes in 1 blocks
- Code: lost = NULL; after int *lost = malloc(20);
- Object: the 20-byte heap block from malloc(20).
- Cause: lost was the only pointer to the block. Assigning NULL removed the last reference, so the block can never be freed (leak due to lost ownership).

## Not a leak
- arr: freed with free(arr).
- freed: freed once, so no leak, but it caused Issue 2.

## Link to my memory maps (Task 1)
- The dangling pointer here is the same situation as b after free(a) in alias_heap.c: free() releases the block but never changes any pointer variable.

## AI Mistake Example
- AI usage: an AI assistant (Claude) predicted this analysis from reading buggy.c, WITHOUT running Valgrind.
- Limitation found: the AI cannot observe real execution. Its predicted warnings (invalid write, invalid read, uninitialised jump, definite leak) are hypotheses, and exact block sizes, line numbers and the "Address is N bytes after/inside" text had to be checked against analysis/valgrind_output.txt.
- Why this matters: an explanation that sounds right can still be wrong in details, for example calling x a heap variable when it is on the stack, or confusing "definitely lost" with "still reachable".
- How I verified it: I compared each section above with the real output in analysis/valgrind_output.txt and with the code lines, and corrected any difference.
