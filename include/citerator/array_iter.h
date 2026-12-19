#ifndef ARRAY_ITER_H
#define ARRAY_ITER_H

#include "citerator/iterator.h"
#include "citerator/array.h"

typedef struct {
    const Array *arr;
    size_t cursor;
} ArrayIterState;

Iterator array_iter(const Array *);


#endif // ARRAY_ITER_H