#include <stdlib.h>
#include "citerator/iterator.h"
#include "citerator/func.h"


bool iter_next(const Iterator *it, void *out) {
    return it->next(it->state, out);
} 

void iter_destroy(Iterator *it) {
    if (it->destroy != NULL) {
        it->destroy(it->state);
    }

    *it = (Iterator){0};
}

static bool iter_filter_next(void *state, void *out) {
    IteratorFilterState *filter_state = (IteratorFilterState *)state;

    const void *iter_out;
    while(iter_next(&filter_state->it, &iter_out)) {
        if (predicate_apply(filter_state->pred, iter_out)) {
            *(const void **)out = iter_out;
            return true;
        }
    }

    return false;
}

static void iter_filter_destroy(void *state) {
    IteratorFilterState *filter_state = (IteratorFilterState *)state;
    iter_destroy(&filter_state->it);
    free(filter_state);
}

Iterator iter_filter(Iterator it, Predicate pred) {
    IteratorFilterState *state = malloc(sizeof(*state));
    *state = (IteratorFilterState){ .it = it, .pred = pred };

    return (Iterator){
        .state = state,
        .next = iter_filter_next,
        .destroy = iter_filter_destroy
    };
}

static Iterator filter_apply(Iterator it, void *context) {
    return iter_filter(it, *(const Predicate *)context);
}

IteratorTransform filter_transform(Predicate *pred) {
    return (IteratorTransform){
        .context = pred,
        .apply = filter_apply
    };
}

static bool iter_map_next(void *state, void *out) {
    IteratorMapState *map_state = (IteratorMapState *)state;
    const void *next_val;
    if (iter_next(&map_state->it, &next_val)) {
        transform_apply(map_state->transform, next_val, map_state->buffer);
        *(const void **)out = map_state->buffer;
        return true;
    }
    
    return false;
}

static void iter_map_destroy(void *state) {
    IteratorMapState *map_state = (IteratorMapState *)state;
    iter_destroy(&map_state->it);
    free(map_state->buffer);
    free(map_state);
}

Iterator iter_map(Iterator it, size_t output_size, Transform transform) {
    IteratorMapState *map_state = malloc(sizeof(*map_state));
    void *buffer = malloc(output_size);
    *map_state = (IteratorMapState){ .it = it, .buffer = buffer, .transform = transform};

    return (Iterator){
        .state = map_state,
        .next = iter_map_next,
        .destroy = iter_map_destroy
    };
}

static Iterator map_apply(Iterator it, void *context) {
    MapContext *map_context = (MapContext *)context;
    return iter_map(it, map_context->output_size, map_context->transform);
}

IteratorTransform map_transform(MapContext *context) {
    return (IteratorTransform){
        .context = context,
        .apply = map_apply
    };
}

static bool iter_take_next(void *state, void *output) {
    IteratorTakeState *take_state = (IteratorTakeState *)state;

    if (take_state->remaining == 0) {
        return false;
    }

    const void *next_val;
    if (iter_next(&take_state->it, &next_val)) {
        take_state->remaining--;
        *(const void **)output = next_val;
        return true;
    }

    return false;
}

static void iter_take_destroy(void *state) {
    IteratorTakeState *take_state = (IteratorTakeState *)state;
    iter_destroy(&take_state->it);
    free(take_state);
}

Iterator iter_take(Iterator it, size_t max) {
    IteratorTakeState *state = malloc(sizeof(*state));
    *state = (IteratorTakeState){ .it = it, .remaining = max };

    return (Iterator){
        .state = state,
        .next = iter_take_next,
        .destroy = iter_take_destroy
    };
}

static Iterator take_apply(Iterator it, void *context) {
    size_t count = *(const size_t *)context;
    return iter_take(it, count);
}

IteratorTransform take_transform(size_t *context) {
    return (IteratorTransform){
        .context = context,
        .apply = take_apply
    };
}

Iterator iter_pipe(Iterator source, const IteratorTransform* transforms, size_t count) {
    Iterator current = source;
    
    for (size_t i = 0; i < count; i++) {
        current = iter_apply(transforms[i], current);       
    }

    return current;
}

void iter_reduce(Iterator it, Reducer acc) {
    const void* next_val;
    while(iter_next(&it, &next_val)) {
        reducer_apply(acc, next_val);
    }

    iter_destroy(&it);
}
