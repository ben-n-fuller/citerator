#include <stdio.h>
#include "citerator/array.h"

void print_array_element_int(void *context, const void* input) {
    (void)context;
    const int val = *(const int*)input;
    printf("%i\n", val);
}

int main(void) {
    Array arr = array_create(sizeof(int));
    array_push(&arr, &(int){1});
    array_push(&arr, &(int){2});
    array_push(&arr, &(int){3});
    array_foreach(&arr, action_create(print_array_element_int));
    array_free(&arr);
    return 0;
}