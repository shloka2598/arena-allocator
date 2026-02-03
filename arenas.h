#ifndef _ARENAS_H_
#define _ARENAS_H_

#include <stdlib.h>

typedef struct {
  unsigned char *memory;
  size_t size;
  size_t offset;
  size_t peak;
} Arena;

typedef size_t ArenaMark;

Arena arena_create(size_t size);
void arena_free(Arena *a);
void arena_reset(Arena *a);
void *arena_alloc(Arena *a, size_t size, size_t align);
void *arena_alloc_zero(Arena *a, size_t size, size_t align);
ArenaMark arena_mark(Arena *a);
void arena_restore(Arena *a, ArenaMark mark);

#define ARENA_ALLOC(a, T) \
  (T *)arena_alloc((a), sizeof(T), _Alignof(T))

#define ARENA_ALLOC_ARRAY(a, T, n) \
  (T *)arena_alloc((a), sizeof(T) * (n), _Alignof(T))

#endif
