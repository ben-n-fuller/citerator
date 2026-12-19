#ifndef FUNC_H
#define FUNC_H

#include <stdlib.h>
#include <stdbool.h>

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

#endif // FUNC_H