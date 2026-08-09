#include <stdlib.h>
#include <stdio.h>

#include "include/memarena.h"
#include "include/tensor.h"

int main(void) {
  printf("Hello\n");
  memarena memory = memarena_create(1024);
  u32 shape[] = {3};
  tensor *t = tensor_create(&memory, 1, shape);
  memarena_free(&memory);
  return 0;
}
