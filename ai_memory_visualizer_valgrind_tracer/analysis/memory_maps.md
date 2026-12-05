# Memory Maps

## Program 1: alias_heap.c

Step 1 - main() entry
- Stack (main frame): a, b, local=5, c (all uninitialized except local)
- Heap: empty

Step 2 - make_array(3) entry
- Stack: new frame with n=3, arr, i (above main's frame)
- Heap: empty

Step 3 - after malloc in make_array
- Stack: arr -> 0xH (heap block)
- Heap: block of 12 bytes at 0xH, contents uninitialized

Step 4 - after the loop
- Heap block at 0xH: [0, 10, 20]

Step 5 - make_array returns
- make_array frame is destroyed (arr, n, i no longer exist)
- Heap block survives (malloc memory lives until free)
- Stack (main): a = 0xH

Step 6 - int *b = a; int *c = &local;
- b = 0xH (alias of a: same address), c = address of local (stack)

Step 7 - b[1] = 99
- Heap block at 0xH: [0, 99, 20]. a[1] also prints 99 because a and b alias.

Step 8 - free(a); a = NULL;
- Heap block at 0xH is released
- a = NULL, but b STILL holds 0xH (dangling pointer)
- c and local unaffected (stack, still valid until main returns)

Step 9 - main returns
- main frame destroyed; local, a, b, c all end

## Program 2: recursion.c

Step 1 - main entry
- Stack: lit -> read-only data (string literal "hello"), copy -> heap

Step 2 - malloc(6)
- Heap: block of 6 bytes at 0xK
- Stack: copy = 0xK

Step 3 - strcpy
- Heap block 0xK: "hello\0" (a separate copy of the literal)

Step 4 - fact(4) -> fact(3) -> fact(2) -> fact(1)
- Stack: 4 frames of fact stacked on top of main, each with its own n (4,3,2,1)
- fact(1) returns 1, then frames are popped one by one: 2, 6, 24
- Heap: unchanged

Step 5 - free(copy)
- Heap block 0xK released; copy still holds 0xK (dangling, but not used)
- lit is unaffected: the literal is not on the heap and is never freed

## Stack vs Heap
- Stack: local variables, parameters, return addresses. Allocated automatically on function entry and destroyed on function exit.
- Heap: memory from malloc. Stays alive until free() is called, even after the function that allocated it returns.
- String literals live in read-only static data, not on the stack and not on the heap.

## Variable lifetimes
- arr (make_array): ends when make_array returns, but the heap block it pointed to outlives it.
- a, b, c, local (main): live until main returns.
- Heap block 0xH: from malloc in make_array until free(a) in main.
- Heap block 0xK: from malloc until free(copy).
- fact frames: each lives only during its own call.

## Pointer aliasing
- a and b both point to 0xH, so writing through b changes what a sees.
- free(a) releases the block for both. Setting a = NULL does not change b, so b becomes dangling.
- c points to local on the stack, so it is not an alias of the heap block.
- lit and copy hold the same text but different addresses: not aliases.

## AI Mistake Example
- AI usage: an AI assistant (Claude) wrote the programs in programs/ and the first draft of these maps.
- What the AI got wrong: in its first draft it presented a generic claim ("after free(a), a and b become NULL") as if it were a real finding. That claim is false for C, and it was not tied to this program's actual output.
- Why it was wrong: free() only releases the heap block. It never modifies any pointer variable. a keeps the old address until the code assigns NULL, and b keeps it forever, so b is a dangling pointer.
- How I corrected it: I re-read alias_heap.c line by line and wrote the real state in Step 8 (a = NULL by assignment, b still holds 0xH). I confirmed it by running ./alias_heap and valgrind.
