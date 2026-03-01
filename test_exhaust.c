#include <stdio.h>
#include <stdlib.h>
#include "mymalloc.h"

int main() {
    void *arr[300];
    int i = 0;

    for (; i < 300; i++) {
        arr[i] = malloc(8);
        if (!arr[i]) break;
    }
    
    if (i == 300) { printf("FAIL: expected exhaustion\n"); return 1; }

    for (int j = 0; j < i; j++) free(arr[j]);
    printf("PASS exhaust\n");
    return 0;
}