#include "arenas.h"
#include <assert.h>
#include <string.h>

Arena arena_create(size_t size) {
  assert(size > 0);
  Arena a;
  a.memory = malloc(size);
  a.size = size;
  a.offset = 0;
  a.peak = 0;
  return a;
}

void arena_free(Arena *a) {
  free(a->memory);
  a->memory = NULL;
  a->size = 0;
  a->offset = 0;
}

void arena_reset(Arena *a) {
  a->offset = 0;
}

void *arena_alloc(Arena *a, size_t size, size_t align) {
  assert((align & (align - 1)) == 0);
  assert(a->memory != NULL);

  size_t current = (size_t)(a->offset + a->memory);
  size_t aligned = (current + (align - 1)) & ~(align - 1);
  size_t new_offset = aligned - (size_t)a->memory + size;

  if (new_offset > a->size) {
    return NULL;
  }

  a->offset = aligned - (size_t)a->memory;
  void *ptr = a->memory + a->offset;
  a->offset += size;
  if (a->offset > a->peak) {
    a->peak = a->offset;
  }

  return ptr;
}

void *arena_alloc_zero(Arena *a, size_t size, size_t align) {
  void *ptr = arena_alloc(a, size, align);
  if (ptr) {
    memset(ptr, 0, size);
  }
  return ptr;
}

ArenaMark arena_mark(Arena *a) {
  return a->offset;
}

void arena_restore(Arena *a, ArenaMark mark) {
  assert(mark <= a->offset);
  a->offset = mark;
}
