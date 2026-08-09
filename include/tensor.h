#ifndef TENSOR_HEADER
#define TENSOR_HEADER

#include "memarena.h"
#include "base.h"

typedef struct {
  f64 *data;
  u64 *shape;
  u64 *strides;
  u64  ndim;
  u64  size;
} tensor;

tensor *tensor_create(memarena *a, u64 ndim, u64 *shape);

tensor *tensor_create_range(memarena *a, i64 start, i64 end);

tensor *tensor_create_range(memarena *a, f64 start, f64 end, f64 step);

tensor *tensor_create_eye(memarena *a, u64 sidelen);

tensor *tensor_from_arr(memarena *a, u64 *shape, f64 *arr, u64 size);

b8 tensor_copy(tensor *dst, tensor *src);

f64 tensor_get(tensor *t, u64 *idx);

void tensor_fill_rand(tensor *t);

void tensor_fill(tensor *t, f64 value);

b8 tensor_add(tensor *out, tensor *l, tensor *r);

b8 tensor_sub(tensor *out, tensor *l, tensor *r)

b8 tensor_mul(tensor *out, tensor *l, tensor *r, b8 zero_out);

void tensor_scale(tensor *t, i64 scalar);

f64 tensor_sum(tensor *t);

void tensor_clear(tensor *t);

#endif // TENSOR_HEADER
