# CITERATOR
## Overview

This library includes a basic C implementation of .NET LINQ-style collection operations, supporting lazy evaluation and composable transformations.

```c
Iterator pipeline = iter_pipeline(
    array_iter(&arr),                                       // Iterator source
    filter(predicate_create(filter_odd)),                   // Filter
    map(sizeof(double), transform_create(map_times_pi)),    // Transform
    take(3)                                                 // Take
);

iter_reduce(pipeline, sum);                                 // Reduce
```

## Make

```bash
make            # build and link
make clean      # clean build directory
make example    # build the example main
```

## TODO
### Collections
Add hash maps, linked lists, other iterable data structures.

### Iterable
Add the `Iterable` concept, so the definition of the iterator can be separated from its execution, and the same iterable definition can be used multiple times. 

* Define the `Iterable` that includes the context `void *` ref, and a factory function that returns the `Iterator` itself.
* Define the `PipelineContext` including the source iterable, and an array of transformations.