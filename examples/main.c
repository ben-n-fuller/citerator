#include <stdio.h>
#include "collections/array_iter.h"

#define PI 3.14159265

#define ARRAY_SIZE 100000000
#define TAKE_SIZE   99999999

bool filter_even(void *context, const void *input) {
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
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array_push(&arr, &i);
    }

    Iterator pipeline = iter_pipeline(
        array_iter(&arr), 
        filter(predicate_create(filter_even)),
        map(sizeof(double), transform_create(map_times_pi)),
        take(TAKE_SIZE)
    );

    Reducer sum = (Reducer){ .value = &(double){0}, .apply = sum_double };
    iter_reduce(pipeline, sum);
    printf("Sum: %f\n", *(const double *)sum.value);
    
    array_free(&arr);

    return 0;
}