#ifndef MEMARENA_HEADER
#define MEMARENA_HEADER

#include "base.h"

#define memarena_alloc(a, n, T) \
  (T *)_memarena_alloc((a), sizeof(T) * (n), _Alignof(T))

typedef struct {
  u8 *data;
  u64 size;
  u64 offset;
} memarena;

memarena memarena_init(u64 size);

void *_memarena_alloc(memarena *arena, u64 size, u64 align);

void memarena_reset(memarena *arena);

void memarena_free(memarena *arena);

#endif // MEMARENA_HEADER
