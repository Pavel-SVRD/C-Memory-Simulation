#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mymalloc.h"

int main(void) {
    const int n = 6;
    const int sz = 200;            
    unsigned char *p[n];

    for (int i = 0; i < n; i++) {
        p[i] = malloc(sz);
        if (!p[i]) {
            printf("FAIL large: malloc returned NULL\n");
            return 1;
        }
        memset(p[i], (unsigned char)(i + 1), sz);
    }

    // verify patterns stayed intact
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < sz; j++) {
            if (p[i][j] != (unsigned char)(i + 1)) {
                printf("FAIL large: corruption in block %d at byte %d\n", i, j);
                return 1;
            }
        }
    }

    for (int i = 0; i < n; i++) free(p[i]);

    printf("PASS large\n");
    return 0;
}