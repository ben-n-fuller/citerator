#include <stdio.h>
#include "citerator/array_iter.h"

#define PI 3.14159265

bool filter_odd(void *context, const void *input) {
    (void)context;
    return *(int *)input % 2 == 0;
}

void map_times_pi(void *context, const void *input, void *output) {
    (void)context;
    *(double *)output = *(const int *)input * PI;
}

void sum_double(void *current, const void *next) {
    *(double *)current += *(const double *)next;
}

int main(void) {
    Array arr = array_create(sizeof(int));
    for (int i = 0; i < 10; i++) {
        array_push(&arr, &i);
    }

    Reducer sum = (Reducer){ .current = &(double){0}, .apply = sum_double };

    Iterator pipeline = iter_pipeline(
        array_iter(&arr), 
        filter(predicate_create(filter_odd)),
        map(sizeof(double), transform_create(map_times_pi)),
        take(3)
    );

    iter_reduce(pipeline, sum);
    printf("Sum: %f\n", *(const double *)sum.current);
    array_free(&arr);

    return 0;
}