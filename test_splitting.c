#include <stdio.h>
#include <stdlib.h>
#include "mymalloc.h"

int main() {
    void *a = malloc(1);
    void *b = malloc(1);
    void *c = malloc(1);

    if (!a || !b || !c) { printf("FAIL: splitting\n"); return 1; }

    free(a); free(b); free(c);
    printf("PASS split\n");
    return 0;
}