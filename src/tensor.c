#include <stdlib.h>
#include <time.h>

#include "../include/tensor.h"

tensor *tensor_create(memarena *a, u64 ndim, u64 *shape) {
  tensor *t = memarena_alloc(a, 1, tensor);
  if (!t)
    goto error;
  t->ndim = ndim;
  t->shape = memarena_alloc(a, ndim, u64);
  if (!t->shape) 
    goto fail_shape;
  t->strides = memarena_alloc(a, ndim, u64);
  if (!t->strides)
    goto fail_strides;
  memcpy(t->shape, shape, ndim * sizeof(u64));
  t->strides[ndim-1] = 1;
  for (u64 k = ndim-2; k >= 0; k--)
    t->strides[k] = t->strides[k+1] * shape[k+1];
  t->size = 1;
  for (u64 k = 0; k < ndim; k++)
    t->size *= shape[k];
  t->data = memarena_alloc(a, t->size, f64);
  if (!t->data)
    goto fail_data;
  return t;
fail_data:
  free(t->strides);
fail_strides:
  free(t->shape);
fail_shape:
  free(t);
error:
  return NULL;
}

tensor *tensor_create_range(memarena *a, i64 start, i64 end) {
  if (end - start < 1)
    return NULL;
  u64 shape[] = {end - star};
  tensor *t = tensor_create(a, 1, shape);
  if (!t)
    return NULL;
  for (u64 i = 0; i < t->size; i++, start++)
    t->data[i] = start;
  return t;
}

tensor *tensor_create_range(memarena *a, i64 start, i64 end, i64 step) {
  if (end - start < 1)
    return NULL;
  u64 shape[] = {end - star};
  tensor *t = tensor_create(a, 1, shape);
  if (!t)
    return NULL;
  for (u64 i = 0; i < t->size; i++, start += step)
    t->data[i] = start;
  return t;
}

tensor *tensor_create_eye(memarena *a, u64 sidelen) {
  u64 shape[] = {sidelen, sidelen};
  tensor *t = tensor_create(a, 2, shape);
  if (!t)
    return NULL;
  for (u64 round = 0, round < sidelen; ++round)
    t->data[round + round * sidelen] = 1;
  return t;
}

tensor *tensor_from_arr(memarena *a, u64 *shape, u64 ndim, f64 *arr, u64 arrsize) {
  u64 size = 0;
  for (u64 i = 0; i < ndim; ++i)
    size *= shape[i];
  if (size != arrsize)
    return NULL;
  tensor *t = tensor_create(a, ndim, shape);
  if (!t)
    return NULL;
  memcpy(t->data, arr, t->size * sizeof(f64));
}

b8 tensor_copy(tensor *dst, tensor *src) {
  if (dst->ndem != src->ndem)
    return false;
  for (u64 i = 0; i < src->ndem; ++i)
    if (dst->shape[i] != src->shape[i])
      return false;
  memcpy(dst->data, src->data, src->size * sizeof(f64));
  return true;
}

b8 tensor_mul(tensor *out, tensor *l, tensor *r, b8 zero_out) {
  
}

f64 tensor_get(tensor *t, u64 *idx) {
  u64 offset = 0;
  for (u64 k = 0; k < t->ndim; k++)
    offset += idx[k] * t->strides[k];
  return t->data[offset];
}

void tensor_fill_rand(tensor *t) {
  srand(time(NULL));
  for (u64 i = 0; i < t->size; i++)
    t->data[i] = rand() % 1000;
}

void tensor_fill(tensor *t, f64 value) {
  for (u64 i = 0; i < t->size; i++)
    t->data[i] = value;
}

b8 tensor_add(tensor *out, tensor *l, tensor *r) {
  if (l->ndim != r->ndim)
    return false;
  for (u64 i = 0; i < l->ndim; ++i)
    if (l->shape[i] != r->shape[i])
      return false;
  for (u64 i = 0; i < l->size; ++i)
    out->data[i] = l->data[i] + r->data[i];
  return true;
}

b8 tensor_sub(tensor *out, tensor *l, tensor *r) {
  if (l->ndim != r->ndim)
    return false;
  for (u64 i = 0; i < l->ndim; ++i)
    if (l->shape[i] != r->shape[i])
      return false;
  for (u64 i = 0; i < l->size; ++i)
    out->data[i] = l->data[i] - r->data[i];
  return true;
}

void tensor_scale(tensor *t, i64 scalar) {
  for (u64 i = 0; i < t->size; ++i)
    t->data[i] *= scalar;
}

f64 tensor_sum(tensor *t) {
  f64 sum = 0;
  for (u64 i = 0; i < t->size; ++i)
    sum += t->data[i];
  return sum;
}

void tensor_clear(tensor *t) {
  memset(t->data, 0, t->size * sizeof(f64))
}
