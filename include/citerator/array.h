#ifndef ARRAY_H
#define ARRAY_H

#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  void *data;
  size_t count;
  size_t element_size;
  size_t capacity;
} Array;

typedef void (*TransformFn)(void *context, const void *input, void *output);
typedef bool (*PredicateFn)(void *context, const void *input);
typedef void (*ActionFn)(void *context, const void *input);

typedef struct {
    void *context;
    TransformFn apply;
} Transform;

typedef struct {
    void *context;
    PredicateFn apply;    
} Predicate;

typedef struct {
    void *context;
    ActionFn apply;
} Action;

static inline void transform_apply(Transform t, const void *input, void *output) {
    t.apply(t.context, input, output);
}

static inline bool predicate_apply(Predicate p, const void *input) {
    return p.apply(p.context, input);
}

static inline void action_apply(Action a, const void *input) {
    a.apply(a.context, input);
}

static inline Transform transform_create(TransformFn transform) {
    return (Transform){.context = NULL, .apply = transform};
}

static inline Predicate predicate_create(PredicateFn pred) {
    return (Predicate){.context = NULL, .apply = pred};
}

static inline Action action_create(ActionFn action) {
    return (Action){.context = NULL, .apply = action};
}

void array_push(Array *, const void *);
void *array_get(const Array *, size_t);
void array_free(Array *);
void array_foreach(const Array *, Action action);
Array array_filter(const Array *, Predicate predicate);
Array array_map(const Array *, size_t, Transform transform);
Array array_create(size_t);

#endif // ARRAY_H
