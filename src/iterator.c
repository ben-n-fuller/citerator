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
