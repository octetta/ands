CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c11
LDFLAGS ?= -lm

.PHONY: test clean

test: ands_test
	./ands_test

ands_test: examples/ands_test.c ands.h
	$(CC) $(CFLAGS) -I. examples/ands_test.c -o ands_test $(LDFLAGS)

clean:
	rm -f ands_test *.o *.out
