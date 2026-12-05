# AI Memory Visualizer, Valgrind and Tracer

## Where to look (about 20 minutes)
1. analysis/memory_maps.md: stack/heap maps for programs/alias_heap.c and programs/recursion.c
2. analysis/valgrind_analysis.md: each Valgrind warning from programs/buggy.c explained
3. analysis/crash_report.md: root cause of the segfault in programs/crash.c

## Key conclusions
- Stack memory dies when the function returns. Heap memory lives until free().
- The code that receives a malloc'd pointer owns the block and must free it exactly once.
- free() never changes pointer variables, so other pointers to the block become dangling.
- A segfault is the visible result of an earlier invalid access, not a random event.

## How AI was used
AI output was used only as a starting hypothesis and checked against the code, my memory maps and the real Valgrind output. Mistakes found are documented in the AI sections of each analysis file.
