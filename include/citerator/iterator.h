#ifndef ITERATOR_H
#define ITERATOR_H

#include <stdbool.h>
#include "citerator/func.h"

typedef bool (*Next)(void *state, void *out);
typedef void (*Destroy)(void *state);

typedef struct {
    void *state;
    Next next;
    Destroy destroy;
} Iterator;

typedef Iterator (*Apply)(Iterator, void *);

typedef struct {
    void *context;
    Apply apply;
} IteratorTransform;

typedef struct {
    Iterator it;
    Predicate pred;
} IteratorFilterState;

bool iter_next(const Iterator *, void *);
void iter_destroy(Iterator *);
Iterator iter_filter(Iterator, Predicate);

static inline Iterator iter_apply(IteratorTransform transform, Iterator it) {
    return transform.apply(it, transform.context);
}

#endif // ITERATOR_H