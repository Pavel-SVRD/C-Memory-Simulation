#include <stdio.h>
#include <stdlib.h>
#include "mymalloc.h"

int main() {
    void *a = malloc(200);
    void *b = malloc(200);
    void *c = malloc(200);

    free(b);
    free(a); // a and b adjacent, should merge

    void *big = malloc(350); // should fit only if merge happened
    if (!big) { printf("FAIL: merge\n"); return 1; }

    free(c);
    free(big);
    printf("PASS merge\n");
    return 0;
}