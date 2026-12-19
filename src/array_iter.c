#include "collections/array_iter.h"

static bool array_next(void *state, void *out) {
    ArrayIterState *iter_state = (ArrayIterState *)state;
    const void *elem = array_get(iter_state->arr, iter_state->cursor);
    
    if (elem == NULL) {
        return false;
    }

    iter_state->cursor++;
    *(const void **)out = elem;
    return true;
}

Iterator array_iter(const Array *arr) {
    ArrayIterState *state = malloc(sizeof(*state));
    *state = (ArrayIterState){ .arr = arr, .cursor = 0 };
    
    return (Iterator){
        .state = state,
        .next = array_next,
        .destroy = free
    };
}
