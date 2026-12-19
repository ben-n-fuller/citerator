CC = cc
AR = ar
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS = -Iinclude

LIB = build/libcollections.a
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))

EXAMPLE = build/example

.PHONY: all example run clean

all: $(LIB)

$(LIB): $(OBJ)
	$(AR) rcs $@ $^

build/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(EXAMPLE): examples/main.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP $< $(LIB) -o $@

example: $(EXAMPLE)

run: $(EXAMPLE)
	./$(EXAMPLE)

clean:
	rm -rf build

-include $(OBJ:.o=.d) $(EXAMPLE).d