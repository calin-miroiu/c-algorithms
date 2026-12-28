CC ?= gcc
CFLAGS ?= -O2 -g
override CFLAGS += -std=c99 -Wall -Wextra -Wpedantic

PROGRAMS := window_join akari helicopters
BINARIES := $(PROGRAMS:%=build/%)

.PHONY: all test memcheck clean

all: $(BINARIES)

build/%: src/%.c | build
	$(CC) $(CFLAGS) $< -o $@

build:
	mkdir -p $@

test: all
	./tests/run_cases.sh $(PROGRAMS)

memcheck: all
	RUNNER="valgrind -q --leak-check=full --error-exitcode=99" ./tests/run_cases.sh $(PROGRAMS)

clean:
	rm -rf build
