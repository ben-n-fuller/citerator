#ifndef ARRAY_H
#define ARRAY_H

#include "citerator/func.h"

typedef struct {
  void *data;
  size_t count;
  size_t element_size;
  size_t capacity;
} Array;

void array_push(Array *, const void *);
void *array_get(const Array *, size_t);
void array_free(Array *);
void array_foreach(const Array *, Action action);
Array array_filter(const Array *, Predicate predicate);
Array array_map(const Array *, size_t, Transform transform);
Array array_create(size_t);

#endif // ARRAY_H
