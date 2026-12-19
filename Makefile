CC = cc
AR = ar
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude

CITERATOR_LIB = build/libciterator.a
CITERATOR_SRC = $(wildcard src/citerator/*.c)
CITERATOR_OBJ = $(patsubst src/%.c,build/%.o,$(CITERATOR_SRC))

COLLECTIONS_LIB = build/libcollections.a
COLLECTIONS_SRC = $(wildcard src/collections/*.c)
COLLECTIONS_OBJ = $(patsubst src/%.c,build/%.o,$(COLLECTIONS_SRC))

OBJ = $(CITERATOR_OBJ) $(COLLECTIONS_OBJ)

EXAMPLE = build/example

.PHONY: all example run clean

all: $(CITERATOR_LIB) $(COLLECTIONS_LIB)

$(CITERATOR_LIB): $(CITERATOR_OBJ)
	$(AR) rcs $@ $^

$(COLLECTIONS_LIB): $(COLLECTIONS_OBJ)
	$(AR) rcs $@ $^

build/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

# collections depends on citerator, so it must come first on the link line
$(EXAMPLE): examples/main.c $(COLLECTIONS_LIB) $(CITERATOR_LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP $< $(COLLECTIONS_LIB) $(CITERATOR_LIB) -o $@

example: $(EXAMPLE)

run: $(EXAMPLE)
	./$(EXAMPLE)

clean:
	rm -rf build

-include $(OBJ:.o=.d) $(EXAMPLE).d