#include <stddef.h>
#include <stdlib.h>

#include "../include/memarena.h"

memarena memarena_init(u64 size) {
  memarena a;
  a.data = (u8 *)malloc(size);
  a.size = size;
  a.offset = 0;
  return a;
}

void *_memarena_alloc(memarena *a, u64 size, u64 align) {
  u64 aligned_offset = (a->offset + align - 1) & ~(align - 1);
  if (aligned_offset + size > a->size)
    return NULL;
  void *ptr = a->data + aligned_offset;
  a->offset = aligned_offset + size;
  return ptr;
}

void memarena_reset(memarena *arena) {
  arena->offset = 0;
}

void memarena_free(memarena *arena) {
  free(arena->data);
  arena->data = NULL;
  arena->size = 0;
  arena->offset = 0;
}
