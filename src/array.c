#include "collections/array.h"
#include <string.h>

Array array_create(size_t element_size) {
  Array array = {
      .data = NULL, .count = 0, .element_size = element_size, .capacity = 0};
  return array;
}

void array_push(Array *array, const void *value) {
  if (array->capacity == array->count) {
    size_t new_capacity = array->capacity == 0 ? 2 : array->capacity * 2;
    void *new_data = realloc(array->data, new_capacity * array->element_size);

    array->data = new_data;
    array->capacity = new_capacity;
  }

  void *destination = (char *)array->data + array->count * array->element_size;
  memcpy(destination, value, array->element_size);
  array->count++;
}

void *array_get(const Array *array, size_t index) {
  if (index >= array->count) {
    return NULL;
  }

  return (char *)array->data + index * array->element_size;
}

void array_free(Array *array) {
  free(array->data);
  array->data = NULL;
  array->count = 0;
  array->capacity = 0;
}

void array_foreach(const Array *arr, Action action) {
  for (size_t i = 0; i < arr->count; i++) {
    action_apply(action, array_get(arr, i));
  }
}

Array array_filter(const Array *arr, Predicate pred) {
  Array new_array = array_create(arr->element_size);
  for (size_t i = 0; i < arr->count; i++) {
    void *elem = array_get(arr, i);
    if (predicate_apply(pred, elem)) {
      array_push(&new_array, elem);
    }
  }

  return new_array;
}

Array array_map(const Array *arr, size_t output_size, Transform func) {

  void *data = malloc(output_size * arr->count);

  for (size_t i = 0; i < arr->count; i++) {
    const void *elem = array_get(arr, i);
    void *destination = (char *)data + i * output_size;

    transform_apply(func, elem, destination);
  }

  return (Array){.data = data,
                 .count = arr->count,
                 .element_size = output_size,
                 .capacity = arr->count};
}
