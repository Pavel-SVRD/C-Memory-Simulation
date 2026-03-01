#include <stdio.h>
#include <stdlib.h>
#include "mymalloc.h"

int main() {
    void *a = malloc(10);
    void *b = malloc(20);
    if (!a || !b) { printf("FAIL: alloc returned NULL\n"); return 1; }

    free(a);
    void *c = malloc(10);
    if (!c) { printf("FAIL: reuse alloc returned NULL\n"); return 1; }

    free(b);
    free(c);
    printf("PASS basic\n");
    return 0;
}