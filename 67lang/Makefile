CC = gcc
CFLAGS = -O3 -MMD -MP
LDFLAGS = -L./pcre2/build -lpcre2-8
ARCHIVER = ar

OBJ = compiler.o main.o
OBJ_BUILD = $(OBJ:%=build/%)
all: bin/compiler

build:
	mkdir -p build

bin:
	mkdir -p bin

bin/compiler: $(OBJ_BUILD) | bin
	$(CC) $^ -o $@ $(LDFLAGS)

build/%.o: %.c | build
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJ_BUILD:.o=.d)

.PHONY: all