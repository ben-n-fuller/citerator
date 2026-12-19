#ifndef ITERATOR_H
#define ITERATOR_H

#include <stdbool.h>
#include "citerator/func.h"

#define iter_pipeline(source, ...) \
    iter_pipe( \
        (source), \
        (IteratorTransform[]){__VA_ARGS__}, \
        sizeof((IteratorTransform[]){__VA_ARGS__}) / sizeof(IteratorTransform) \
    )

#define filter(pred) filter_transform((Predicate[]){(pred)})
#define map(size, tf) \
    map_transform((MapContext[]){{.output_size = (size), .transform = (tf)}})
#define take(n) take_transform((size_t[]){(n)})

typedef bool (*Next)(void *state, void *out);
typedef void (*Destroy)(void *state);

typedef struct {
    void *state;
    Next next;
    Destroy destroy;
} Iterator;

typedef struct {
    Iterator it;
    Predicate pred;
} IteratorFilterState;

typedef struct {
    Iterator it;
    void *buffer;
    Transform transform;
} IteratorMapState;

typedef struct {
    size_t output_size;
    Transform transform;
} MapContext;

typedef struct {
    size_t remaining;
    Iterator it;
} IteratorTakeState;

bool iter_next(const Iterator *, void *);
void iter_destroy(Iterator *);
Iterator iter_filter(Iterator, Predicate);
Iterator iter_map(Iterator, size_t, Transform);
Iterator iter_take(Iterator, size_t);

typedef Iterator (*Apply)(Iterator, void *);

typedef struct {
    void *context;
    Apply apply;
} IteratorTransform;

IteratorTransform filter_transform(Predicate *);
IteratorTransform map_transform(MapContext *);
IteratorTransform take_transform(size_t *);
Iterator iter_pipe(Iterator, const IteratorTransform *, size_t);

static inline Iterator iter_apply(IteratorTransform transform, Iterator it) {
    return transform.apply(it, transform.context);
}

typedef void (*ReducerFn)(void*, const void*);
typedef struct {
    void *current;
    ReducerFn apply;
} Reducer;

void iter_reduce(Iterator, Reducer);

static inline void reducer_apply(Reducer acc, const void* next) {
    acc.apply(acc.current, next);
}

#endif // ITERATOR_H