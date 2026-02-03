# Arena Allocator (C)

A small, reusable arena (region-based) memory allocator for C.

## Why?
- Avoids many common malloc/free memory leaks
- Extremely fast allocations
- Simple lifetime management (reset or restore)

## Features
- Linear allocation
- Alignment support
- Allocation macros
- Checkpoints / marks
- Peak usage tracking

## When to use
- Temporary allocations
- Parsing
- Frame-based logic
- Batch allocations with same lifetime

## When NOT to use
- Individual frees
- Long-lived heterogeneous lifetimes

## Example
```c
Arena arena = arena_create(1024);

int *x = ARENA_ALLOC(&arena, int);
int *y = ARENA_ALLOC(&arena, int);

arena_reset(&arena);
arena_free(&arena);

