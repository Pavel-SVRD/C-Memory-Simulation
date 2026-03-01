#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "mymalloc.h"

static long timediff_us(struct timeval a, struct timeval b) {
    return (b.tv_sec - a.tv_sec) * 1000000L + (b.tv_usec - a.tv_usec);
}
//malloc and immediately free 1 byte object 120 times (REQUIRED)
static void task1(void) {
    for (int i = 0; i < 120; i++) {
        void *p = malloc(1);
        free(p);
    }
}
//Use malloc to get 120 1-byte objects, storing the pointers in an array, then free them. (REQUIRED)
static void task2(void) {
    void *ptrs[120];
    for (int i = 0; i < 120; i++) ptrs[i] = malloc(1);
    for (int i = 0; i < 120; i++) free(ptrs[i]);
}
//Array of 120 pointers. Repeatedly make a random choice between allocating a 1-byte object and adding the pointer to the array and (b) deallocating a random previously allocated object (if any). Once 120 allocations have been performed, deallocate all remaining objects.

static void task3(void) {
    void *ptrs[120];
    int alive = 0;
    int total_allocs = 0;

    for (int i = 0; i < 120; i++) ptrs[i] = NULL;

    while (total_allocs < 120) {
        int do_alloc;

        if (alive == 0) do_alloc = 1;
        else if (alive == 120) do_alloc = 0;
        else do_alloc = rand() % 2;

        if (do_alloc) {
            // pick an empty slot
            int idx;
            do { idx = rand() % 120; } while (ptrs[idx] != NULL);

            ptrs[idx] = malloc(1);
            alive++;
            total_allocs++;
        } else {
            // pick a full slot
            int idx;
            do { idx = rand() % 120; } while (ptrs[idx] == NULL);

            free(ptrs[idx]);
            ptrs[idx] = NULL;
            alive--;
        }
    }

    // free anything still allocated
    for (int i = 0; i < 120; i++) {
        if (ptrs[i] != NULL) {
            free(ptrs[i]);
            ptrs[i] = NULL;
        }
    }
}


//Build and Destroy a linked list of 120 nodes, each having a small payload. Tests for non-1 size while remaining safe.

typedef struct Node {
    struct Node *next;
    int value;
} Node;

static void task4(void) {
    Node *head = NULL;

    for (int i = 0; i < 120; i++) {
        Node *n = (Node *)malloc(sizeof(Node));
        n->value = i;
        n->next = head;
        head = n;
    }

    while (head) {
        Node *tmp = head;
        head = head->next;
        free(tmp);
    }
}
//Allocate 120 different sized blocks, free every other one, allocate some medium blocks, then free everything. 
//This tests for fragmentation, with the freed memory being reallocated by this test.
static void task5(void) {
    void *ptrs[120];
    for (int i = 0; i < 120; i++) {
        size_t sz = (size_t)((i % 10) + 1); // sizes 1..10
        ptrs[i] = malloc(sz);
    }

    // free every other block
    for (int i = 0; i < 120; i += 2) {
        free(ptrs[i]);
        ptrs[i] = NULL;
    }

    // allocate some medium blocks to force reuse/splitting
    void *mid[60];
    for (int i = 0; i < 60; i++) mid[i] = malloc(8);
    for (int i = 0; i < 60; i++) free(mid[i]);

    // free the rest
    for (int i = 0; i < 120; i++) {
        if (ptrs[i] != NULL) free(ptrs[i]);
    }
}

static void workload(void) {
    task1();
    task2();
    task3();
    task4();
    task5();
}


int main(void) {
    struct timeval s, e;
    long total = 0;

    for (int i = 0; i < 50; i++) {
        gettimeofday(&s, NULL);
        workload();
        gettimeofday(&e, NULL);
        total += timediff_us(s, e);
    }

    printf("Average time: %ld us\n", total / 50);
    return 0;
}