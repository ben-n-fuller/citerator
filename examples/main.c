#include <stdio.h>
#include "citerator/array_iter.h"
#include "citerator/func.h"
#include "citerator/iterator.h"

bool filter_odd(void *context, const void *input) {
    (void)context;

    return *(int *)input % 2 == 0;
}

int main(void) {
    Array arr = array_create(sizeof(int));
    for (size_t i = 0; i < 10; i++) {
        array_push(&arr, &i);
    }

    Iterator it = array_iter(&arr);
    Iterator filtered = iter_filter(it, predicate_create(filter_odd));
    
    const void* curr_value;
    while (iter_next(&filtered, &curr_value)) {
        printf("%i\n", *(const int *)curr_value);
    }

    iter_destroy(&filtered);
    array_free(&arr);

    return 0;
}