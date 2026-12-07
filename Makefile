CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
LDFLAGS ?= -lm

.PHONY: test clean

test: ands_test ands_parser_tests
	./ands_test
	./ands_parser_tests

ands_test: examples/ands_test.c ands.h
	$(CC) $(CFLAGS) -I. examples/ands_test.c -o ands_test $(LDFLAGS)

ands_parser_tests: tests/ands_parser_tests.c ands.h
	$(CC) $(CFLAGS) -I. tests/ands_parser_tests.c -o ands_parser_tests $(LDFLAGS)

clean:
	rm -f ands_test ands_parser_tests *.o *.out
