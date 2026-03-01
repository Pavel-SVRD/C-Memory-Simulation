CC = gcc
CFLAGS = -Wall -Werror -std=c11

# programs to build
TARGETS = memgrind test_basic test_splitting test_merge test_exhaust test_large

all: $(TARGETS)

memgrind: memgrind.c mymalloc.c
	$(CC) $(CFLAGS) memgrind.c mymalloc.c -o memgrind

test_basic: test_basic.c mymalloc.c
	$(CC) $(CFLAGS) test_basic.c mymalloc.c -o test_basic

test_splitting: test_splitting.c mymalloc.c
	$(CC) $(CFLAGS) test_splitting.c mymalloc.c -o test_splitting

test_merge: test_merge.c mymalloc.c
	$(CC) $(CFLAGS) test_merge.c mymalloc.c -o test_merge

test_exhaust: test_exhaust.c mymalloc.c
	$(CC) $(CFLAGS) test_exhaust.c mymalloc.c -o test_exhaust

test_large: test_large.c mymalloc.c
	$(CC) $(CFLAGS) test_large.c mymalloc.c -o test_large

clean:
	rm -f $(TARGETS)