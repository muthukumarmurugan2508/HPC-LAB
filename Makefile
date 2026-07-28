CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -O2 -fopenmp
LDFLAGS ?= -fopenmp -lpthread

LIB_SRCS  := src/image_ops.c src/vector_ops.c src/string_tasks.c src/text_filter.c
TEST_SRCS := $(wildcard tests/test_*.c)
TEST_BINS := $(patsubst tests/%.c,build/%,$(TEST_SRCS))

COV_CFLAGS := -Wall -Wextra -O0 -g -fopenmp --coverage

.PHONY: all test coverage programs clean

all: test

build:
	mkdir -p build

build/%: tests/%.c $(LIB_SRCS) | build
	$(CC) $(CFLAGS) -o $@ $< $(LIB_SRCS) $(LDFLAGS)

test: $(TEST_BINS)
	@fail=0; for t in $(TEST_BINS); do ./$$t || fail=1; done; exit $$fail

# Rebuilds the tests with gcov instrumentation and prints per-module coverage.
coverage: | build
	rm -rf build/coverage && mkdir -p build/coverage
	@for s in $(LIB_SRCS); do \
		$(CC) $(COV_CFLAGS) -c -o build/coverage/$$(basename $$s .c).o $$s || exit 1; \
	done
	@for t in $(TEST_SRCS); do \
		name=$$(basename $$t .c); \
		$(CC) $(COV_CFLAGS) -o build/coverage/$$name $$t build/coverage/*.o $(LDFLAGS) || exit 1; \
		./build/coverage/$$name >/dev/null || exit 1; \
	done
	@gcov -n -o build/coverage $(LIB_SRCS)

# The lab programs keep their original names, which contain spaces.
programs: | build
	@for f in *.c; do \
		echo "CC $$f"; \
		$(CC) $(CFLAGS) -o "build/$${f%.c}" "$$f" $(LIB_SRCS) $(LDFLAGS) || exit 1; \
	done

clean:
	rm -rf build *.gcda *.gcno *.gcov
