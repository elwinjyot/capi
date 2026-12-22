CC      = clang
CFLAGS  = -Wall -Wextra -g -O0 -Iinclude -MMD -MP
SRC     = $(shell find src -name '*.c')
OBJ     = $(SRC:%.c=build/%.o)
LIB     = build/libcapi.a
EXAMPLE = build/hello

all: $(LIB) $(EXAMPLE)

$(LIB): $(OBJ)
	ar rcs $@ $^

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(EXAMPLE): build/examples/hello.o $(LIB)
	$(CC) $^ -o $@

run: $(EXAMPLE)
	./$(EXAMPLE)

clean:
	rm -rf build

-include $(OBJ:.o=.d) build/examples/hello.d

.PHONY: all run clean